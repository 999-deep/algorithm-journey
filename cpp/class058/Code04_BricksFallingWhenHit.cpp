// ============================================================
// 第 058 集【必备】洪水填充  ·  Code04_BricksFallingWhenHit
// 题目：打砖块（LeetCode 803）
//   每次敲掉一格砖，问这一次有多少块砖因为失去与顶部的连通而掉落。
// 题目链接：https://leetcode.cn/problems/bricks-falling-when-hit/
// 原文件  ：src/class058/Code04_BricksFallingWhenHit.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_BricksFallingWhenHit.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           逆向思维：先把所有要敲的砖一次性挖掉，再从上往下泛洪标记稳定的砖（染成 2），
//           然后倒着把砖加回来，加回来之后能被泛洪碰到的砖，就是这一敲掉落的砖。
//
//           ★ 与 Java 的语义差异（有意保留，已确认不影响答案）：
//             原 java 是 grid = g，即 grid 是调用方数组的引用别名，
//             方法内对 grid 的修改会写回调用方的 g（LeetCode 的判题不检查 g）。
//             C++ 里 vector 赋值是深拷贝，grid 是 g 的一份副本，
//             因此调用方的 g 不会被改动。本题只返回 ans、不依赖 g 的改动，
//             所以结果与 Java 完全一致；代价是多一次 O(m*n) 的拷贝。
//             在 tests.cpp 里每次调用都传一份新网格，两种语义下结果相同。
//           网格最大 200*200，dfs 深度最坏 4 万层，压测见 tests.cpp 的栈参数。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 打砖块
// 有一个 m * n 的二元网格 grid ，其中 1 表示砖块，0 表示空白
// 砖块 稳定（不会掉落）的前提是：
// 一块砖直接连接到网格的顶部，或者
// 至少有一块相邻（4 个方向之一）砖块 稳定 不会掉落时
// 给你一个数组 hits ，这是需要依次消除砖块的位置
// 每当消除 hits[i] = (rowi, coli) 位置上的砖块时，对应位置的砖块（若存在）会消失
// 然后其他的砖块可能因为这一消除操作而 掉落
// 一旦砖块掉落，它会 立即 从网格 grid 中消失（即，它不会落在其他稳定的砖块上）
// 返回一个数组 result ，其中 result[i] 表示第 i 次消除操作对应掉落的砖块数目。
// 注意，消除可能指向是没有砖块的空白位置，如果发生这种情况，则没有砖块掉落。
// 测试链接 : https://leetcode.cn/problems/bricks-falling-when-hit/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code04_BricksFallingWhenHit {

	inline static int n, m;

	inline static vector<vector<int>> grid;

	static vector<int> hitBricks(vector<vector<int>>& g, vector<vector<int>>& h) {
		grid = g;                 // 原 java 是 grid = g 的引用别名，这里是深拷贝，见文件头说明
		n = (int)g.size();
		m = (int)g[0].size();
		vector<int> ans(h.size(), 0);
		// 只有一行时，所有砖都直接连着顶部，永远不会掉
		if (n == 1) {
			return ans;
		}
		// 先把所有要敲的位置都挖掉（命中空格时 1 -> 0，多敲一次会变成 -1，倒推时会加回来）
		for (auto& hit : h) {
			grid[hit[0]][hit[1]]--;
		}
		// 从顶部泛洪，把所有「稳定」的砖染成 2
		for (int i = 0; i < m; i++) {
			dfs(0, i);
		}
		// 倒着把砖加回来
		for (int i = (int)h.size() - 1, row, col; i >= 0; i--) {
			row = h[i][0];
			col = h[i][1];
			grid[row][col]++;
			if (worth(row, col)) {
				// dfs 返回新增的 2 的个数，减去刚加回来的这一块
				ans[i] = dfs(row, col) - 1;
			}
		}
		return ans;
	}

	// 从(i,j)格子出发，遇到1就感染成2
	// 统计新增了几个2！
	static int dfs(int i, int j) {
		if (i < 0 || i == n || j < 0 || j == m || grid[i][j] != 1) {
			return 0;
		}
		grid[i][j] = 2;
		return 1 + dfs(i + 1, j) + dfs(i, j + 1) + dfs(i - 1, j) + dfs(i, j - 1);
	}

	static bool worth(int i, int j) {
		return grid[i][j] == 1
				&&
				(i == 0
				|| (i > 0 && grid[i - 1][j] == 2)
				|| (i < n - 1 && grid[i + 1][j] == 2)
				|| (j > 0 && grid[i][j - 1] == 2)
				|| (j < m - 1 && grid[i][j + 1] == 2));
	}

};