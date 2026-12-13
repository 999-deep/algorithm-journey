// 范围最大异或和，java版
// 给定一个长度为n的数组arr，下标1~n，接下来有q条查询，格式如下
// 查询 l r : arr[l..r]中选若干个数，打印最大的异或和
// 1 <= n、q <= 5 * 10^5
// 0 <= arr[i] <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/CF1100F
// 测试链接 : https://codeforces.com/problemset/problem/1100/F
//
// C++ 移植说明：
// 1）Java 的 int[] basis 形参在 C++ 里是 int* basis，调用处传 baset[i] 即可
// 2）Java 的 `num >> i == 1` 依赖“移位优先级高于等于”，C++ 里直接写成 ((num >> i) & 1)，语义一致
// 3）清空动作（ans）集中在 init()，main / tests 显式调用；
//    baset 每层递归都会重算，不需要整体清空

#include <iostream>
#include <cstring>

const int MAXN = 500001;

const int BIT = 21;

int n, q;

int arr[MAXN];

int qid[MAXN];

int l[MAXN];

int r[MAXN];

// baset[i] : 从分割点 mid 到 i 这个区间线性基
int baset[MAXN][BIT + 1];

int tmp[BIT + 1];

int lset[MAXN];

int rset[MAXN];

int ans[MAXN];

void init() {
	std::memset(ans, 0, sizeof(ans));
}

void insert(int* basis, int num) {
	for (int i = BIT; i >= 0; i--) {
		if (((num >> i) & 1) == 1) {
			if (basis[i] == 0) {
				basis[i] = num;
				return;
			}
			num ^= basis[i];
		}
	}
}

void clear(int* basis) {
	for (int i = 0; i <= BIT; i++) {
		basis[i] = 0;
	}
}

int maxEor(int* basis) {
	int ret = 0;
	for (int i = BIT; i >= 0; i--) {
		ret = std::max(ret, ret ^ basis[i]);
	}
	return ret;
}

void clone(int* b1, int* b2) {
	for (int i = 0; i <= BIT; i++) {
		b1[i] = b2[i];
	}
}

void merge(int* b1, int* b2) {
	clone(tmp, b1);
	for (int i = 0; i <= BIT; i++) {
		insert(tmp, b2[i]);
	}
}

void compute(int ql, int qr, int vl, int vr) {
	if (ql > qr) {
		return;
	}
	if (vl == vr) {
		for (int i = ql; i <= qr; i++) {
			ans[qid[i]] = arr[vl];
		}
	} else {
		int mid = (vl + vr) >> 1;
		clear(baset[mid]);
		insert(baset[mid], arr[mid]);
		for (int i = mid - 1; i >= vl; i--) {
			clone(baset[i], baset[i + 1]);
			insert(baset[i], arr[i]);
		}
		for (int i = mid + 1; i <= vr; i++) {
			clone(baset[i], baset[i - 1]);
			insert(baset[i], arr[i]);
		}
		int lsiz = 0, rsiz = 0, id;
		for (int i = ql; i <= qr; i++) {
			id = qid[i];
			if (r[id] < mid) {
				lset[++lsiz] = id;
			} else if (l[id] > mid) {
				rset[++rsiz] = id;
			} else {
				merge(baset[l[id]], baset[r[id]]);
				ans[id] = maxEor(tmp);
			}
		}
		for (int i = 1; i <= lsiz; i++) {
			qid[ql + i - 1] = lset[i];
		}
		for (int i = 1; i <= rsiz; i++) {
			qid[ql + lsiz + i - 1] = rset[i];
		}
		compute(ql, ql + lsiz - 1, vl, mid);
		compute(ql + lsiz, ql + lsiz + rsiz - 1, mid + 1, vr);
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	init();
	for (int i = 1; i <= n; i++) {
		std::cin >> arr[i];
	}
	std::cin >> q;
	for (int i = 1; i <= q; i++) {
		qid[i] = i;
		std::cin >> l[i] >> r[i];
	}
	compute(1, q, 1, n);
	for (int i = 1; i <= q; i++) {
		std::cout << ans[i] << '\n';
	}
	return 0;
}

#endif