// 前m大两两异或值的和，java版
// 本题只用到了经典前缀树，没有用到可持久化前缀树
// 给定一个长度为n的数组arr，下标1~n
// 你可以随意选两个不同位置的数字进行异或，得到两两异或值，顺序不同的话，算做一个两两异或值
// 那么，两两异或值，就有第1大、第2大...
// 返回前k大两两异或值的累加和，答案对1000000007取模
// 1 <= n <= 5 * 10^4
// 0 <= k <= n * (n-1) / 2
// 0 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/CF241B
// 测试链接 : https://codeforces.com/problemset/problem/241/B
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）Java 的 long 一律 long long（moreEqual 的计数会到 n * n = 2.5e9，int 装不下）
// 2）Java 的 StreamTokenizer 换成 fread 手写的 FastReader
// 3）tree 的下标从 1 开始（1 号节点是根），cnt 也从 1 开始，cnt = 0 是空指针，语义同 java
// 4）sum 是「每个节点下面所有数字，在第 j 位上为 1 的个数」，MAXT * 31 个 int（本文件里约 124MB
//    静态空间，和 java 的 int[MAXT][31] 一样大）

#include <cstdio>

const int MAXN = 50001;

const int MAXT = MAXN * 20;

const int BIT = 30;

const int MOD = 1000000007;

const int INV2 = 500000004;

int n, k;

int arr[MAXN];

int tree[MAXT][2];

int pass[MAXT];

int cnt = 1;

int sum[MAXT][BIT + 1];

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

void insert(int num) {
	int cur = 1;
	pass[1]++;
	for (int b = BIT, path = 0; b >= 0; b--) {
		path = (num >> b) & 1;
		if (tree[cur][path] == 0) {
			tree[cur][path] = ++cnt;
		}
		cur = tree[cur][path];
		pass[cur]++;
	}
}

void dfs(int i, int h, int s) {
	if (i == 0) {
		return;
	}
	if (h == 0) {
		for (int j = 0; j <= BIT; j++) {
			if (((s >> j) & 1) == 1) {
				sum[i][j] = pass[i];
			}
		}
	} else {
		dfs(tree[i][0], h - 1, s);
		dfs(tree[i][1], h - 1, s | (1 << (h - 1)));
		for (int j = 0; j <= BIT; j++) {
			sum[i][j] = sum[tree[i][0]][j] + sum[tree[i][1]][j];
		}
	}
}

// 统计「异或值 >= x」的无序对有几对
long long moreEqual(int x) {
	long long ans = 0;
	for (int i = 1, num, cur; i <= n; i++) {
		num = arr[i];
		cur = 1;
		for (int b = BIT, path = 0, best = 0, xpath = 0; b >= 0; b--) {
			path = (num >> b) & 1;
			best = path ^ 1;
			xpath = (x >> b) & 1;
			if (xpath == 0) {
				ans += pass[tree[cur][best]];
				cur = tree[cur][path];
			} else {
				cur = tree[cur][best];
			}
			if (cur == 0) {
				break;
			}
		}
		ans += pass[cur];
	}
	if (x == 0) {
		ans -= n;
	}
	return ans / 2;
}

// 二分出第 k 大的异或值是多少
int maxKth() {
	int l = 0, r = 1 << BIT, m;
	int ans = 0;
	while (l <= r) {
		m = (l + r) / 2;
		if (moreEqual(m) >= k) {
			ans = m;
			l = m + 1;
		} else {
			r = m - 1;
		}
	}
	return ans;
}

long long compute() {
	int kth = maxKth();
	long long ans = 0;
	for (int i = 1, cur; i <= n; i++) {
		cur = 1;
		for (int b = BIT, path = 0, best = 0, kpath = 0; b >= 0; b--) {
			path = (arr[i] >> b) & 1;
			best = path ^ 1;
			kpath = (kth >> b) & 1;
			if (kpath == 0) {
				// 异或值比 kth 大的那些数，这一位都记成相反位，直接按位统计和
				for (int j = 0; j <= BIT; j++) {
					if (((arr[i] >> j) & 1) == 1) {
						ans = (ans + ((long long) pass[tree[cur][best]] - sum[tree[cur][best]][j]) * (1LL << j)) % MOD;
					} else {
						ans = (ans + (long long) sum[tree[cur][best]][j] * (1LL << j)) % MOD;
					}
				}
				cur = tree[cur][path];
			} else {
				cur = tree[cur][best];
			}
			if (cur == 0) {
				break;
			}
		}
		// 异或值等于 kth 的那些数
		ans = (ans + (long long) pass[cur] * kth) % MOD;
	}
	// 上面每个无序对都算了两遍
	ans = ans * INV2 % MOD;
	// moreEqual(kth) 把「等于 kth」的对也数进去了，多出来的要减掉
	ans = ((ans - (moreEqual(kth) - k) * kth % MOD) % MOD + MOD) % MOD;
	return ans;
}

void prepare() {
	for (int i = 1; i <= n; i++) {
		insert(arr[i]);
	}
	dfs(tree[1][0], BIT, 0);
	dfs(tree[1][1], BIT, 1 << BIT);
}

#ifndef NO_MAIN

int main() {
	FastReader in;
	n = in.nextInt();
	k = in.nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = in.nextInt();
	}
	if (k == 0) {
		printf("0\n");
	} else {
		prepare();
		printf("%lld\n", compute());
	}
	return 0;
}

#endif