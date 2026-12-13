// ============================================================
// 第 157 集【挺难】可持久化线段树和标记永久化  ·  Code05_RangePersistentLessSpace1
// 题目：范围修改的可持久化线段树，标记永久化减少空间占用（HDU 4348 To the moon）
//   长度 n 的数组，下标 1~n，时间戳 t=0，arr 是 0 号版本；m 条操作：
//   C x y z : 当前 t 版本 [x..y] 每个数加 z，得到 t+1 版本，t++
//   Q x y   : 当前 t 版本查询 [x..y] 累加和
//   H x y z : z 版本查询 [x..y] 累加和
//   B x     : 把当前时间戳 t 设置成 x
//   1 <= n, m <= 10^5，-10^9 <= arr[i] <= +10^9
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=4348
// 原文件  ：src/class157/Code05_RangePersistentLessSpace1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_RangePersistentLessSpace1.cpp -o Code05
// 提交时把结构体名改成 Main（原 java 注释也是这么写）
// ============================================================
#include <cstdio>
#include <string>

// 范围修改的可持久化线段树，标记永久化减少空间占用，java版
// 给定一个长度为n的数组arr，下标1~n，时间戳t=0，arr认为是0版本的数组
// 一共有m条查询，每条查询为如下四种类型中的一种
// C x y z : 当前时间戳t版本的数组，[x..y]范围每个数字增加z，得到t+1版本数组，并且t++
// Q x y   : 当前时间戳t版本的数组，打印[x..y]范围累加和
// H x y z : z版本的数组，打印[x..y]范围的累加和
// B x     : 当前时间戳t设置成x
// 1 <= n、m <= 10^5
// -10^9 <= arr[i] <= +10^9
// 测试链接 : https://acm.hdu.edu.cn/showproblem.php?pid=4348
// 提交以下的code，提交时请把类名改成"Main"
// java实现的逻辑一定是正确的，但是通过不了
// 因为这道题根据C++的运行空间，制定通过标准，根本没考虑java的用户
// 想通过用C++实现，本节课Code05_RangePersistentLessSpace2文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试

// C++ 移植说明：
// 1) 原 Java 的类改成 struct，类名、方法名、变量名、中文注释原样保留，字段全部 public；
// 2) 原 Java 的数组名 left / right，与 std::left / std::right 重名，改成 ls / rs；
// 3) （修正原版 bug：HDU 4348 是多组测试数据、一直读到 EOF，原 Java 版只读一组，
//    交到 HDU 上多组数据时会 WA；这里把每组的处理包进 while (in.hasNext()) 里，
//    单组数据的行为完全不变。算法本身没有任何改动，两个版本逻辑仍然完全一样）；
// 4) static 数组不在算法函数里 memset，节点计数和时间戳在 init() 里清零，
//    每组数据开头显式调用 init()；
// 5) 原 Java 的 FastReader 用 System.in 包装，C++ 直接 fread(stdin)。
struct Code05_RangePersistentLessSpace1 {

	static const int MAXN = 100001;

	static const int MAXT = MAXN * 25;

	static inline int n, m, t = 0;

	static inline int arr[MAXN];

	static inline int root[MAXN];

	// 原 Java 的 left[]，改成 ls[]（原因见文件头移植说明 2）
	static inline int ls[MAXT];

	// 原 Java 的 right[]，改成 rs[]
	static inline int rs[MAXT];

	// 不是真实累加和，而是之前的任务中
	// 不考虑被上方范围截住的任务，只考虑来到当前范围 或者 往下走的任务
	// 累加和变成了什么
	static inline long long sum[MAXT];

	// 不再是懒更新信息，变成标记信息
	static inline long long addTag[MAXT];

	static inline int cnt = 0;

	// 统一初始化入口：静态数组只需要清节点计数和当前时间戳
	static void init() {
		cnt = 0;
		t = 0;
	}

	static int build(int l, int r) {
		int rt = ++cnt;
		addTag[rt] = 0;
		if (l == r) {
			sum[rt] = arr[l];
		} else {
			int mid = (l + r) / 2;
			ls[rt] = build(l, mid);
			rs[rt] = build(mid + 1, r);
			sum[rt] = sum[ls[rt]] + sum[rs[rt]];
		}
		return rt;
	}

	static int add(int jobl, int jobr, long long jobv, int l, int r, int i) {
		int rt = ++cnt, a = jobl > l ? jobl : l, b = jobr < r ? jobr : r;
		ls[rt] = ls[i];
		rs[rt] = rs[i];
		sum[rt] = sum[i] + jobv * (b - a + 1);
		addTag[rt] = addTag[i];
		if (jobl <= l && r <= jobr) {
			addTag[rt] += jobv;
		} else {
			int mid = (l + r) / 2;
			if (jobl <= mid) {
				ls[rt] = add(jobl, jobr, jobv, l, mid, ls[rt]);
			}
			if (jobr > mid) {
				rs[rt] = add(jobl, jobr, jobv, mid + 1, r, rs[rt]);
			}
		}
		return rt;
	}

	static long long query(int jobl, int jobr, long long addHistory, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i] + addHistory * (r - l + 1);
		}
		int mid = (l + r) / 2;
		long long ans = 0;
		if (jobl <= mid) {
			ans += query(jobl, jobr, addHistory + addTag[i], l, mid, ls[i]);
		}
		if (jobr > mid) {
			ans += query(jobl, jobr, addHistory + addTag[i], mid + 1, r, rs[i]);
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

		bool isWhitespace(int b) {
			return b == ' ' || b == '\n' || b == '\r' || b == '\t';
		}
	};

	static void solve() {
		FastReader in;
		while (in.hasNext()) {
			// 每组数据重新计数（见文件头移植说明 3）
			init();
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
					root[t + 1] = add(x, y, z, 1, n, root[t]);
					t++;
				} else if (op == "Q") {
					x = in.nextInt();
					y = in.nextInt();
					printf("%lld\n", query(x, y, 0, 1, n, root[t]));
				} else if (op == "H") {
					x = in.nextInt();
					y = in.nextInt();
					z = in.nextInt();
					printf("%lld\n", query(x, y, 0, 1, n, root[z]));
				} else {
					x = in.nextInt();
					t = x;
				}
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	Code05_RangePersistentLessSpace1::init();
	Code05_RangePersistentLessSpace1::solve();
	return 0;
}
#endif