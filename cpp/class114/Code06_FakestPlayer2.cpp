// ============================================================
// 第 114 集【扩展】线段树专题5-开点线段树、区间最值和历史最值  ·  Code06_FakestPlayer2
// 题目：最假女选手（LOJ #6565 / 洛谷 P10639）· 作者手写 C++ 版
//   长度 n 的数组，六种操作：区间加、区间 chmax、区间 chmin、
//   查区间和、查区间最大值、查区间最小值。
// 题目链接：https://loj.ac/p/6565
//           https://www.luogu.com.cn/problem/P10639
// 原文件  ：src/class114/Code06_FakestPlayer2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_FakestPlayer2.cpp -o Code06b
// 说明    ：原 java 文件整体是一份「注释掉的 C++ 代码」，本文件把它原样启用，
//           为了和本套笔记的其它文件统一（类内静态数组 + 可被 tests.cpp include），
//           外面套了一层同名 struct，成员名、逻辑、注释都保持不变。
//           提交时把 struct 名改成 Main 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最假女选手，C++版
// 这道题课上没讲，也是吉司机线段树的经典模版题
// 这道题不涉及历史最值，所以比题目5简单
// 如果理解了题目5，完全可以看懂如下的代码
// 给定一个长度为n的数组arr，然后是m条操作，类型如下
// 操作 1 l r x : arr[l..r]范围内，每个数都加上x
// 操作 2 l r x : arr[l..r]范围内，小于x的数都变成x
// 操作 3 l r x : arr[l..r]范围内，大于x的数都变成x
// 操作 4 l r   : 查询arr[l..r]累加和
// 操作 5 l r   : 查询arr[l..r]最大值
// 操作 6 l r   : 查询arr[l..r]最小值
// 1 <= n、m <= 5 * 10^5    累加和需要long类型
// 测试链接 : https://loj.ac/p/6565
// 测试链接 : https://www.luogu.com.cn/problem/P10639
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

using ll = long long;

// 保留原 Java 类名
struct Code06_FakestPlayer2 {

	static const int MAXN = 500001;
	static const int INF = 1000000001;
	inline static int n, m;

	inline static int arr[MAXN];
	inline static ll sum[MAXN << 2];

	inline static int maxv[MAXN << 2];
	inline static int cntMax[MAXN << 2];
	inline static int sem[MAXN << 2];

	inline static int minv[MAXN << 2];
	inline static int cntMin[MAXN << 2];
	inline static int sim[MAXN << 2];

	inline static int addTag[MAXN << 2];

	static void up(int i) {
		int l = i << 1;
		int r = i << 1 | 1;
		sum[i] = sum[l] + sum[r];
		if (maxv[l] > maxv[r]) {
			maxv[i] = maxv[l];
			cntMax[i] = cntMax[l];
			sem[i] = max(sem[l], maxv[r]);
		} else if (maxv[l] < maxv[r]) {
			maxv[i] = maxv[r];
			cntMax[i] = cntMax[r];
			sem[i] = max(maxv[l], sem[r]);
		} else {
			maxv[i] = maxv[l];
			cntMax[i] = cntMax[l] + cntMax[r];
			sem[i] = max(sem[l], sem[r]);
		}
		if (minv[l] < minv[r]) {
			minv[i] = minv[l];
			cntMin[i] = cntMin[l];
			sim[i] = min(sim[l], minv[r]);
		} else if (minv[l] > minv[r]) {
			minv[i] = minv[r];
			cntMin[i] = cntMin[r];
			sim[i] = min(minv[l], sim[r]);
		} else {
			minv[i] = minv[l];
			cntMin[i] = cntMin[l] + cntMin[r];
			sim[i] = min(sim[l], sim[r]);
		}
	}

	static void lazyAdd(int i, int n, int v) {
		sum[i] += 1LL * v * n;
		maxv[i] += v;
		sem[i] += sem[i] == -INF ? 0 : v;
		minv[i] += v;
		sim[i] += sim[i] == INF ? 0 : v;
		addTag[i] += v;
	}

	static void lazySetMin(int i, int v) {
		sum[i] += 1LL * (v - maxv[i]) * cntMax[i];
		if (minv[i] == maxv[i]) {
			minv[i] = v;
		} else if (sim[i] == maxv[i]) {
			sim[i] = v;
		}
		maxv[i] = v;
	}

	static void lazySetMax(int i, int v) {
		sum[i] += 1LL * (v - minv[i]) * cntMin[i];
		if (maxv[i] == minv[i]) {
			maxv[i] = v;
		} else if (sem[i] == minv[i]) {
			sem[i] = v;
		}
		minv[i] = v;
	}

	static void down(int i, int ln, int rn) {
		int l = i << 1;
		int r = i << 1 | 1;
		if (addTag[i] != 0) {
			lazyAdd(l, ln, addTag[i]);
			lazyAdd(r, rn, addTag[i]);
			addTag[i] = 0;
		}
		if (maxv[l] > maxv[i]) {
			lazySetMin(l, maxv[i]);
		}
		if (minv[l] < minv[i]) {
			lazySetMax(l, minv[i]);
		}
		if (maxv[r] > maxv[i]) {
			lazySetMin(r, maxv[i]);
		}
		if (minv[r] < minv[i]) {
			lazySetMax(r, minv[i]);
		}
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			sum[i] = maxv[i] = minv[i] = arr[l];
			sem[i] = -INF;
			sim[i] = INF;
			cntMax[i] = cntMin[i] = 1;
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
		addTag[i] = 0;
	}

	static void add(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazyAdd(i, r - l + 1, jobv);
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

	static void setMax(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobv <= minv[i]) {
			return;
		}
		if (jobl <= l && r <= jobr && jobv < sim[i]) {
			lazySetMax(i, jobv);
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			if (jobl <= mid) {
				setMax(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				setMax(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static void setMin(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobv >= maxv[i]) {
			return;
		}
		if (jobl <= l && r <= jobr && sem[i] < jobv) {
			lazySetMin(i, jobv);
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

	static ll querySum(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i];
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			ll ans = 0;
			if (jobl <= mid) {
				ans += querySum(jobl, jobr, l, mid, i << 1);
			}
			if (jobr > mid) {
				ans += querySum(jobl, jobr, mid + 1, r, i << 1 | 1);
			}
			return ans;
		}
	}

	static int queryMax(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return maxv[i];
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			int ans = -INF;
			if (jobl <= mid) {
				ans = max(ans, queryMax(jobl, jobr, l, mid, i << 1));
			}
			if (jobr > mid) {
				ans = max(ans, queryMax(jobl, jobr, mid + 1, r, i << 1 | 1));
			}
			return ans;
		}
	}

	static int queryMin(int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return minv[i];
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			int ans = INF;
			if (jobl <= mid) {
				ans = min(ans, queryMin(jobl, jobr, l, mid, i << 1));
			}
			if (jobr > mid) {
				ans = min(ans, queryMin(jobl, jobr, mid + 1, r, i << 1 | 1));
			}
			return ans;
		}
	}

	static void solve() {
		ios::sync_with_stdio(false);
		cin.tie(nullptr);
		cin >> n;
		for (int i = 1; i <= n; i++) {
			cin >> arr[i];
		}
		build(1, n, 1);
		cin >> m;
		for (int i = 1, op, l, r, x; i <= m; i++) {
			cin >> op;
			cin >> l;
			cin >> r;
			if (op == 1) {
				cin >> x;
				add(l, r, x, 1, n, 1);
			} else if (op == 2) {
				cin >> x;
				setMax(l, r, x, 1, n, 1);
			} else if (op == 3) {
				cin >> x;
				setMin(l, r, x, 1, n, 1);
			} else if (op == 4) {
				cout << querySum(l, r, 1, n, 1) << "\n";
			} else if (op == 5) {
				cout << queryMax(l, r, 1, n, 1) << "\n";
			} else {
				cout << queryMin(l, r, 1, n, 1) << "\n";
			}
		}
	}
};

#ifndef NO_MAIN
int main() {
	Code06_FakestPlayer2::solve();
	return 0;
}
#endif