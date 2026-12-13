// 异或运算，java版
// 给定一个长度n的数组x，还有一个长度为m的数组y
// 想象一个二维矩阵mat，数组x作为行，数组y作为列，mat[i][j] = x[i] ^ y[j]
// 一共有p条查询，每条查询格式如下
// xl xr yl yr k : 划定mat的范围是，行从xl~xr，列从yl~yr，打印其中第k大的值
// 1 <= n <= 1000
// 1 <= m <= 3 * 10^5
// 1 <= p <= 500
// 0 <= x[i]、y[i] < 2^31
// 测试链接 : https://www.luogu.com.cn/problem/P5795
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）Java 的 StreamTokenizer 换成 fread 手写的 FastReader
// 2）MAXT = MAXN * 32 刚好压满：每次 insert 建 1 + (BIT + 1) = 32 个节点，
//    insert 次数是 m <= 3 * 10^5
// 3）x[i]、y[i] 可以到 2^31 - 1，异或结果也 < 2^31，用 int 装得下（和 java 一致）

#include <cstdio>

const int MAXN = 300001;

const int MAXT = MAXN * 32;

const int BIT = 30;

int n, m, p;

int x[MAXN];

int root[MAXN];

int tree[MAXT][2];

int pass[MAXT];

int cnt = 0;

// x[xl...xr] 每个数字，在可持久化前缀树上对应的两个节点编号
int xroad[MAXN][2];

// 读写工具类，对应 java 的 StreamTokenizer
struct FastReader {
	static const int BUFFER_SIZE = 1 << 16;
	unsigned char buffer[BUFFER_SIZE];
	int ptr = 0, len = 0;

	int readByte() {
		if (ptr >= len) {
			ptr = 0;
			len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
			if (len <= 0) {
				return -1;
			}
		}
		return buffer[ptr++];
	}

	static bool isWhitespace(int b) {
		return b == ' ' || b == '\n' || b == '\r' || b == '\t';
	}

	int nextInt() {
		int b = readByte();
		while (isWhitespace(b)) {
			b = readByte();
		}
		bool minus = false;
		if (b == '-') {
			minus = true;
			b = readByte();
		}
		int num = 0;
		while (!isWhitespace(b) && b != -1) {
			num = num * 10 + (b - '0');
			b = readByte();
		}
		return minus ? -num : num;
	}
};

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
	// 基于哪两个节点的pass值查询，一开始x[xl...xr]每个数字，都是一样的
	for (int i = xl; i <= xr; i++) {
		xroad[i][0] = root[yl - 1];
		xroad[i][1] = root[yr];
	}
	int ans = 0;
	for (int b = BIT, path = 0, best = 0, sum = 0; b >= 0; b--) {
		sum = 0;
		// 统计x[xl...xr]范围上
		// 每个数字 ^ y[yl...yr]任意一个数字，在第b位上能取得1的结果，有多少个
		// 结果数量累加起来
		for (int i = xl; i <= xr; i++) {
			path = (x[i] >> b) & 1;
			best = path ^ 1;
			sum += pass[tree[xroad[i][1]][best]] - pass[tree[xroad[i][0]][best]];
		}
		// 如果sum >= k
		// 说明x[xl...xr]对应y[yl...yr]，第k大的异或结果，在第b位上能是1
		// 如果sum < k
		// 说明x[xl...xr]对应y[yl...yr]，第k大的异或结果，在第b位上只能是0
		// x[xl...xr]每个数字，都有自己专属的跳转，要记录好！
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
	FastReader in;
	n = in.nextInt();
	m = in.nextInt();
	for (int i = 1; i <= n; i++) {
		x[i] = in.nextInt();
	}
	for (int i = 1, yi; i <= m; i++) {
		yi = in.nextInt();
		root[i] = insert(yi, root[i - 1]);
	}
	p = in.nextInt();
	for (int i = 1, xl, xr, yl, yr, k; i <= p; i++) {
		xl = in.nextInt();
		xr = in.nextInt();
		yl = in.nextInt();
		yr = in.nextInt();
		k = in.nextInt();
		printf("%d\n", maxKth(xl, xr, yl, yr, k));
	}
	return 0;
}

#endif