// 雅加达的摩天楼，java版
// 有n个大楼，编号0~n-1，有m个狗子，编号0~m-1
// 每只狗子有两个参数，idx表示狗子的初始大楼，jump表示狗子的跳跃能力
// 狗子在i位置，可以来到 i - jump 或 i + jump，向左向右自由跳跃，但不能越界
// 0号狗子有消息希望传给1号狗子，所有狗子都可帮忙，返回至少传送几次，无法送达打印-1
// 1 <= n、m <= 30000
// 测试链接 : https://www.luogu.com.cn/problem/P3645
// 测试链接 : https://uoj.ac/problem/111
//
// C++ 移植说明：
// 1）Java 的 FastReader 换成同语义的 fread 快读：逐字节读、跳过空白、支持负号
// 2）Java 的 BitSet[] 换成 C++ 的 bitset<MAXN> vis[MAXN]，一共约 112MB，放 BSS
// 3）Java 每次 bfs 都 new 一遍 BitSet，C++ 改成只 reset 0..n-1，这些才是会用到的大楼
// 4）ArrayDeque 换成 std::deque，addLast/pollFirst 对应 push_back/pop_front

#include <cstdio>
#include <cmath>
#include <deque>
#include <bitset>

const int MAXN = 30001;

struct Node {
	int idx, jump, time;
};

int n, m;

// 每个大楼拥有的狗子列表
int head[MAXN];

int nxt[MAXN];

int to[MAXN];

int cnt;

// bfs 过程
std::deque<Node> que;

// vis[idx] 是个位图，表示 vis[idx][jump] 是否出现过
std::bitset<MAXN> vis[MAXN];

void add(int idx, int jump) {
	nxt[++cnt] = head[idx];
	to[cnt] = jump;
	head[idx] = cnt;
}

void trigger(int idx, int time) {
	for (int e = head[idx], jump; e > 0; e = nxt[e]) {
		jump = to[e];
		if (!vis[idx].test(jump)) {
			vis[idx].set(jump);
			que.push_back({idx, jump, time});
		}
	}
	head[idx] = 0;
}

void extend(int idx, int jump, int time) {
	trigger(idx, time);
	if (!vis[idx].test(jump)) {
		vis[idx].set(jump);
		que.push_back({idx, jump, time});
	}
}

int bfs(int s, int t) {
	if (s == t) {
		return 0;
	}
	for (int i = 0; i < n; i++) {
		vis[i].reset();
	}
	que.clear();
	trigger(s, 0);
	while (!que.empty()) {
		Node cur = que.front();
		que.pop_front();
		int idx = cur.idx;
		int jump = cur.jump;
		int time = cur.time;
		if (idx - jump == t || idx + jump == t) {
			return time + 1;
		}
		if (idx - jump >= 0) {
			extend(idx - jump, jump, time + 1);
		}
		if (idx + jump < n) {
			extend(idx + jump, jump, time + 1);
		}
	}
	return -1;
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
	int s = in.nextInt();
	int sjump = in.nextInt();
	int t = in.nextInt();
	int tjump = in.nextInt();
	add(s, sjump);
	add(t, tjump);
	for (int i = 2, idx, jump; i < m; i++) {
		idx = in.nextInt();
		jump = in.nextInt();
		add(idx, jump);
	}
	std::printf("%d\n", bfs(s, t));
	return 0;
}

#endif
