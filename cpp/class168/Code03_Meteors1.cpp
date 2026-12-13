// 陨石雨，第一种写法，java版
// 一共有n个国家，给定n个数字，表示每个国家希望收集到的陨石数量
// 一共有m个区域，1号区顺时针到2号区...m号区顺时针到1号区，即环形相连
// 每个区域只属于某一个国家，给定m个数字，表示每个区域归属给哪个国家
// 接下来会依次发生k场陨石雨，陨石雨格式 l r num，含义如下
// 从l号区域顺时针到r号区域发生了陨石雨，每个区域都增加num个陨石
// 打印每个国家经历前几场陨石雨，可以达到收集要求，如果无法满足，打印"NIE"
// 1 <= n、m、k <= 3 * 10^5    1 <= 陨石数量 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3527
// 提交以下的code，提交时请把类名改成"Main"
// java实现的逻辑一定是正确的，但无法通过所有测试用例，内存使用过大
// 因为这道题只考虑C++能通过的空间极限，根本没考虑java的用户
// 想通过用C++实现，本节课Code03_Meteors3文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试
//
// C++ 移植说明：
// 1）Java 的 next 数组与 std::next 同名，改名为 nxt，含义不变
// 2）树状数组存的是差分，前缀和会到 3e5 * 1e9 = 3e14，必须 long long
// 3）环形区间：r < l 时把 r 加 m，把区域数组拉成 1..2m，查询时同时取 pos 和 pos+m

#include <iostream>

const int MAXN = 300001;

int n, m, k;

// 国家编号
int qid[MAXN];
// 国家的需求
int need[MAXN];

// 陨石雨的参数
int rainl[MAXN];
int rainr[MAXN];
int num[MAXN];

// 国家拥有的区域列表
int head[MAXN];
int nxt[MAXN];
int to[MAXN];
int cnt = 0;

// 树状数组，支持范围修改、单点查询
long long tree[MAXN << 1];

// 整体二分
int lset[MAXN];
int rset[MAXN];

// 每个国家的答案
int ans[MAXN];

void addEdge(int i, int v) {
	nxt[++cnt] = head[i];
	to[cnt] = v;
	head[i] = cnt;
}

int lowbit(int i) {
	return i & -i;
}

void add(int i, int v) {
	if (i <= 0) {
		return;
	}
	int siz = m * 2;
	while (i <= siz) {
		tree[i] += v;
		i += lowbit(i);
	}
}

void addRange(int l, int r, int v) {
	add(l, v);
	add(r + 1, -v);
}

long long query(int i) {
	long long ret = 0;
	while (i > 0) {
		ret += tree[i];
		i -= lowbit(i);
	}
	return ret;
}

// 整体二分：问题范围[ql..qr]是国家编号，答案范围[vl..vr]是"第几场陨石雨"
void compute(int ql, int qr, int vl, int vr) {
	if (ql > qr) {
		return;
	}
	if (vl == vr) {
		for (int i = ql; i <= qr; i++) {
			ans[qid[i]] = vl;
		}
	} else {
		int mid = (vl + vr) >> 1;
		// 把[vl..mid]这些场陨石雨打到差分上
		for (int i = vl; i <= mid; i++) {
			addRange(rainl[i], rainr[i], num[i]);
		}
		int lsiz = 0, rsiz = 0;
		for (int i = ql; i <= qr; i++) {
			int id = qid[i];
			long long satisfy = 0;
			for (int e = head[id]; e > 0; e = nxt[e]) {
				// to[e] 和 to[e]+m 都取，环形区间被拉成两倍长后正好对齐
				satisfy += query(to[e]) + query(to[e] + m);
				if (satisfy >= need[id]) {
					break;
				}
			}
			if (satisfy >= need[id]) {
				lset[++lsiz] = id;
			} else {
				need[id] -= (int) satisfy;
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
			addRange(rainl[i], rainr[i], -num[i]);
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
	for (int i = 1, nation; i <= m; i++) {
		std::cin >> nation;
		addEdge(nation, i);
	}
	for (int i = 1; i <= n; i++) {
		qid[i] = i;
		std::cin >> need[i];
	}
	std::cin >> k;
	for (int i = 1; i <= k; i++) {
		std::cin >> rainl[i] >> rainr[i] >> num[i];
		if (rainr[i] < rainl[i]) {
			rainr[i] += m;
		}
	}
	// 答案范围[1..k+1]，第k+1场陨石雨认为满足不了要求
	compute(1, n, 1, k + 1);
	for (int i = 1; i <= n; i++) {
		if (ans[i] == k + 1) {
			std::cout << "NIE" << "\n";
		} else {
			std::cout << ans[i] << "\n";
		}
	}
	return 0;
}

#endif