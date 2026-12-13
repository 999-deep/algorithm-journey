// ============================================================
// 第 157 集【挺难】可持久化线段树和标记永久化  ·  Code04_TagPermanentization1
// 题目：标记永久化，范围增加 + 查询累加和（洛谷 P3372 线段树模版1）
//   长度为 n 的数组 arr，下标 1~n，m 条操作：
//   1 x y k : 将区间 [x, y] 每个数加上 k
//   2 x y   : 打印区间 [x, y] 的累加和
//   这就是普通线段树，请用标记永久化的方式实现。1 <= n, m <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3372
// 原文件  ：src/class157/Code04_TagPermanentization1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_TagPermanentization1.cpp -o Code04
// 提交时把结构体名改成 Main（原 java 注释也是这么写）
// ============================================================
#include <cstdio>

// 标记永久化，范围增加 + 查询累加和，java版
// 给定一个长度为n的数组arr，下标1~n，一共有m条操作，操作类型如下
// 1 x y k : 将区间[x, y]每个数加上k
// 2 x y   : 打印区间[x, y]的累加和
// 这就是普通线段树，请用标记永久化的方式实现
// 测试链接 : https://www.luogu.com.cn/problem/P3372
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// C++ 移植说明：
// 1) 原 Java 的类改成 struct，类名、方法名、变量名、中文注释原样保留，字段全部 public；
// 2) 原 Java 的 long[] 一律换成 long long；
// 3) static 数组不在算法函数里 memset：build() 会把 addTag 全部写成 0，init() 只做统一入口，
//    solve() 开头显式调用 init()；
// 4) 原 Java 用 BufferedReader + StreamTokenizer，C++ 用快速读入 + printf 输出。
struct Code04_TagPermanentization1 {

	static const int MAXN = 100001;

	static inline long long arr[MAXN];

	// 不是真实累加和，而是之前的任务中
	// 不考虑被上方范围截住的任务，只考虑来到当前范围 或者 往下走的任务
	// 累加和变成了什么
	static inline long long sum[MAXN << 2];

	// 不再是懒更新信息，变成标记信息
	static inline long long addTag[MAXN << 2];

	// 统一初始化入口：本实现只有一个静态线段树，build() 会覆盖 sum / addTag，这里无需清数组
	static void init() {
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			sum[i] = arr[l];
		} else {
			int mid = (l + r) / 2;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			sum[i] = sum[i << 1] + sum[i << 1 | 1];
		}
		addTag[i] = 0;
	}

	static void add(int jobl, int jobr, long long jobv, int l, int r, int i) {
		int a = jobl > l ? jobl : l;
		int b = jobr < r ? jobr : r;
		sum[i] += jobv * (b - a + 1);
		if (jobl <= l && r <= jobr) {
			addTag[i] += jobv;
		} else {
			int mid = (l + r) / 2;
			if (jobl <= mid) {
				add(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
		}
	}

	static long long query(int jobl, int jobr, long long addHistory, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i] + addHistory * (r - l + 1);
		}
		int mid = (l + r) >> 1;
		long long ans = 0;
		if (jobl <= mid) {
			ans += query(jobl, jobr, addHistory + addTag[i], l, mid, i << 1);
		}
		if (jobr > mid) {
			ans += query(jobl, jobr, addHistory + addTag[i], mid + 1, r, i << 1 | 1);
		}
		return ans;
	}

	static inline int readInt() {
		int b = getchar();
		while (b != EOF && b != '-' && (b < '0' || b > '9')) {
			b = getchar();
		}
		bool negative = false;
		if (b == '-') {
			negative = true;
			b = getchar();
		}
		int val = 0;
		while (b >= '0' && b <= '9') {
			val = val * 10 + (b - '0');
			b = getchar();
		}
		return negative ? -val : val;
	}

	static inline long long readLong() {
		int b = getchar();
		while (b != EOF && b != '-' && (b < '0' || b > '9')) {
			b = getchar();
		}
		bool negative = false;
		if (b == '-') {
			negative = true;
			b = getchar();
		}
		long long val = 0;
		while (b >= '0' && b <= '9') {
			val = val * 10 + (b - '0');
			b = getchar();
		}
		return negative ? -val : val;
	}

	static void solve() {
		int n = readInt();
		int m = readInt();
		for (int i = 1; i <= n; i++) {
			arr[i] = readLong();
		}
		build(1, n, 1);
		int op, jobl, jobr;
		long long jobv;
		for (int i = 1; i <= m; i++) {
			op = readInt();
			if (op == 1) {
				jobl = readInt();
				jobr = readInt();
				jobv = readLong();
				add(jobl, jobr, jobv, 1, n, 1);
			} else {
				jobl = readInt();
				jobr = readInt();
				printf("%lld\n", query(jobl, jobr, 0, 1, n, 1));
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	Code04_TagPermanentization1::init();
	Code04_TagPermanentization1::solve();
	return 0;
}
#endif