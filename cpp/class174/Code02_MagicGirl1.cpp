// 魔法少女网站，java版
// 给定一个长度为n的数组arr，一共有m条操作，每条操作类型如下
// 操作 1 x v   : arr[x]的值变成v
// 操作 2 x y v : arr[x..y]范围上，查询有多少连续子数组的最大值 <= v
// 1 <= n、m <= 3 * 10^5
// 1 <= arr[i] <= n
// 测试链接 : https://www.luogu.com.cn/problem/P6578
//
// C++ 移植说明：
// 1）原 Java 的 FastReader 换成等价的 fread ReaderWriter，接口 nextInt() 不变
// 2）Java 的 last / next 改名为 lst / nxt，避免和 std::next 之类撞名，含义不变
// 3）原稿的 1L 改写成 1LL：Windows 的 MinGW 上 long 是 32 位，1L * a * b 会溢出；
//    Java 的 1L 是 64 位，这里必须对齐成 long long
// 4）ans、pre、suf、len 是跨块累加的量，重复跑要用 init() 复位

#include <cstdio>
#include <algorithm>
#include <cstring>

const int MAXN = 300002;
const int MAXB = 601;
const int POW = 9;
const int OFFSET = (1 << POW) - 1;

int n, m;

int arr[MAXN];
int op[MAXN];
int x[MAXN];
int y[MAXN];
int v[MAXN];

// pos[1..cntp]是当前序列块的下标
// qid[1..cntq]是整包结算的查询编号
int pos[MAXN];
int qid[MAXN];
int cntp;
int cntq;

// 基数排序
int cntv[MAXB];
int help[MAXN];

// 双链表
int lst[MAXN];
int nxt[MAXN];

// 每条查询的答案信息
int pre[MAXN];
int suf[MAXN];
int len[MAXN];
long long ans[MAXN];

// 讲解028 - 基数排序，不会的话去看课
// idx[1..siz]都是编号，编号根据val[编号]的值排序
// val[编号]的高位 = val[编号] >> POW
// val[编号]的低位 = val[编号] & OFFSET
void radix(int* idx, int* val, int siz) {
	std::fill(cntv, cntv + MAXB, 0);
	for (int i = 1; i <= siz; i++) {
		cntv[val[idx[i]] & OFFSET]++;
	}
	for (int i = 1; i < MAXB; i++) {
		cntv[i] += cntv[i - 1];
	}
	for (int i = siz; i >= 1; i--) {
		help[cntv[val[idx[i]] & OFFSET]--] = idx[i];
	}
	for (int i = 1; i <= siz; i++) {
		idx[i] = help[i];
	}
	std::fill(cntv, cntv + MAXB, 0);
	for (int i = 1; i <= siz; i++) {
		cntv[val[idx[i]] >> POW]++;
	}
	for (int i = 1; i < MAXB; i++) {
		cntv[i] += cntv[i - 1];
	}
	for (int i = siz; i >= 1; i--) {
		help[cntv[val[idx[i]] >> POW]--] = idx[i];
	}
	for (int i = 1; i <= siz; i++) {
		idx[i] = help[i];
	}
}

// 查询的答案信息 pre[i]、suf[i]、len[i]、ans[i]
// 当前块答案信息 curPre、curSuf、curLen、curAns
// 查询的答案信息 合并 当前块答案信息
void merge(int i, int curPre, int curSuf, int curLen, int curAns) {
	ans[i] += 1LL * suf[i] * curPre + curAns;
	pre[i] = pre[i] + (pre[i] == len[i] ? curPre : 0);
	suf[i] = curSuf + (curSuf == curLen ? suf[i] : 0);
	len[i] += curLen;
}

// 整包结算
// qid[1..cntq]是查询编号，每条查询整包[l..r]
// 根据序列块的数字状况，更新每个查询的答案信息
void calc(int l, int r) {
	for (int i = l; i <= r; i++) {
		pos[++cntp] = i;
		lst[i] = i - 1;
		nxt[i] = i + 1;
	}
	radix(pos, arr, cntp);
	radix(qid, v, cntq);
	int curPre = 0, curSuf = 0, curLen = r - l + 1, curAns = 0;
	for (int i = 1, j = 1, idx; i <= cntq; i++) {
		while (j <= cntp && arr[pos[j]] <= v[qid[i]]) {
			idx = pos[j];
			if (lst[idx] == l - 1) {
				curPre += nxt[idx] - idx;
			}
			if (nxt[idx] == r + 1) {
				curSuf += idx - lst[idx];
			}
			curAns += (idx - lst[idx]) * (nxt[idx] - idx);
			lst[nxt[idx]] = lst[idx];
			nxt[lst[idx]] = nxt[idx];
			j++;
		}
		merge(qid[i], curPre, curSuf, curLen, curAns);
	}
	cntp = cntq = 0;
}

// 序列块[l..r]，处理一遍所有的操作(单改 + 查询)
void compute(int l, int r) {
	for (int qi = 1; qi <= m; qi++) {
		if (op[qi] == 1) {
			if (l <= x[qi] && x[qi] <= r) {
				calc(l, r);
				arr[x[qi]] = v[qi];
			}
		} else {
			if (x[qi] <= l && r <= y[qi]) {
				qid[++cntq] = qi;
			} else {
				for (int i = std::max(x[qi], l); i <= std::min(y[qi], r); i++) {
					if (arr[i] <= v[qi]) {
						merge(qi, 1, 1, 1, 1);
					} else {
						merge(qi, 0, 0, 1, 0);
					}
				}
			}
		}
	}
	calc(l, r);
}

// 复位跨块累加的信息，n、m 与 arr/op 用完到先读入
void init() {
	cntp = 0;
	cntq = 0;
	std::fill(ans, ans + m + 1, 0LL);
	std::fill(pre, pre + m + 1, 0);
	std::fill(suf, suf + m + 1, 0);
	std::fill(len, len + m + 1, 0);
}

// 读写工具类
struct ReaderWriter {

	static const int BUFFER_SIZE = 1 << 16;

	char inBuf[BUFFER_SIZE];
	int bId, bSize;

	ReaderWriter() : bId(0), bSize(0) {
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
};

#ifndef NO_MAIN

int main() {
	ReaderWriter io;
	n = io.nextInt();
	m = io.nextInt();
	for (int i = 1; i <= n; i++) {
		arr[i] = io.nextInt();
	}
	for (int i = 1; i <= m; i++) {
		op[i] = io.nextInt();
		x[i] = io.nextInt();
		if (op[i] == 1) {
			v[i] = io.nextInt();
		} else {
			y[i] = io.nextInt();
			v[i] = io.nextInt();
		}
	}
	init();
	int blen = 1 << POW;
	int bnum = (n + blen - 1) / blen;
	for (int i = 1, l, r; i <= bnum; i++) {
		l = (i - 1) * blen + 1;
		r = n < i * blen ? n : i * blen;
		compute(l, r);
	}
	for (int i = 1; i <= m; i++) {
		if (op[i] == 2) {
			printf("%lld\n", ans[i]);
		}
	}
	return 0;
}

#endif
