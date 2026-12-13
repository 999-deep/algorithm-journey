// ============================================================
// 第 157 集【挺难】可持久化线段树和标记永久化  ·  Code01_PointPersistent1
// 题目：单点修改的可持久化线段树模版题1（洛谷 P3919）
//   长度为 n 的数组 arr，下标 1~n，原始数组认为是 0 号版本；m 条操作：
//   v 1 x y : 基于 v 号版本把 x 位置的值设置成 y，生成新版本
//   v 2 x   : 基于 v 号版本打印 x 位置的值，新版本与 v 号版本一致
//   版本号 = 操作的计数。1 <= n, m <= 10^6
// 题目链接：https://www.luogu.com.cn/problem/P3919
// 原文件  ：src/class157/Code01_PointPersistent1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_PointPersistent1.cpp -o Code01
// 提交时把结构体名改成 Main（原 java 注释也是这么写）
// ============================================================
#include <cstdio>

// 单点修改的可持久化线段树模版题1，java版
// 给定一个长度为n的数组arr，下标1~n，原始数组认为是0号版本
// 一共有m条操作，每条操作是如下两种类型中的一种
// v 1 x y : 基于v号版本的数组，把x位置的值设置成y，生成新版本的数组
// v 2 x   : 基于v号版本的数组，打印x位置的值，生成新版本的数组和v版本一致
// 每条操作后得到的新版本数组，版本编号为操作的计数
// 1 <= n, m <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P3919
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// C++ 移植说明：
// 1) 原 Java 的类改成 struct，类名、方法名、变量名、中文注释原样保留，字段全部 public；
// 2) 原 Java 里的数组名 left / right，在 C++ 里与 <iomanip> 的流控制符 std::left / std::right
//    重名，改成 ls / rs（同名字符串在下方全部同步）；
// 3) 静态数组不在算法函数里 memset，只在 init() 里清零；solve() 开头显式调用 init()；
// 4) 原 Java 的 FastIO 用 System.in/System.out 包装，C++ 直接 fread(stdin) + printf(stdout)。
struct Code01_PointPersistent1 {

	static const int MAXN = 1000001;

	static const int MAXT = MAXN * 23;

	static inline int n, m;

	// 原始数组
	static inline int arr[MAXN];

	// 可持久化线段树需要
	// root[i] : i号版本线段树的头节点编号
	static inline int root[MAXN];

	// 原 Java 的 left[]，与 std::left 重名，改成 ls[]（原因见文件头移植说明 2）
	static inline int ls[MAXT];

	// 原 Java 的 right[]，与 std::right 重名，改成 rs[]
	static inline int rs[MAXT];

	// value[i] : 节点i的值信息，只有叶节点有这个信息
	static inline int value[MAXT];

	// 可持久化线段树的节点空间计数
	static inline int cnt = 0;

	// 统一初始化入口：静态数组只需要把节点计数清零（数组内容用到时才写）
	static void init() {
		cnt = 0;
	}

	// 建树，返回头节点编号
	static int build(int l, int r) {
		int rt = ++cnt;
		if (l == r) {
			value[rt] = arr[l];
		} else {
			int mid = (l + r) >> 1;
			ls[rt] = build(l, mid);
			rs[rt] = build(mid + 1, r);
		}
		return rt;
	}

	// 线段树范围l~r，信息在i号节点里
	// 在l~r范围上，jobi位置的值，设置成jobv
	// 生成的新节点编号返回
	static int update(int jobi, int jobv, int l, int r, int i) {
		int rt = ++cnt;
		ls[rt] = ls[i];
		rs[rt] = rs[i];
		value[rt] = value[i];
		if (l == r) {
			value[rt] = jobv;
		} else {
			int mid = (l + r) >> 1;
			if (jobi <= mid) {
				ls[rt] = update(jobi, jobv, l, mid, ls[rt]);
			} else {
				rs[rt] = update(jobi, jobv, mid + 1, r, rs[rt]);
			}
		}
		return rt;
	}

	// 线段树范围l~r，信息在i号节点里
	// 返回l~r范围上jobi位置的值
	static int query(int jobi, int l, int r, int i) {
		if (l == r) {
			return value[i];
		}
		int mid = (l + r) >> 1;
		if (jobi <= mid) {
			return query(jobi, l, mid, ls[i]);
		} else {
			return query(jobi, mid + 1, r, rs[i]);
		}
	}

	// 读写工具类（原 Java 是 FastIO 包 System.in / System.out，这里换成 C 流）
	struct FastIO {

		static const int BUFFER_SIZE = 1 << 16;
		char inbuf[BUFFER_SIZE];
		int ptrbuf = 0;
		int lenbuf = 0;

		int readByte() {
			if (ptrbuf >= lenbuf) {
				ptrbuf = 0;
				lenbuf = (int) fread(inbuf, 1, BUFFER_SIZE, stdin);
				if (lenbuf <= 0) {
					return -1;
				}
			}
			return (unsigned char) inbuf[ptrbuf++];
		}

		int skip() {
			int b;
			while ((b = readByte()) != -1) {
				if (b > ' ') {
					return b;
				}
			}
			return -1;
		}

		int nextInt() {
			int b = skip();
			if (b == -1) {
				// 原 java 抛 RuntimeException("No more integers (EOF)")，C++ 里直接返回 0
				return 0;
			}
			bool negative = false;
			if (b == '-') {
				negative = true;
				b = readByte();
			}
			int val = 0;
			while (b >= '0' && b <= '9') {
				val = val * 10 + (b - '0');
				b = readByte();
			}
			return negative ? -val : val;
		}

		// 原 java 用 StringBuilder 攒输出再 flush，这里每次直接 printf，flush 只刷标准输出
		void flush() {
			fflush(stdout);
		}
	};

	static void solve() {
		FastIO io;
		n = io.nextInt();
		m = io.nextInt();
		for (int i = 1; i <= n; i++) {
			arr[i] = io.nextInt();
		}
		root[0] = build(1, n);
		for (int i = 1, version, op, x, y; i <= m; i++) {
			version = io.nextInt();
			op = io.nextInt();
			x = io.nextInt();
			if (op == 1) {
				y = io.nextInt();
				root[i] = update(x, y, 1, n, root[version]);
			} else {
				root[i] = root[version];
				printf("%d\n", query(x, 1, n, root[i]));
			}
		}
		io.flush();
	}
};

#ifndef NO_MAIN
int main() {
	Code01_PointPersistent1::init();
	Code01_PointPersistent1::solve();
	return 0;
}
#endif