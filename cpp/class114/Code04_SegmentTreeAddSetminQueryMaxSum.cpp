// ============================================================
// 第 114 集【扩展】线段树专题5-开点线段树、区间最值和历史最值  ·  Code04_SegmentTreeAddSetminQueryMaxSum
// 题目：范围增加 + 区间最值操作（吉司机线段树 · 对数器验证版）
//   长度 n 的数组，四种操作：区间加、区间 chmin、查区间最大值、查区间和。
// 题目链接：无（原 java 用随机对数器自验证）
// 原文件  ：src/class114/Code04_SegmentTreeAddSetminQueryMaxSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SegmentTreeAddSetminQueryMaxSum.cpp -o Code04
// 说明    ：本题是第 5 题（历史最值）的「去掉历史信息」版本，
//           把 maxAdd / otherAdd 两个标记当成第 5 题 maxAddTop / otherAddTop 的特例即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 线段树范围增加操作 + 区间最值操作
// 给定一个长度为n的数组arr，实现支持以下四种操作的结构
// 操作 0 l r x : 把arr[l..r]范围的每个数v，增加x
// 操作 1 l r x : 把arr[l..r]范围的每个数v，更新成min(v, x)
// 操作 2 l r   : 查询arr[l..r]范围上的最大值
// 操作 3 l r   : 查询arr[l..r]范围上的累加和
// 对数器验证

// 保留原 Java 类名
struct Code04_SegmentTreeAddSetminQueryMaxSum {

	static const int MAXN = 500001;

	static const long long LOWEST = LLONG_MIN;

	// 原始数组
	inline static int arr[MAXN];

	// 累加和信息(查询信息)
	inline static long long sum[MAXN << 2];

	// 最大值信息(只是查询信息，不再是懒更新信息，懒更新功能被maxAdd数组替代了)
	// 原 Java 叫 max，会和 std::max 撞名，C++ 版沿用作者自己的命名 maxv
	inline static long long maxv[MAXN << 2];

	// 最大值个数(查询信息)
	inline static int cnt[MAXN << 2];

	// 严格次大值(查询信息)
	inline static long long sem[MAXN << 2];

	// 最大值的增加幅度(懒更新信息)
	inline static long long maxAdd[MAXN << 2];

	// 除最大值以外其他数字的增加幅度(懒更新信息)
	inline static long long otherAdd[MAXN << 2];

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

	static void lazy(int i, int n, long long maxAddv, long long otherAddv) {
		sum[i] += maxAddv * cnt[i] + otherAddv * (n - cnt[i]);
		maxv[i] += maxAddv;
		sem[i] += sem[i] == LOWEST ? 0 : otherAddv;
		maxAdd[i] += maxAddv;
		otherAdd[i] += otherAddv;
	}

	static void down(int i, int ln, int rn) {
		int l = i << 1;
		int r = i << 1 | 1;
		// 为什么拿全局最大值不写成 : tmp = max[i]
		// 因为父亲范围的最大值可能已经被懒更新任务修改过了
		// 现在希望拿的是懒更新之前的最大值
		// 子范围的max值没有修改过，所以写成 : tmp = Math.max(max[l], max[r])
		long long tmp = std::max(maxv[l], maxv[r]);
		if (maxv[l] == tmp) {
			lazy(l, ln, maxAdd[i], otherAdd[i]);
		} else {
			lazy(l, ln, otherAdd[i], otherAdd[i]);
		}
		if (maxv[r] == tmp) {
			lazy(r, rn, maxAdd[i], otherAdd[i]);
		} else {
			lazy(r, rn, otherAdd[i], otherAdd[i]);
		}
		maxAdd[i] = otherAdd[i] = 0;
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			sum[i] = maxv[i] = arr[l];
			sem[i] = LOWEST;
			cnt[i] = 1;
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
		maxAdd[i] = otherAdd[i] = 0;
	}

	static void add(int jobl, int jobr, long long jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, r - l + 1, jobv, jobv);
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			if (jobl <= mid) {
				add(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static void setMin(int jobl, int jobr, long long jobv, int l, int r, int i) {
		if (jobv >= maxv[i]) {
			return;
		}
		if (jobl <= l && r <= jobr && sem[i] < jobv) {
			lazy(i, r - l + 1, jobv - maxv[i], 0);
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			if (jobl <= mid) {
				setMin(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				setMin(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static long long querySum(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i];
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			long long ans = 0;
			if (jobl <= mid) {
				ans += querySum(jobl, jobr, l, mid, i << 1);
			}
			if (jobr > mid) {
				ans += querySum(jobl, jobr, mid + 1, r, i << 1 | 1);
			}
			return ans;
		}
	}

	static long long queryMax(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return maxv[i];
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			long long ans = LONG_LONG_MIN;
			if (jobl <= mid) {
				ans = std::max(ans, queryMax(jobl, jobr, l, mid, i << 1));
			}
			if (jobr > mid) {
				ans = std::max(ans, queryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
			}
			return ans;
		}
	}

	// 为了验证
	static void randomArray(int n, int v) {
		for (int i = 1; i <= n; i++) {
			arr[i] = (int) (rand() % (2 * v + 1)) - v;
		}
	}

	// 为了验证
	static void checkAdd(vector<long long>& check, int jobl, int jobr, long long jobv) {
		for (int i = jobl; i <= jobr; i++) {
			check[i] += jobv;
		}
	}

	// 为了验证
	static void checkSetMin(vector<long long>& check, int jobl, int jobr, long long jobv) {
		for (int i = jobl; i <= jobr; i++) {
			check[i] = std::min(check[i], jobv);
		}
	}

	// 为了验证
	static long long checkQueryMax(vector<long long>& check, int jobl, int jobr) {
		long long ans = LOWEST;
		for (int i = jobl; i <= jobr; i++) {
			ans = std::max(ans, check[i]);
		}
		return ans;
	}

	// 为了验证
	static long long checkQuerySum(vector<long long>& check, int jobl, int jobr) {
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
		vector<long long> check(n + 1);
		for (int i = 1; i <= n; i++) {
			check[i] = arr[i];
		}
		build(1, n, 1);
		for (int i = 1, op, a, b, jobl, jobr, jobv; i <= t; i++) {
			op = (int) (rand() % 4);
			a = (int) (rand() % n) + 1;
			b = (int) (rand() % n) + 1;
			jobl = std::min(a, b);
			jobr = std::max(a, b);
			if (op == 0) {
				jobv = (int) (rand() % (2 * v + 1)) - v;
				add(jobl, jobr, jobv, 1, n, 1);
				checkAdd(check, jobl, jobr, jobv);
			} else if (op == 1) {
				jobv = (int) (rand() % (2 * v + 1)) - v;
				setMin(jobl, jobr, jobv, 1, n, 1);
				checkSetMin(check, jobl, jobr, jobv);
			} else if (op == 2) {
				long long ans1 = queryMax(jobl, jobr, 1, n, 1);
				long long ans2 = checkQueryMax(check, jobl, jobr);
				if (ans1 != ans2) {
					printf("出错了!\n");
				}
			} else {
				long long ans1 = querySum(jobl, jobr, 1, n, 1);
				long long ans2 = checkQuerySum(check, jobl, jobr);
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
	Code04_SegmentTreeAddSetminQueryMaxSum::runRandomTest();
	return 0;
}
#endif