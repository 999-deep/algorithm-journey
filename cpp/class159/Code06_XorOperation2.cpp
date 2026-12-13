// 异或运算，C++版
// 给定一个长度n的数组x，还有一个长度为m的数组y
// 想象一个二维矩阵mat，数组x作为行，数组y作为列，mat[i][j] = x[i] ^ y[j]
// 一共有p条查询，每条查询格式如下
// xl xr yl yr k : 划定mat的范围是，行从xl~xr，列从yl~yr，打印其中第k大的值
// 1 <= n <= 1000
// 1 <= m <= 3 * 10^5
// 1 <= p <= 500
// 0 <= x[i]、y[i] < 2^31
// 测试链接 : https://www.luogu.com.cn/problem/P5795
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// C++ 移植说明：
// 1）原 Java 里这段 C++ 是被注释掉的，这里放开、补上 #include，逻辑一字未改
// 2）ans 用 int 装异或结果（< 2^31），和 java 一致

#include <iostream>

const int MAXN = 300001;
const int MAXT = MAXN * 32;
const int BIT = 30;
int n, m, p;
int x[MAXN];
int root[MAXN];
int tree[MAXT][2];
int pass[MAXT];
int cnt = 0;
int xroad[MAXN][2];

int insert(int num, int i) {
	int rt = ++cnt;
	tree[rt][0] = tree[i][0];
	tree[rt][1] = tree[i][1];
	pass[rt] = pass[i] + 1;
	for (int b = BIT, path = 0, pre = rt, cur = 0; b >= 0; b--, pre = cur) {
		path = (num >> b) & 1;
		i = tree[i][path];
		cur = ++cnt;
		tree[cur][0] = tree[i][0];
		tree[cur][1] = tree[i][1];
		pass[cur] = pass[i] + 1;
		tree[pre][path] = cur;
	}
	return rt;
}

int maxKth(int xl, int xr, int yl, int yr, int k) {
	for (int i = xl; i <= xr; i++) {
		xroad[i][0] = root[yl - 1];
		xroad[i][1] = root[yr];
	}
	int ans = 0;
	for (int b = BIT, path = 0, best = 0, sum = 0; b >= 0; b--) {
		sum = 0;
		for (int i = xl; i <= xr; i++) {
			path = (x[i] >> b) & 1;
			best = path ^ 1;
			sum += pass[tree[xroad[i][1]][best]] - pass[tree[xroad[i][0]][best]];
		}
		for (int i = xl; i <= xr; i++) {
			path = (x[i] >> b) & 1;
			best = path ^ 1;
			if (sum >= k) {
				xroad[i][0] = tree[xroad[i][0]][best];
				xroad[i][1] = tree[xroad[i][1]][best];
			} else {
				xroad[i][0] = tree[xroad[i][0]][path];
				xroad[i][1] = tree[xroad[i][1]][path];
			}
		}
		if (sum >= k) {
			ans += 1 << b;
		} else {
			k -= sum;
		}
	}
	return ans;
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	for (int i = 1; i <= n; i++) {
		std::cin >> x[i];
	}
	for (int i = 1, yi; i <= m; i++) {
		std::cin >> yi;
		root[i] = insert(yi, root[i - 1]);
	}
	std::cin >> p;
	for (int i = 1, xl, xr, yl, yr, k; i <= p; i++) {
		std::cin >> xl >> xr >> yl >> yr >> k;
		std::cout << maxKth(xl, xr, yl, yr, k) << "\n";
	}
	return 0;
}

#endif