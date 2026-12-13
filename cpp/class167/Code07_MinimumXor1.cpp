// 最小异或查询，java版 -> C++17版（一版：手写 FastReader + printf 输出）
// 一共有q条操作，每种操作是如下三种类型中的一种
// 操作 1 x : 黑板上写上一个数字x，同一种数字可以出现多次
// 操作 2 x : 将一个x从黑板上擦掉，操作时保证至少有一个x在黑板上
// 操作 3   : 打印黑板上任意两数的最小异或值，操作时保证黑板上至少有两个数
// 1 <= q <= 3 * 10^5
// 0 <= x <= 2^30
// 测试链接 : https://www.luogu.com.cn/problem/AT_abc308_g
// 测试链接 : https://atcoder.jp/contests/abc308/tasks/abc308_g

#include <cstdio>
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

// 读写工具类
const int BUF_SZ = 1 << 20;

struct FastReader {
	char buf[BUF_SZ];
	int ptr = 0, len = 0;

	int readByte() {
		if (ptr >= len) {
			len = (int) fread(buf, 1, BUF_SZ, stdin);
			ptr = 0;
			if (len <= 0) {
				return -1;
			}
		}
		return buf[ptr++];
	}

	int nextInt() {
		int c;
		do {
			c = readByte();
		} while (c <= ' ' && c != -1);
		bool neg = false;
		if (c == '-') {
			neg = true;
			c = readByte();
		}
		int val = 0;
		while (c > ' ' && c != -1) {
			val = val * 10 + (c - '0');
			c = readByte();
		}
		return neg ? -val : val;
	}
};

FastReader in;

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
	init();
	int q = in.nextInt();
	for (int i = 1; i <= q; i++) {
		int op = in.nextInt();
		if (op == 3) {
			printf("%d\n", mineor[1]);
		} else {
			int x = in.nextInt();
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
