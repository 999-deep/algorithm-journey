// 最大异或和，java版
// 非负序列arr的初始长度为n，一共有m条操作，每条操作是如下两种类型中的一种
// A x     : arr的末尾增加数字x，arr的长度n也增加1
// Q l r x : l~r这些位置中，选一个位置p，现在希望
//           arr[p] ^ arr[p+1] ^ .. ^ arr[n] ^ x 这个值最大
//           打印这个最大值
// 1 <= n、m <= 3 * 10^5
// 0 <= arr[i]、x <= 10^7
// 因为练的就是可持久化前缀树，所以就用在线算法，不要使用离线算法
// 测试链接 : https://www.luogu.com.cn/problem/P4735
// 提交以下的code，提交时请把类名改成"Main"
// java实现的逻辑一定是正确的，但是有一些测试用例通过不了
// 因为这道题根据C++的运行时间，制定通过标准，根本没考虑java的用户
// 想通过用C++实现，本节课Code01_MaxXor2文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试
//
// C++ 移植说明：
// 1）MAXT 从 MAXN * 22 放大到 MAXN * 28。这是原版的一处真 bug：
//    insert 每次实际新建 1 + (BIT + 1) = 27 个节点，而 insert 的次数最多是
//    1（空版本）+ n + m = 600001 次，共需 16200027 个节点，
//    原版的 22 倍只有 13200022 个，压满数据的用例会越界。Java 版同样会抛数组越界。
// 2）Java 的 FastReader（fread 手写读入）照原样保留，输出换成 printf。

#include <cstdio>

const int MAXN = 600001;

const int MAXT = MAXN * 28;

const int BIT = 25;

int n, m, eor;

int root[MAXN];

int tree[MAXT][2];

// 每个节点被多少个数字经过
int pass[MAXT];

int cnt = 0;

// 读写工具类，对应 java 的 FastReader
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

	// 读一个单词（操作类型 A / Q）
	void nextToken(char *s) {
		int b = readByte();
		while (isWhitespace(b)) {
			b = readByte();
		}
		int k = 0;
		while (b > ' ') {
			s[k++] = (char) b;
			b = readByte();
		}
		s[k] = 0;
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

// 在i号版本的基础上插入数字num，返回新版本的头节点编号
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

// u是旧版本的头，v是新版本的头，两个版本之间查num的最大异或结果
int query(int num, int u, int v) {
	int ans = 0;
	for (int b = BIT, path = 0, best = 0; b >= 0; b--) {
		path = (num >> b) & 1;
		best = path ^ 1;
		if (pass[tree[v][best]] > pass[tree[u][best]]) {
			ans += 1 << b;
			u = tree[u][best];
			v = tree[v][best];
		} else {
			u = tree[u][path];
			v = tree[v][path];
		}
	}
	return ans;
}

#ifndef NO_MAIN

int main() {
	FastReader in;
	n = in.nextInt();
	m = in.nextInt();
	eor = 0;
	// 其实有空版本，空版本的头节点编号是0
	root[0] = insert(eor, 0);
	for (int i = 1, num; i <= n; i++) {
		num = in.nextInt();
		eor ^= num;
		root[i] = insert(eor, root[i - 1]);
	}
	char op[8];
	int x, y, z;
	for (int i = 1; i <= m; i++) {
		in.nextToken(op);
		if (op[0] == 'A') {
			x = in.nextInt();
			eor ^= x;
			n++;
			root[n] = insert(eor, root[n - 1]);
		} else {
			x = in.nextInt(); // l
			y = in.nextInt(); // r
			z = in.nextInt(); // x
			if (x == 1) {
				printf("%d\n", query(eor ^ z, 0, root[y - 1]));
			} else {
				printf("%d\n", query(eor ^ z, root[x - 2], root[y - 1]));
			}
		}
	}
	return 0;
}

#endif
