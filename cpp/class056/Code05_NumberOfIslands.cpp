// ============================================================
// 第 056 集【必备】并查集-上  ·  Code05_NumberOfIslands
// 题目：岛屿数量（LeetCode 200）
//   由 '1'（陆地）和 '0'（水）组成的二维网格，求四连通的岛屿个数。
// 题目链接：https://leetcode.cn/problems/number-of-islands/
// 原文件  ：src/class056/Code05_NumberOfIslands.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_NumberOfIslands.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           union 是 C++ 关键字，方法名改为 union_；
//           另外 build 里的局部变量 index 与成员函数 index 同名，
//           Java 靠括号能区分，C++ 的局部变量会遮蔽成员函数，
//           所以局部变量改名 idx（成员函数 index 保持原名）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 岛屿数量
// 给你一个由 '1'（陆地）和 '0'（水）组成的的二维网格，请你计算网格中岛屿的数量
// 岛屿总是被水包围，并且每座岛屿只能由水平方向和/或竖直方向上相邻的陆地连接形成
// 此外，你可以假设该网格的四条边均被水包围
// 测试链接 : https://leetcode.cn/problems/number-of-islands/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code05_NumberOfIslands {

    // 并查集的做法
    static int numIslands(vector<vector<char>>& board) {
        int n = (int)board.size();
        int m = (int)board[0].size();
        build(n, m, board);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (board[i][j] == '1') {
                    if (j > 0 && board[i][j - 1] == '1') {
                        union_(i, j, i, j - 1);
                    }
                    if (i > 0 && board[i - 1][j] == '1') {
                        union_(i, j, i - 1, j);
                    }
                }
            }
        }
        return sets;
    }

    static const int MAXSIZE = 100001;

    inline static int father[MAXSIZE];

    inline static int cols;

    inline static int sets;

    static void build(int n, int m, vector<vector<char>>& board) {
        // 原 java 局部变量就叫 index，与成员函数 index 同名，C++ 里必须改名
        cols = m;
        sets = 0;
        for (int a = 0; a < n; a++) {
            for (int b = 0, idx; b < m; b++) {
                if (board[a][b] == '1') {
                    idx = index(a, b);
                    father[idx] = idx;
                    sets++;
                }
            }
        }
    }

    static int index(int a, int b) {
        return a * cols + b;
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    // 原方法名 union，C++ 里 union 是关键字，只能改名
    static void union_(int a, int b, int c, int d) {
        int fx = find(index(a, b));
        int fy = find(index(c, d));
        if (fx != fy) {
            father[fx] = fy;
            sets--;
        }
    }

};