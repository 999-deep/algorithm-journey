// 雅加达的摩天楼，C++版
// 有n个大楼，编号0~n-1，有m个狗子，编号0~m-1
// 每只狗子有两个参数，idx表示狗子的初始大楼，jump表示狗子的跳跃能力
// 狗子在i位置，可以来到 i - jump 或 i + jump，向左向右自由跳跃，但不能越界
// 0号狗子有消息希望传给1号狗子，所有狗子都可帮忙，返回至少传送几次，无法送达打印-1
// 1 <= n、m <= 30000
// 测试链接 : https://www.luogu.com.cn/problem/P3645
// 测试链接 : https://uoj.ac/problem/111
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：这是原 Java 文件里被注释掉的那段 C++ 放开后整理的版本
// 1）只用 cin / cout，靠 sync_with_stdio(false) 提速
// 2）数组布局、函数名、函数体与 java 版逐行对应，答案口径完全一致

#include <iostream>
#include <deque>
#include <bitset>

struct Node {
	int idx, jump, time;
};

const int MAXN = 30001;

int n, m;

int head[MAXN];

int nxt[MAXN];

int to[MAXN];

int cnt;

std::deque<Node> que;

std::bitset<MAXN> vis[MAXN];

void add(int idx, int jump) {
	nxt[++cnt] = head[idx];
	to[cnt] = jump;
	head[idx] = cnt;
}

void trigger(int idx, int time) {
	for (int e = head[idx], jump; e; e = nxt[e]) {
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

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n >> m;
	int s, sjump, t, tjump;
	std::cin >> s >> sjump >> t >> tjump;
	add(s, sjump);
	add(t, tjump);
	for (int i = 2, idx, jump; i < m; i++) {
		std::cin >> idx >> jump;
		add(idx, jump);
	}
	std::cout << bfs(s, t) << '\n';
	return 0;
}

#endif
