// ============================================================
// 第 157 集【挺难】可持久化线段树和标记永久化  ·  Code03_RangePersistentClassic1
// 题目：范围修改的可持久化线段树，经典的方式（洛谷 SP11470 / SPOJ TTM）
//   长度 n 的数组，下标 1~n，时间戳 t=0，arr 是 0 号版本；m 条操作：
//   C x y z : 当前 t 版本 [x..y] 每个数加 z，得到 t+1 版本，t++
//   Q x y   : 当前 t 版本查询 [x..y] 累加和
//   H x y z : z 版本查询 [x..y] 累加和
//   B x     : 把当前时间戳 t 设置成 x
//   1 <= n, m <= 10^5，-10^9 <= arr[i] <= +10^9
// 题目链接：https://www.luogu.com.cn/problem/SP11470
//          https://www.spoj.com/problems/TTM
// 原文件  ：src/class157/Code03_RangePersistentClassic1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_RangePersistentClassic1.cpp -o Code03
// 提交时把结构体名改成 Main（原 java 注释也是这么写）
// ============================================================
#include <cstdio>
#include <string>

// 范围修改的可持久化线段树，经典的方式，java版
// 给定一个长度为n的数组arr，下标1~n，时间戳t=0，arr认为是0版本的数组
// 一共有m条操作，每条操作为如下四种类型中的一种
// C x y z : 当前时间戳t版本的数组，[x..y]范围每个数字增加z，得到t+1版本数组，并且t++
// Q x y   : 当前时间戳t版本的数组，打印[x..y]范围累加和
// H x y z : z版本的数组，打印[x..y]范围的累加和
// B x     : 当前时间戳t设置成x
// 1 <= n、m <= 10^5
// -10^9 <= arr[i] <= +10^9
// 测试链接 : https://www.luogu.com.cn/problem/SP11470
// 测试链接 : https://www.spoj.com/problems/TTM
// 提交以下的code，提交时请把类名改成"Main"
// java实现的逻辑一定是正确的，但是通过不了
// 因为这道题根据C++的运行时间，制定通过标准，根本没考虑java的用户
// 想通过用C++实现，本节课Code03_RangePersistentClassic2文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试

// C++ 移植说明：
// 1) 原 Java 的类改成 struct，类名、方法名、变量名、中文注释原样保留，字段全部 public；
// 2) 原 Java 的数组名 left / right，与 std::left / std::right 重名，改成 ls / rs；
// 3) 原 Java 里数组叫 add[]、方法也叫 add(...)，C++ 不允许成员变量和成员函数同名，
//    方法改名为 addRange(...)（和 java 的 C++ 版注释稿一致，见文件头移植说明）；
// 4) static 数组不在算法函数里 memset，节点计数和时间戳在 init() 里清零，solve() 开头显式调用 init()；
// 5) 原 Java 的 FastReader 用 System.in 包装，C++ 直接 fread(stdin)。
struct Code03_RangePersistentClassic1 {

	static const int MAXN = 100001;

	static const int MAXT = MAXN * 70;

	static inline int n, m, t = 0;

	static inline int arr[MAXN];

	static inline int root[MAXN];

	// 原 Java 的 left[]，改成 ls[]（原因见文件头移植说明 2）
	static inline int ls[MAXT];

	// 原 Java 的 right[]，改成 rs[]
	static inline int rs[MAXT];

	// 累加和信息
	static inline long long sum[MAXT];

	// 懒更新信息，范围增加的懒更新
	static inline long long add[MAXT];

	static inline int cnt = 0;

	// 统一初始化入口：静态数组只需要清节点计数和当前时间戳
	static void init() {
		cnt = 0;
		t = 0;
	}

	static int clone(int i) {
		int rt = ++cnt;
		ls[rt] = ls[i];
		rs[rt] = rs[i];
		sum[rt] = sum[i];
		add[rt] = add[i];
		return rt;
	}

	static void up(int i) {
		sum[i] = sum[ls[i]] + sum[rs[i]];
	}

	// 原 Java 的形参名就是 n（范围长度），这里原样保留，注意它遮蔽了静态成员 n
	static void lazy(int i, long long v, int n) {
		sum[i] += v * n;
		add[i] += v;
	}

	static void down(int i, int ln, int rn) {
		if (add[i] != 0) {
			ls[i] = clone(ls[i]);
			rs[i] = clone(rs[i]);
			lazy(ls[i], add[i], ln);
			lazy(rs[i], add[i], rn);
			add[i] = 0;
		}
	}

	static int build(int l, int r) {
		int rt = ++cnt;
		add[rt] = 0;
		if (l == r) {
			sum[rt] = arr[l];
		} else {
			int mid = (l + r) / 2;
			ls[rt] = build(l, mid);
			rs[rt] = build(mid + 1, r);
			up(rt);
		}
		return rt;
	}

	// 原 Java 方法名叫 add，与数组 add[] 重名，C++ 里改成 addRange
	static int addRange(int jobl, int jobr, long long jobv, int l, int r, int i) {
		int rt = clone(i);
		if (jobl <= l && r <= jobr) {
			lazy(rt, jobv, r - l + 1);
		} else {
			int mid = (l + r) / 2;
			down(rt, mid - l + 1, r - mid);
			if (jobl <= mid) {
				ls[rt] = addRange(jobl, jobr, jobv, l, mid, ls[rt]);
			}
			if (jobr > mid) {
				rs[rt] = addRange(jobl, jobr, jobv, mid + 1, r, rs[rt]);
			}
			up(rt);
		}
		return rt;
	}

	static long long query(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i];
		}
		int mid = (l + r) / 2;
		down(i, mid - l + 1, r - mid);
		long long ans = 0;
		if (jobl <= mid) {
			ans += query(jobl, jobr, l, mid, ls[i]);
		}
		if (jobr > mid) {
			ans += query(jobl, jobr, mid + 1, r, rs[i]);
		}
		return ans;
	}

	// 读写工具类（原 Java 的 FastReader 包 System.in，这里换成 C 流）
	struct FastReader {

		static const int BUFFER_SIZE = 1 << 16;
		char buffer[BUFFER_SIZE];
		int ptr = 0, len = 0;

		bool hasNextByte() {
			if (ptr < len) {
				return true;
			}
			ptr = 0;
			len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
			return len > 0;
		}

		int readByte() {
			if (!hasNextByte()) {
				return -1;
			}
			return (unsigned char) buffer[ptr++];
		}

		bool hasNext() {
			while (hasNextByte()) {
				unsigned char b = (unsigned char) buffer[ptr];
				if (!isWhitespace(b)) {
					return true;
				}
				ptr++;
			}
			return false;
		}

		// 原 Java 读到结尾返回 null，C++ 返回空串
		std::string next() {
			int c;
			do {
				c = readByte();
				if (c == -1) {
					return std::string();
				}
			} while (c <= ' ');
			std::string sb;
			while (c > ' ') {
				sb.push_back((char) c);
				c = readByte();
			}
			return sb;
		}

		int nextInt() {
			int num = 0;
			int b = readByte();
			while (isWhitespace(b)) {
				b = readByte();
			}
			bool minus = false;
			if (b == '-') {
				minus = true;
				b = readByte();
			}
			while (!isWhitespace(b) && b != -1) {
				num = num * 10 + (b - '0');
				b = readByte();
			}
			return minus ? -num : num;
		}

		double nextDouble() {
			double num = 0, div = 1;
			int b = readByte();
			while (isWhitespace(b)) {
				b = readByte();
			}
			bool minus = false;
			if (b == '-') {
				minus = true;
				b = readByte();
			}
			while (!isWhitespace(b) && b != '.' && b != -1) {
				num = num * 10 + (b - '0');
				b = readByte();
			}
			if (b == '.') {
				b = readByte();
				while (!isWhitespace(b) && b != -1) {
					num += (b - '0') / (div *= 10);
					b = readByte();
				}
			}
			return minus ? -num : num;
		}

		bool isWhitespace(int b) {
			return b == ' ' || b == '\n' || b == '\r' || b == '\t';
		}
	};

	static void solve() {
		FastReader in;
		n = in.nextInt();
		m = in.nextInt();
		for (int i = 1; i <= n; i++) {
			arr[i] = in.nextInt();
		}
		root[0] = build(1, n);
		std::string op;
		for (int i = 1, x, y, z; i <= m; i++) {
			op = in.next();
			if (op == "C") {
				x = in.nextInt();
				y = in.nextInt();
				z = in.nextInt();
				root[t + 1] = addRange(x, y, z, 1, n, root[t]);
				t++;
			} else if (op == "Q") {
				x = in.nextInt();
				y = in.nextInt();
				printf("%lld\n", query(x, y, 1, n, root[t]));
			} else if (op == "H") {
				x = in.nextInt();
				y = in.nextInt();
				z = in.nextInt();
				printf("%lld\n", query(x, y, 1, n, root[z]));
			} else {
				x = in.nextInt();
				t = x;
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	Code03_RangePersistentClassic1::init();
	Code03_RangePersistentClassic1::solve();
	return 0;
}
#endif