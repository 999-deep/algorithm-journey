// 区间内第k小，第一种写法，java版
// 给定一个长度为n的数组，接下来有m条查询，格式如下
// 查询 l r k : 打印[l..r]范围内第k小的值
// 1 <= n、m <= 2 * 10^5
// 1 <= 数组中的数字 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3834
// 本题是讲解157，可持久化线段树模版题，现在作为整体二分的模版题
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）Java 的 int[][] arr 在 C++ 里不能直接交给 std::sort（数组类型不可整体赋值），
//    改成 struct Number { i, v }，语义完全一致
// 2）Java 的 FastReader 是手写 fread 读入，C++ 用 cin 关同步，两者等价
// 3）l、r、k 三个数组与 query / 函数形参同名属于变量遮蔽，不影响结果，保留 Java 命名

#include <iostream>
#include <algorithm>

const int MAXN = 200001;

// 位置i，数值v
struct Number {
	int i, v;
};

bool numberCmp(const Number& x, const Number& y) {
	return x.v < y.v;
}

int n, m;

// 按数值升序排好后，下标就是数值的排名
Number arr[MAXN];

// 查询
int qid[MAXN];
int l[MAXN];
int r[MAXN];
int k[MAXN];

// 树状数组
int tree[MAXN];

// 整体二分
int lset[MAXN];
int rset[MAXN];

// 查询的答案
int ans[MAXN];

int lowbit(int i) {
	return i & -i;
}

// 树状数组中增加i位置的词频
void add(int i, int v) {
	while (i <= n) {
		tree[i] += v;
		i += lowbit(i);
	}
}

// 树状数组中查询[1~i]范围的词频累加和
int sum(int i) {
	int ret = 0;
	while (i > 0) {
		ret += tree[i];
		i -= lowbit(i);
	}
	return ret;
}

// 树状数组中查询[l~r]范围的词频累加和
int query(int jobl, int jobr) {
	return sum(jobr) - sum(jobl - 1);
}

// 整体二分的第一种写法
// 问题范围[ql..qr]，答案范围[vl..vr]，答案范围的每个下标都是数字的排名
void compute(int ql, int qr, int vl, int vr) {
	if (ql > qr) {
		return;
	}
	if (vl == vr) {
		for (int i = ql; i <= qr; i++) {
			ans[qid[i]] = arr[vl].v;
		}
	} else {
		// 修改数据状况：把排名在[vl..mid]的数字插入树状数组
		int mid = (vl + vr) / 2;
		for (int i = vl; i <= mid; i++) {
			add(arr[i].i, 1);
		}
		// 检查每个问题并划分左右
		int lsiz = 0, rsiz = 0;
		for (int i = ql; i <= qr; i++) {
			int id = qid[i];
			// 树里只有排名<=mid的数字，所以这就是[l..r]里排名<=mid的个数
			int satisfy = query(l[id], r[id]);
			if (satisfy >= k[id]) {
				lset[++lsiz] = id;
			} else {
				k[id] -= satisfy;
				rset[++rsiz] = id;
			}
		}
		for (int i = 1; i <= lsiz; i++) {
			qid[ql + i - 1] = lset[i];
		}
		for (int i = 1; i <= rsiz; i++) {
			qid[ql + lsiz + i - 1] = rset[i];
		}
		// 撤回数据状况
		for (int i = vl; i <= mid; i++) {
			add(arr[i].i, -1);
		}
		// 左右两侧各自递归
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