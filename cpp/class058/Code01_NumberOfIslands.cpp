// ============================================================
// 第 058 集【必备】洪水填充  ·  Code01_NumberOfIslands
// 题目：岛屿数量（LeetCode 200）
//   由 '1'（陆地）和 '0'（水）组成的二维网格，求四连通的岛屿个数。
// 题目链接：https://leetcode.cn/problems/number-of-islands/
// 原文件  ：src/class058/Code01_NumberOfIslands.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_NumberOfIslands.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           原 java 用 board[i][j] = 0（'\0'）当已访问标记，C++ 照抄；
//           网格最大 300*300，dfs 递归深度最坏可达 9 万层，
//           MinGW 默认栈只有 2MB，压测时需要 -Wl,--stack,67108864（见 tests.cpp）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 岛屿数量
// 给你一个由 '1'（陆地）和 '0'（水）组成的的二维网格，请你计算网格中岛屿的数量
// 岛屿总是被水包围，并且每座岛屿只能由水平方向和/或竖直方向上相邻的陆地连接形成
// 此外，你可以假设该网格的四条边均被水包围
// 测试链接 : https://leetcode.cn/problems/number-of-islands/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code01_NumberOfIslands {

	// 洪水填充的做法
	// board : n * m
	// O(n*m)最优解！
	static int numIslands(vector<vector<char>>& board) {
		int n = (int)board.size();
		int m = (int)board[0].size();
		int islands = 0;
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				if (board[i][j] == '1') {
					islands++;
					dfs(board, n, m, i, j);
				}
			}
		}
		return islands;
	}

	static void dfs(vector<vector<char>>& board, int n, int m, int i, int j) {
		if (i < 0 || i == n || j < 0 || j == m || board[i][j] != '1') {
			return;
		}
		// board[i][j] = '1'
		// 原 java 写的是 board[i][j] = 0，即把字符置成 '\0' 作为「已感染」标记
		board[i][j] = 0;
		dfs(board, n, m, i - 1, j);
		dfs(board, n, m, i + 1, j);
		dfs(board, n, m, i, j - 1);
		dfs(board, n, m, i, j + 1);
	}

};