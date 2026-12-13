// ============================================================
// 第 058 集【必备】洪水填充  ·  Code02_SurroundedRegions
// 题目：被围绕的区域（LeetCode 130）
//   把被 'X' 完全包围的 'O' 全部改成 'X'，贴边的 'O' 及其连通块保持不变。
// 题目链接：https://leetcode.cn/problems/surrounded-regions/
// 原文件  ：src/class058/Code02_SurroundedRegions.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SurroundedRegions.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           思路是「正难则反」：先从未被包围的那一圈（四个边）泛洪，
//           把连到边界的 'O' 染成 'F'（free），最后 O→X、F→O。
//           网格最大 200*200，dfs 深度最坏 4 万层，压测见 tests.cpp 的栈参数。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 被围绕的区域
// 给你一个 m x n 的矩阵 board ，由若干字符 'X' 和 'O' ，找到所有被 'X' 围绕的区域
// 并将这些区域里所有的 'O' 用 'X' 填充。
// 测试链接 : https://leetcode.cn/problems/surrounded-regions/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code02_SurroundedRegions {

	static void solve(vector<vector<char>>& board) {
		int n = (int)board.size();
		int m = (int)board[0].size();
		// 上下两条边
		for (int j = 0; j < m; j++) {
			if (board[0][j] == 'O') {
				dfs(board, n, m, 0, j);
			}
			if (board[n - 1][j] == 'O') {
				dfs(board, n, m, n - 1, j);
			}
		}
		// 左右两条边（去掉已经处理过的四个角）
		for (int i = 1; i < n - 1; i++) {
			if (board[i][0] == 'O') {
				dfs(board, n, m, i, 0);
			}
			if (board[i][m - 1] == 'O') {
				dfs(board, n, m, i, m - 1);
			}
		}
		// 收尾：没被标记成 F 的 O 就是被包围的
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				if (board[i][j] == 'O') {
					board[i][j] = 'X';
				}
				if (board[i][j] == 'F') {
					board[i][j] = 'O';
				}
			}
		}
	}

	static void dfs(vector<vector<char>>& board, int n, int m, int i, int j) {
		if (i < 0 || i == n || j < 0 || j == m || board[i][j] != 'O') {
			return;
		}
		board[i][j] = 'F';
		dfs(board, n, m, i + 1, j);
		dfs(board, n, m, i - 1, j);
		dfs(board, n, m, i, j + 1);
		dfs(board, n, m, i, j - 1);
	}

};