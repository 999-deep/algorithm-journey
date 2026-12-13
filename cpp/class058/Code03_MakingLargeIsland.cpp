// ============================================================
// 第 058 集【必备】洪水填充  ·  Code03_MakingLargeIsland
// 题目：最大人工岛（LeetCode 827）
//   最多把一格 0 变成 1，求操作后网格里最大的岛屿面积。
// 题目链接：https://leetcode.cn/problems/making-a-large-island/
// 原文件  ：src/class058/Code03_MakingLargeIsland.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MakingLargeIsland.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           两遍洪水填充：第一遍给每个岛打编号 id（从 2 开始）并统计面积，
//           第二遍枚举每个 0，看它四邻里出现了哪些不同的 id，去重后面积相加再 +1。
//           原 java 的 boolean[] visited 用 up/down/left/right 四个下标当标记，
//           每次用完清零，C++ 用 vector<char> 照抄（下标 0 也是合法 id，代表「没有岛」）。
//           网格最大 500*500，dfs 深度最坏 25 万层，压测见 tests.cpp 的栈参数。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最大人工岛
// 给你一个大小为 n * n 二进制矩阵 grid 。最多 只能将一格 0 变成 1 。
// 返回执行此操作后，grid 中最大的岛屿面积是多少？
// 岛屿 由一组上、下、左、右四个方向相连的 1 形成
// 测试链接 : https://leetcode.cn/problems/making-a-large-island/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code03_MakingLargeIsland {

	static int largestIsland(vector<vector<int>>& grid) {
		int n = (int)grid.size();
		int m = (int)grid[0].size();
		int id = 2;
		// 第一遍：把每座岛染成不同的编号 id（1 保留给「还没被访问的陆地」）
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				if (grid[i][j] == 1) {
					dfs(grid, n, m, i, j, id++);
				}
			}
		}
		// sizes[k]：编号为 k 的岛的面积
		vector<int> sizes(id, 0);
		int ans = 0;
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				if (grid[i][j] > 1) {
					// 原 java：ans = Math.max(ans, ++sizes[grid[i][j]]);
					// 前置自增，取的是加完之后的值
					ans = max(ans, ++sizes[grid[i][j]]);
				}
			}
		}
		// 讨论所有的0，变成1，能带来的最大岛的大小
		vector<char> visited(id, 0);
		int up, down, left, right, merge;
		for (int i = 0; i < n; i++) {
			for (int j = 0; j < m; j++) {
				if (grid[i][j] == 0) {
					up = i > 0 ? grid[i - 1][j] : 0;
					down = i + 1 < n ? grid[i + 1][j] : 0;
					left = j > 0 ? grid[i][j - 1] : 0;
					right = j + 1 < m ? grid[i][j + 1] : 0;
					visited[up] = true;
					merge = 1 + sizes[up];
					if (!visited[down]) {
						merge += sizes[down];
						visited[down] = true;
					}
					if (!visited[left]) {
						merge += sizes[left];
						visited[left] = true;
					}
					if (!visited[right]) {
						merge += sizes[right];
						visited[right] = true;
					}
					ans = max(ans, merge);
					visited[up] = false;
					visited[down] = false;
					visited[left] = false;
					visited[right] = false;
				}
			}
		}
		return ans;
	}

	static void dfs(vector<vector<int>>& grid, int n, int m, int i, int j, int id) {
		if (i < 0 || i == n || j < 0 || j == m || grid[i][j] != 1) {
			return;
		}
		//  grid[i][j] == 1
		grid[i][j] = id;
		dfs(grid, n, m, i - 1, j, id);
		dfs(grid, n, m, i + 1, j, id);
		dfs(grid, n, m, i, j - 1, id);
		dfs(grid, n, m, i, j + 1, id);
	}

};