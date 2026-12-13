// 第一次出现位置的序列，java版
// 给定一个长度为n的数组arr，下标1~n，一共有m条查询，每条查询格式如下
// l r : arr[l..r]范围上，每个数第一次出现的位置，把这些位置组成一个序列
//       假设该范围有s种不同的数，那么序列长度为s
//       打印该序列第s/2个位置(向上取整)，对应arr的什么位置
// 题目有强制在线的要求，上一次打印的答案为lastAns，初始时lastAns = 0
// 每次给定的l和r，按照如下方式得到真实的l和r，查询完成后更新lastAns
// a = (给定l + lastAns) % n + 1
// b = (给定r + lastAns) % n + 1
// 真实l = min(a, b)
// 真实r = max(a, b)
// 1 <= n、m <= 2 * 10^5    0 <= arr[i] <= 2 * 10^5
// 测试链接 : https://acm.hdu.edu.cn/showproblem.php?pid=5919
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）left / right 与 std::left / std::right 同名，按规范改名为 ls / rs，含义不变
// 2）(修正原版 bug：节点数上限)
//    最坏情况（整个数组只有一种数）除了 i = n，其余每个位置都要做两次 update，
//    一次 update 新建 18~19 个节点，加上 build 的 2n-1 个节点，总节点数接近 8 * 10^6，
//    实测 n = m = 2e5 全相同值要用 7875692 个节点，原来的 MAXN * 37 = 7400074 装不下
//    （Java 版会抛 ArrayIndexOutOfBounds），这里放大到 MAXN * 41
// 3）初始化（cnt、pos）单独放进 init()，main / tests 里显式调用，算法函数里不做 memset

#include <cstdio>
#include <algorithm>

const int MAXN = 200002;

const int MAXT = MAXN * 41;

int cases, n, m;

int arr[MAXN];

// pos[v] : v这个数字上次出现的位置
int pos[MAXN];

// 可持久化线段树需要
int root[MAXN];

int ls[MAXT];

int rs[MAXT];

// 数组范围上只记录每种数第一次出现的位置，这样的位置有多少个
int firstSize[MAXT];

int cnt;

void init() {
	cnt = 0;
	std::fill(pos, pos + MAXN, 0);
}

int build(int l, int r) {
	int rt = ++cnt;
	if (l < r) {
		int mid = (l + r) / 2;
		ls[rt] = build(l, mid);
		rs[rt] = build(mid + 1, r);
	}
	firstSize[rt] = 0;
	return rt;
}

// 数组范围l~r，信息在i号节点
// 如果jobv = -1，意味着jobi位置减少一个计数
// 如果jobv = +1，意味着jobi位置增加一个计数
// 返回新的头节点编号
int update(int jobi, int jobv, int l, int r, int i) {
	int rt = ++cnt;
	ls[rt] = ls[i];
	rs[rt] = rs[i];
	firstSize[rt] = firstSize[i] + jobv;
	if (l == r) {
		return rt;
	}
	int mid = (l + r) / 2;
	if (jobi <= mid) {
		ls[rt] = update(jobi, jobv, l, mid, ls[rt]);
	} else {
		rs[rt] = update(jobi, jobv, mid + 1, r, rs[rt]);
	}
	return rt;
}

// 数组范围l~r，信息在i号节点
// jobl ~ jobr范围上，一共有几种不同的数字，也就是这个范围上，有多少个位置有1
int querySize(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		return firstSize[i];
	}
	int mid = (l + r) / 2;
	int ans = 0;
	if (jobl <= mid) {
		ans += querySize(jobl, jobr, l, mid, ls[i]);
	}
	if (jobr > mid) {
		ans += querySize(jobl, jobr, mid + 1, r, rs[i]);
	}
	return ans;
}

// 数组范围l~r，信息在i号节点
// 查询这个范围上，第jobk个1在哪
int queryKth(int jobk, int l, int r, int i) {
	if (l == r) {
		return l;
	}
	int mid = (l + r) / 2;
	int lsize = firstSize[ls[i]];
	if (lsize >= jobk) {
		return queryKth(jobk, l, mid, ls[i]);
	} else {
		return queryKth(jobk - lsize, mid + 1, r, rs[i]);
	}
}

// 从右往左建立各个版本的线段树
void prepare() {
	root[n + 1] = build(1, n);
	for (int i = n; i >= 1; i--) {
		if (pos[arr[i]] == 0) {
			root[i] = update(i, 1, 1, n, root[i + 1]);
		} else {
			root[i] = update(pos[arr[i]], -1, 1, n, root[i + 1]);
			root[i] = update(i, 1, 1, n, root[i]);
		}
		pos[arr[i]] = i;
	}
}

// 读写工具类
struct ReaderWriter {
	static const int BUFFER_SIZE = 1 << 9;

	char inBuf[BUFFER_SIZE];
	int bId, bSize;

	char outBuf[BUFFER_SIZE];
	int oId;

	ReaderWriter() : bId(0), bSize(0), oId(0) {
	}

	int read() {
		if (bId == bSize) {
			bSize = (int) std::fread(inBuf, 1, BUFFER_SIZE, stdin);
			bId = 0;
			if (bSize <= 0) {
				return -1;
			}
		}
		return (unsigned char) inBuf[bId++];
	}

	int nextInt() {
		int s = 0;
		int c = read();
		while (c <= ' ') {
			if (c == -1) {
				return -1;
			}
			c = read();
		}
		bool neg = (c == '-');
		if (neg) {
			c = read();
		}
		while (c >= '0' && c <= '9') {
			s = s * 10 + (c - '0');
			c = read();
		}
		return neg ? -s : s;
	}

	void write(const char* s) {
		for (int i = 0; s[i] != '\0'; i++) {
			writeByte(s[i]);
		}
	}

	void writeInt(int x) {
		if (x == 0) {
			writeByte('0');
			return;
		}
		if (x < 0) {
			writeByte('-');
			x = -x;
		}
		int len = 0;
		char tmp[12];
		while (x > 0) {
			tmp[len++] = (char) ((x % 10) + '0');
			x /= 10;
		}
		while (len-- > 0) {
			writeByte(tmp[len]);
		}
	}

	void writeByte(char b) {
		if (oId == BUFFER_SIZE) {
			flush();
		}
		outBuf[oId++] = b;
	}

	void flush() {
		if (oId > 0) {
			std::fwrite(outBuf, 1, oId, stdout);
			oId = 0;
		}
	}
};

#ifndef NO_MAIN

int main() {
	ReaderWriter io;
	cases = io.nextInt();
	for (int t = 1; t <= cases; t++) {
		n = io.nextInt();
		m = io.nextInt();
		for (int i = 1; i <= n; i++) {
			arr[i] = io.nextInt();
		}
		init();
		prepare();
		io.write("Case #");
		io.writeInt(t);
		io.write(":");
		for (int i = 1, a, b, l, r, k, lastAns = 0; i <= m; i++) {
			a = (io.nextInt() + lastAns) % n + 1;
			b = (io.nextInt() + lastAns) % n + 1;
			l = std::min(a, b);
			r = std::max(a, b);
			k = (querySize(l, r, 1, n, root[l]) + 1) / 2;
			lastAns = queryKth(k, 1, n, root[l]);
			io.write(" ");
			io.writeInt(lastAns);
		}
		io.write("\n");
	}
	io.flush();
	return 0;
}

#endif