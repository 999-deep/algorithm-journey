// 空间少求众数的次数，java版
// 给定一个长度为n的数组arr，接下来有m条操作，每条操作格式如下
// 操作 l r : 打印arr[l..r]范围上，众数到底出现了几次
// 1 <= 所有数值 <= 5 * 10^5
// 内存空间只有64MB，题目要求强制在线，具体规则可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P5048
// java实现的逻辑一定是正确的，但是内存占用过大，无法通过测试用例
// 因为这道题只考虑C++能通过的空间标准，根本没考虑java的用户
// 想通过用C++实现，本节课Code04_ModeCnt2文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试
//
// C++ 移植说明：
// 1）Java 的 int[MAXN][2] 换成 struct Node{int v, i;}，内存从「5e5 个一维数组」
//    降成「5e5 个 8 字节结构体」，4MB 就够，这是本题能过 64MB 的关键
// 2）Arrays.sort + lambda 换成 std::sort + NodeCmp，比较规则一致（先值后下标）
// 3）不存 freq 前缀和，只存 modeCnt[i][j]，空间 O(bnum^2)，查询时靠下标列表跳

#include <cstdio>
#include <cmath>
#include <algorithm>

struct Node {
	int v, i;
};

bool NodeCmp(const Node &a, const Node &b) {
	if (a.v != b.v) {
		return a.v < b.v;
	}
	return a.i < b.i;
}

const int MAXN = 500001;

const int MAXB = 801;

int n, m;

int arr[MAXN];

int blen, bnum;

int bi[MAXN];

int bl[MAXB];

int br[MAXB];

// (值、下标)，用来收集同一种数的下标列表
Node sortList[MAXN];

// listIdx[i] = j，表示arr[i]这个元素在sortList里的j位置
int listIdx[MAXN];

// modeCnt[i][j]表示从i块到j块中众数的出现次数
int modeCnt[MAXB][MAXB];

// 数字词频统计
int numCnt[MAXN];

void prepare() {
	blen = (int) std::sqrt((double) n);
	bnum = (n + blen - 1) / blen;
	for (int i = 1; i <= n; i++) {
		bi[i] = (i - 1) / blen + 1;
	}
	for (int i = 1; i <= bnum; i++) {
		bl[i] = (i - 1) * blen + 1;
		br[i] = std::min(i * blen, n);
	}
	for (int i = 1; i <= n; i++) {
		sortList[i].v = arr[i];
		sortList[i].i = i;
	}
	std::sort(sortList + 1, sortList + n + 1, NodeCmp);
	for (int i = 1; i <= n; i++) {
		listIdx[sortList[i].i] = i;
	}
	for (int i = 1; i <= bnum; i++) {
		for (int j = i; j <= bnum; j++) {
			int cnt = modeCnt[i][j - 1];
			for (int k = bl[j]; k <= br[j]; k++) {
				cnt = std::max(cnt, ++numCnt[arr[k]]);
			}
			modeCnt[i][j] = cnt;
		}
		for (int j = 1; j <= n; j++) {
			numCnt[j] = 0;
		}
	}
}

int query(int l, int r) {
	int ans = 0;
	if (bi[l] == bi[r]) {
		for (int i = l; i <= r; i++) {
			ans = std::max(ans, ++numCnt[arr[i]]);
		}
		for (int i = l; i <= r; i++) {
			numCnt[arr[i]] = 0;
		}
	} else {
		ans = modeCnt[bi[l] + 1][bi[r] - 1];
		// 左边零散部分：在「同值下标列表」上往后数 ans 步，看还是不是同值且在范围内
		for (int i = l, idx; i <= br[bi[l]]; i++) {
			idx = listIdx[i];
			while (idx + ans <= n && sortList[idx + ans].v == arr[i] && sortList[idx + ans].i <= r) {
				ans++;
			}
		}
		// 右边零散部分：往前数 ans 步
		for (int i = bl[bi[r]], idx; i <= r; i++) {
			idx = listIdx[i];
			while (idx - ans >= 1 && sortList[idx - ans].v == arr[i] && sortList[idx - ans].i >= l) {
				ans++;
			}
		}
	}
	return ans;
}

// 快读，语义和 Java 的 FastReader 一致
struct FastReader {
	static const int BUFSIZE = 1 << 20;

	char buf[BUFSIZE];

	int ptr = 0, len = 0;

	int readByte() {
		if (ptr >= len) {
			len = (int) std::fread(buf, 1, BUFSIZE, stdin);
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

#ifndef NO_MAIN

int main() {
	FastReader in;
	n = in.nextInt();
	m = in.nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = in.nextInt();
	}
	prepare();
	for (int i = 1, l, r, lastAns = 0; i <= m; i++) {
		l = in.nextInt() ^ lastAns;
		r = in.nextInt() ^ lastAns;
		lastAns = query(l, r);
		std::printf("%d\n", lastAns);
	}
	return 0;
}

#endif