// ============================================================
// 第 114 集【扩展】线段树专题5-开点线段树、区间最值和历史最值  ·  Code03_SegmentTreeSetminQueryMaxSum1
// 题目：线段树的区间最值操作（吉司机线段树 · 对数器验证版）
//   长度 n 的数组，三种操作：区间 chmin（a[i]=min(a[i],x)）、查区间最大值、
//   查区间和，要求 O(n log n + m log n)。
// 题目链接：无（原 java 用随机对数器自验证）
// 原文件  ：src/class114/Code03_SegmentTreeSetminQueryMaxSum1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SegmentTreeSetminQueryMaxSum1.cpp -o Code03
// 说明    ：本文件是「对数器」版本，main 直接跑 100 万次随机操作与暴力对拍。
//           带真实输入输出的提交版见 Code03_SegmentTreeSetminQueryMaxSum2.cpp（HDU 5306）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 线段树的区间最值操作
// 给定一个长度为n的数组arr，实现支持以下三种操作的结构
// 操作 0 l r x : 把arr[l..r]范围的每个数v，更新成min(v, x)
// 操作 1 l r   : 查询arr[l..r]范围上的最大值
// 操作 2 l r   : 查询arr[l..r]范围上的累加和
// 三种操作一共调用m次，做到时间复杂度O(n * log n + m * log n)
// 对数器验证

// 保留原 Java 类名
struct Code03_SegmentTreeSetminQueryMaxSum1 {

	static const int MAXN = 100001;

	// 假设初始数组中的值不会出现比LOWEST还小的值
	// 假设更新操作时jobv的数值也不会出现比LOWEST还小的值
	static const int LOWEST = -100001;

	// 原始数组
	inline static int arr[MAXN];

	// 累加和
	inline static long long sum[MAXN << 2];

	// 最大值(既是查询信息也是懒更新信息，课上已经讲解了)
	// 注意：原 Java 叫 max，C++ 里 max 会和 std::max 撞（成员名会遮住 std::max），
	// 所以改名为 maxv；原作者的 C++ 版（Code05/Code06）本来就用 maxv，命名统一。
	inline static int maxv[MAXN << 2];

	// 最大值个数
	inline static int cnt[MAXN << 2];

	// 严格次大值(second max)
	inline static int sem[MAXN << 2];

	static void up(int i) {
		int l = i << 1;
		int r = i << 1 | 1;
		sum[i] = sum[l] + sum[r];
		maxv[i] = std::max(maxv[l], maxv[r]);
		if (maxv[l] > maxv[r]) {
			cnt[i] = cnt[l];
			sem[i] = std::max(sem[l], maxv[r]);
		} else if (maxv[l] < maxv[r]) {
			cnt[i] = cnt[r];
			sem[i] = std::max(maxv[l], sem[r]);
		} else {
			cnt[i] = cnt[l] + cnt[r];
			sem[i] = std::max(sem[l], sem[r]);
		}
	}

	static void down(int i) {
		lazy(i << 1, maxv[i]);
		lazy(i << 1 | 1, maxv[i]);
	}

	// 一定是没有颠覆掉次大值的懒更新信息下发，也就是说：
	// 最大值被压成v，并且v > 严格次大值的情况下
	// sum和max怎么调整
	static void lazy(int i, int v) {
		if (v < maxv[i]) {
			sum[i] -= ((long long) maxv[i] - v) * cnt[i];
			maxv[i] = v;
		}
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			sum[i] = maxv[i] = arr[l];
			cnt[i] = 1;
			sem[i] = LOWEST;
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
	}

	static void setMin(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobv >= maxv[i]) {
			return;
		}
		if (jobl <= l && r <= jobr && sem[i] < jobv) {
			lazy(i, jobv);
		} else {
			// 1) 任务没有全包
			// 2) jobv <= sem[i]
			down(i);
			int mid = (l + r) >> 1;
			if (jobl <= mid) {
				setMin(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				setMin(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static int queryMax(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return maxv[i];
		}
		down(i);
		int mid = (l + r) >> 1;
		int ans = INT_MIN;
		if (jobl <= mid) {
			ans = std::max(ans, queryMax(jobl, jobr, l, mid, i << 1));
		}
		if (jobr > mid) {
			ans = std::max(ans, queryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
		}
		return ans;
	}

	static long long querySum(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i];
		}
		down(i);
		int mid = (l + r) >> 1;
		long long ans = 0;
		if (jobl <= mid) {
			ans += querySum(jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			ans += querySum(jobl, jobr, mid + 1, r, i << 1 | 1);
		}
		return ans;
	}

	// 为了验证
	static void randomArray(int n, int v) {
		for (int i = 1; i <= n; i++) {
			arr[i] = (int) (rand() % (2 * v + 1)) - v;
		}
	}

	// 为了验证
	static void checkSetMin(int check[], int jobl, int jobr, int jobv) {
		for (int i = jobl; i <= jobr; i++) {
			check[i] = std::min(check[i], jobv);
		}
	}

	// 为了验证
	static int checkQueryMax(int check[], int jobl, int jobr) {
		int ans = INT_MIN;
		for (int i = jobl; i <= jobr; i++) {
			ans = std::max(ans, check[i]);
		}
		return ans;
	}

	// 为了验证
	static long long checkQuerySum(int check[], int jobl, int jobr) {
		long long ans = 0;
		for (int i = jobl; i <= jobr; i++) {
			ans += check[i];
		}
		return ans;
	}

	static void runRandomTest() {
		printf("测试开始\n");
		int n = 2000;
		int v = 5000;
		int t = 1000000;
		randomArray(n, v);
		vector<int> check(n + 1);
		for (int i = 1; i <= n; i++) {
			check[i] = arr[i];
		}
		build(1, n, 1);
		for (int i = 1, op, a, b, jobl, jobr, jobv; i <= t; i++) {
			op = (int) (rand() % 3);
			a = (int) (rand() % n) + 1;
			b = (int) (rand() % n) + 1;
			jobl = std::min(a, b);
			jobr = std::max(a, b);
			if (op == 0) {
				jobv = (int) (rand() % (2 * v + 1)) - v;
				setMin(jobl, jobr, jobv, 1, n, 1);
				checkSetMin(check.data(), jobl, jobr, jobv);
			} else if (op == 1) {
				int ans1 = queryMax(jobl, jobr, 1, n, 1);
				int ans2 = checkQueryMax(check.data(), jobl, jobr);
				if (ans1 != ans2) {
					printf("出错了!\n");
				}
			} else {
				long long ans1 = querySum(jobl, jobr, 1, n, 1);
				long long ans2 = checkQuerySum(check.data(), jobl, jobr);
				if (ans1 != ans2) {
					printf("出错了!\n");
				}
			}
		}
		printf("测试结束\n");
	}
};

#ifndef NO_MAIN
int main() {
	srand(20251211u);
	Code03_SegmentTreeSetminQueryMaxSum1::runRandomTest();
	return 0;
}
#endif