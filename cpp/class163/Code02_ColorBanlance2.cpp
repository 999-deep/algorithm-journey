// 颜色平衡的子树，java实现迭代版
// 不会改迭代版，去看讲解118，详解了dfs从递归版改迭代版
// 测试链接 : https://www.luogu.com.cn/problem/P9233
//
// C++ 移植说明：
// 1）next 与 std::next 同名，改名为 nxt
// 2）Java 的 StreamTokenizer 换成 cin（关同步）
// 3）清空动作集中到 init()，main 和 tests.cpp 显式调用
//    （注意：size1 / size2 是函数内部自己重置的，init() 只清数组和 cnt / ans）
// 4）全部手写栈，不递归，n = 2e5 的深链也不会栈溢出

#include <iostream>
#include <cstring>

const int MAXN = 200001;

int n;
int color[MAXN];
int head[MAXN];
int nxt[MAXN];
int to[MAXN];
int cnt = 0;
int siz[MAXN];
int son[MAXN];
int colorCnt[MAXN];
int colorNum[MAXN];
int ans = 0;

void addEdge(int u, int v) {
	nxt[++cnt] = head[u];
	to[cnt] = v;
	head[u] = cnt;
}

// stack1、size1、cur1、edge1
// 用于把effect、cancel、dfs1改成迭代版
int stack1[MAXN][2];
int size1, cur1, edge1;

// stack2、size2、cur2、keep2、edge2
// 用于把dfs2改成迭代版
int stack2[MAXN][3];
int size2, cur2, keep2, edge2;

void push1(int u, int e) {
	stack1[size1][0] = u;
	stack1[size1][1] = e;
	size1++;
}

void pop1() {
	--size1;
	cur1 = stack1[size1][0];
	edge1 = stack1[size1][1];
}

void push2(int u, int k, int e) {
	stack2[size2][0] = u;
	stack2[size2][1] = k;
	stack2[size2][2] = e;
	size2++;
}

void pop2() {
	--size2;
	cur2 = stack2[size2][0];
	keep2 = stack2[size2][1];
	edge2 = stack2[size2][2];
}

void dfs1(int u) {
	size1 = 0;
	push1(u, -1);
	while (size1 > 0) {
		pop1();
		if (edge1 == -1) {
			siz[cur1] = 1;
			edge1 = head[cur1];
		} else {
			edge1 = nxt[edge1];
		}
		if (edge1 != 0) {
			push1(cur1, edge1);
			push1(to[edge1], -1);
		} else {
			for (int e = head[cur1], v; e > 0; e = nxt[e]) {
				v = to[e];
				siz[cur1] += siz[v];
				if (son[cur1] == 0 || siz[son[cur1]] < siz[v]) {
					son[cur1] = v;
				}
			}
		}
	}
}

void effect(int root) {
	size1 = 0;
	push1(root, -1);
	while (size1 > 0) {
		pop1();
		if (edge1 == -1) {
			colorCnt[color[cur1]]++;
			colorNum[colorCnt[color[cur1]] - 1]--;
			colorNum[colorCnt[color[cur1]]]++;
			edge1 = head[cur1];
		} else {
			edge1 = nxt[edge1];
		}
		if (edge1 != 0) {
			push1(cur1, edge1);
			push1(to[edge1], -1);
		}
	}
}

void cancel(int root) {
	size1 = 0;
	push1(root, -1);
	while (size1 > 0) {
		pop1();
		if (edge1 == -1) {
			colorCnt[color[cur1]]--;
			colorNum[colorCnt[color[cur1]] + 1]--;
			colorNum[colorCnt[color[cur1]]]++;
			edge1 = head[cur1];
		} else {
			edge1 = nxt[edge1];
		}
		if (edge1 != 0) {
			push1(cur1, edge1);
			push1(to[edge1], -1);
		}
	}
}

// 迭代版的dfs2，用edge2变量标记一个节点的不同阶段
// edge2 == -1，表示第一次来到当前节点，接下来依次处理轻儿子的子树
// edge2 > 0，表示正在依次处理轻儿子的子树
// edge2 == 0，表示处理完了所有轻儿子的子树，接下来处理重儿子的子树
// edge2 == -2，表示处理完了重儿子的子树，轮到启发式合并了
void dfs2(int u, int keep) {
	size2 = 0;
	push2(u, keep, -1);
	while (size2 > 0) {
		pop2();
		if (edge2 != -2) {
			if (edge2 == -1) {
				edge2 = head[cur2];
			} else {
				edge2 = nxt[edge2];
			}
			if (edge2 > 0) {
				push2(cur2, keep2, edge2);
				if (to[edge2] != son[cur2]) {
					push2(to[edge2], 0, -1);
				}
			} else {
				push2(cur2, keep2, -2);
				if (son[cur2] != 0) {
					push2(son[cur2], 1, -1);
				}
			}
		} else {
			colorCnt[color[cur2]]++;
			colorNum[colorCnt[color[cur2]] - 1]--;
			colorNum[colorCnt[color[cur2]]]++;
			for (int e = head[cur2], v; e > 0; e = nxt[e]) {
				v = to[e];
				if (v != son[cur2]) {
					effect(v);
				}
			}
			if (colorCnt[color[cur2]] * colorNum[colorCnt[color[cur2]]] == siz[cur2]) {
				ans++;
			}
			if (keep2 == 0) {
				cancel(cur2);
			}
		}
	}
}

// 多组复用：把上一组留下的状态清干净
void init() {
	cnt = 0;
	ans = 0;
	std::memset(color, 0, sizeof(color));
	std::memset(head, 0, sizeof(head));
	std::memset(nxt, 0, sizeof(nxt));
	std::memset(to, 0, sizeof(to));
	std::memset(siz, 0, sizeof(siz));
	std::memset(son, 0, sizeof(son));
	std::memset(colorCnt, 0, sizeof(colorCnt));
	std::memset(colorNum, 0, sizeof(colorNum));
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	init();
	for (int i = 1, father; i <= n; i++) {
		std::cin >> color[i] >> father;
		if (i != 1) {
			addEdge(father, i);
		}
	}
	dfs1(1);
	dfs2(1, 0);
	std::cout << ans << "\n";
	return 0;
}

#endif