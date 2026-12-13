// 最小异或查询，C++版 -> C++17版（二版：cin 读入 + cout 输出，逻辑同 java 版）
// 一共有q条操作，每种操作是如下三种类型中的一种
// 操作 1 x : 黑板上写上一个数字x，同一种数字可以出现多次
// 操作 2 x : 将一个x从黑板上擦掉，操作时保证至少有一个x在黑板上
// 操作 3   : 打印黑板上任意两数的最小异或值，操作时保证黑板上至少有两个数
// 1 <= q <= 3 * 10^5
// 0 <= x <= 2^30
// 测试链接 : https://www.luogu.com.cn/problem/AT_abc308_g
// 测试链接 : https://atcoder.jp/contests/abc308/tasks/abc308_g

#include <iostream>
#include <cstring>
#include <algorithm>

const int MAXN = 10000001;
const int BIT = 29;
const int INF = 1 << 30;

int fa[MAXN];
int tree[MAXN][2];
int pass[MAXN];
int cnt = 1;

// 整棵树上最小异或值
int mineor[MAXN];
// 整棵树上如果只有一个数x，才有记录，否则记录是0
int only[MAXN];

void init() {
	cnt = 1;
	memset(tree, 0, sizeof(tree));
	memset(pass, 0, sizeof(pass));
	memset(fa, 0, sizeof(fa));
	memset(mineor, 0, sizeof(mineor));
	memset(only, 0, sizeof(only));
}

int change(int x, int changeCnt) {
	int cur = 1;
	pass[cur] += changeCnt;
	for (int b = BIT, path; b >= 0; b--) {
		path = (x >> b) & 1;
		if (tree[cur][path] == 0) {
			tree[cur][path] = ++cnt;
			fa[tree[cur][path]] = cur;
		}
		cur = tree[cur][path];
		pass[cur] += changeCnt;
	}
	return cur;
}

void compute(int x, int changeCnt) {
	int bottom = change(x, changeCnt);
	mineor[bottom] = pass[bottom] >= 2 ? 0 : INF;
	only[bottom] = pass[bottom] == 1 ? x : 0;
	for (int i = fa[bottom], l, r; i > 0; i = fa[i]) {
		l = tree[i][0];
		r = tree[i][1];
		if (pass[i] < 2) {
			mineor[i] = INF;
		} else if (pass[l] == 1 && pass[r] == 1) {
			mineor[i] = only[l] ^ only[r];
		} else if ((pass[l] == 0) ^ (pass[r] == 0)) {
			mineor[i] = pass[l] == 0 ? mineor[r] : mineor[l];
		} else {
			mineor[i] = std::min(mineor[l], mineor[r]);
		}
		if (pass[l] + pass[r] == 1) {
			only[i] = pass[l] == 1 ? only[l] : only[r];
		} else {
			only[i] = 0;
		}
	}
}

#ifndef NO_MAIN
int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	init();
	int q;
	std::cin >> q;
	for (int i = 1; i <= q; i++) {
		int op;
		std::cin >> op;
		if (op == 3) {
			std::cout << mineor[1] << '\n';
		} else {
			int x;
			std::cin >> x;
			if (op == 1) {
				compute(x, 1);
			} else {
				compute(x, -1);
			}
		}
	}
	return 0;
}

#endif
