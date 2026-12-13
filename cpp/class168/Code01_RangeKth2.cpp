// 区间内第k小，第二种写法，java版
// 给定一个长度为n的数组，接下来有m条查询，格式如下
// 查询 l r k : 打印[l..r]范围内第k小的值
// 1 <= n、m <= 2 * 10^5
// 1 <= 数组中的数字 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3834
// 本题是讲解157，可持久化线段树模版题，现在作为整体二分的模版题
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// 第二种写法和第一种的区别（本集最关键的一句话）：
// 第一种写法每一层递归结束后把树状数组清空（只留[vl..mid]），所以往右走时要 k -= satisfy；
// 第二种写法用全局游标 used，树状数组里永远是"排名<=used"的全体数字，是累计的，
// 所以往右走时不用减 k：satisfy 本身就是"排名<=mid2 的个数"，和原 k 直接比即可，
// 两种写法判定条件等价（satisfy2 - satisfy >= k - satisfy  <=>  satisfy2 >= k）
//
// C++ 移植说明：
// 1）Java 的 int[][] arr 不能直接 std::sort，改成 struct Number { i, v }
// 2）Java 的 FastReader 换成 cin 关同步

#include <iostream>
#include <algorithm>

const int MAXN = 200001;

struct Number {
	int i, v;
};

bool numberCmp(const Number& x, const Number& y) {
	return x.v < y.v;
}

int n, m;

Number arr[MAXN];

int qid[MAXN];
int l[MAXN];
int r[MAXN];
int k[MAXN];

int tree[MAXN];

// 数据的使用数量：树状数组里现在放着排名[1..used]的数字
int used = 0;

int lset[MAXN];
int rset[MAXN];

int ans[MAXN];

int lowbit(int i) {
	return i & -i;
}

void add(int i, int v) {
	while (i <= n) {
		tree[i] += v;
		i += lowbit(i);
	}
}

int sum(int i) {
	int ret = 0;
	while (i > 0) {
		ret += tree[i];
		i -= lowbit(i);
	}
	return ret;
}

int query(int jobl, int jobr) {
	return sum(jobr) - sum(jobl - 1);
}

// 整体二分的第二种写法
void compute(int ql, int qr, int vl, int vr) {
	if (ql > qr) {
		return;
	}
	if (vl == vr) {
		for (int i = ql; i <= qr; i++) {
			ans[qid[i]] = arr[vl].v;
		}
	} else {
		int mid = (vl + vr) / 2;
		// 数据不够就叠加
		while (used < mid) {
			used++;
			add(arr[used].i, 1);
		}
		// 数据超了就撤销
		while (used > mid) {
			add(arr[used].i, -1);
			used--;
		}
		int lsiz = 0, rsiz = 0;
		for (int i = ql; i <= qr; i++) {
			int id = qid[i];
			int satisfy = query(l[id], r[id]);
			if (satisfy >= k[id]) {
				lset[++lsiz] = id;
			} else {
				// 这里不减k，因为树里的数字是累计的
				rset[++rsiz] = id;
			}
		}
		for (int i = 1; i <= lsiz; i++) {
			qid[ql + i - 1] = lset[i];
		}
		for (int i = 1; i <= rsiz; i++) {
			qid[ql + lsiz + i - 1] = rset[i];
		}
		compute(ql, ql + lsiz - 1, vl, mid);
		compute(ql + lsiz, qr, mid + 1, vr);
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		arr[i].i = i;
		std::cin >> arr[i].v;
	}
	for (int i = 1; i <= m; i++) {
		qid[i] = i;
		std::cin >> l[i] >> r[i] >> k[i];
	}
	std::sort(arr + 1, arr + n + 1, numberCmp);
	compute(1, m, 1, n);
	for (int i = 1; i <= m; i++) {
		std::cout << ans[i] << "\n";
	}
	return 0;
}

#endif