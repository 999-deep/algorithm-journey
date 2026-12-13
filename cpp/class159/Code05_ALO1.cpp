// 生成能量密度最大的宝石，java版
// 给定一个长度为n的数组arr，数组中没有重复数字
// 你可以随意选择一个子数组，长度要求大于等于2，因为这样一来，子数组必存在次大值
// 子数组的次大值 ^ 子数组中除了次大值之外随意选一个数字
// 所能得到的最大结果，叫做子数组的能量密度
// 那么必有某个子数组，拥有最大的能量密度，打印这个最大的能量密度
// 2 <= n <= 5 * 10^4
// 0 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P4098
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt，含义不变（双向链表的右侧指针）
// 2）Java 的 Arrays.sort(arr, 1, n + 1, cmp) 排 int[n][2] 的切片，C++ 的 std::sort
//    不能排 int[2]（数组类型不可整体赋值），所以本文件照 class158 的做法改用
//    std::qsort + 比较器，排的是 arr[1..n] 这段连续的「两int一组」内存，语义一模一样
// 3）本文件保留 Java 的 int arr[n][2] 二维结构；...2.cpp 用 vector<pair<int,int>>

#include <cstdio>
#include <cstdlib>

const int MAXN = 50002;

const int MAXT = MAXN * 32;

const int BIT = 30;

int n;

int arr[MAXN][2];

int root[MAXN];

int tree[MAXT][2];

int pass[MAXT];

int cnt;

int last[MAXN];

int nxt[MAXN];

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

// 对应 Java 的 (a, b) -> a[1] - b[1]
int cmpValue(const void *a, const void *b) {
	const int *x = (const int *) a;
	const int *y = (const int *) b;
	if (x[1] < y[1]) {
		return -1;
	}
	if (x[1] > y[1]) {
		return 1;
	}
	return 0;
}

void prepare() {
	last[0] = 0;
	nxt[0] = 1;
	last[n + 1] = n;
	nxt[n + 1] = n + 1;
	for (int i = 1; i <= n; i++) {
		root[i] = insert(arr[i][1], root[i - 1]);
		last[i] = i - 1;
		nxt[i] = i + 1;
	}
	qsort(&arr[1], n, sizeof(arr[0]), cmpValue);
}

int compute() {
	int ans = 0;
	for (int i = 1, index, value, l1, l2, r1, r2; i <= n; i++) {
		index = arr[i][0];
		value = arr[i][1];
		l1 = last[index];
		l2 = last[l1];
		r1 = nxt[index];
		r2 = nxt[r1];
		if (l1 != 0) {
			int t = query(value, root[l2], root[r1 - 1]);
			ans = t > ans ? t : ans;
		}
		if (r1 != n + 1) {
			int t = query(value, root[l1], root[r2 - 1]);
			ans = t > ans ? t : ans;
		}
		nxt[l1] = r1;
		last[r1] = l1;
	}
	return ans;
}

#ifndef NO_MAIN

int main() {
	FastReader in;
	n = in.nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i][0] = i;
		arr[i][1] = in.nextInt();
	}
	prepare();
	printf("%d\n", compute());
	return 0;
}

#endif