// ============================================================
// 第 064 集【必备】Dijkstra算法、分层图最短路  ·  Code04_ShortestPathToGetAllKeys
// 题目：获取所有钥匙的最短路径（LeetCode 864）
//   二维网格中 '.' 空房间、'#' 墙、'@' 起点、小写字母是钥匙、大写字母是锁；
//   没有对应钥匙不能通过锁，求拿到全部钥匙的最少移动次数，拿不到返回 -1。
// 题目链接：https://leetcode.cn/problems/shortest-path-to-get-all-keys
// 原文件  ：src/class064/Code04_ShortestPathToGetAllKeys.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_ShortestPathToGetAllKeys.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           这题是 BFS（钥匙状态 1<<k 当层级），和 Dijkstra 同属"图上最短路"家族。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 获取所有钥匙的最短路径
// 给定一个二维网格 grid ，其中：
// '.' 代表一个空房间、'#' 代表一堵、'@' 是起点
// 小写字母代表钥匙、大写字母代表锁
// 从起点开始出发，一次移动是指向四个基本方向之一行走一个单位空间
// 不能在网格外面行走，也无法穿过一堵墙
// 如果途经一个钥匙，我们就把它捡起来。除非我们手里有对应的钥匙，否则无法通过锁。
// 假设 k 为 钥匙/锁 的个数，且满足 1 <= k <= 6，
// 字母表中的前 k 个字母在网格中都有自己对应的一个小写和一个大写字母
// 换言之，每个锁有唯一对应的钥匙，每个钥匙也有唯一对应的锁
// 另外，代表钥匙和锁的字母互为大小写并按字母顺序排列
// 返回获取所有钥匙所需要的移动的最少次数。如果无法获取所有钥匙，返回 -1 。
// 测试链接：https://leetcode.cn/problems/shortest-path-to-get-all-keys

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code04_ShortestPathToGetAllKeys {

    static const int MAXN = 31;

    static const int MAXM = 31;

    static const int MAXK = 6;

    // 0:上，1:右，2:下，3:左
    inline static int move[5] = { -1, 0, 1, 0, -1 };

    // 原 Java 是 char[MAXN][]（每行一条 char[]），这里用 vector<string>，
    // 下标写法 grid[i][j] 与原版完全一致
    inline static vector<string> grid;

    inline static bool visited[MAXN][MAXM][1 << MAXK];

    // 0 : 行
    // 1 : 列
    // 2 : 收集钥匙的状态
    inline static int queue[MAXN * MAXM * (1 << MAXK)][3];

    inline static int l, r, n, m, key;

    // 数组名 queue 与 std::queue 同名，但类作用域内 queue[...] 一律指这个成员数组
    static void build(vector<string>& g) {
        l = r = key = 0;
        n = (int)g.size();
        m = (int)g[0].size();
        grid.assign(g.begin(), g.end());
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                if (grid[i][j] == '@') {
                    queue[r][0] = i;
                    queue[r][1] = j;
                    // 0 : 000000
                    queue[r++][2] = 0;
                }
                if (grid[i][j] >= 'a' && grid[i][j] <= 'f') {
                    key |= 1 << (grid[i][j] - 'a');
                }
            }
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                for (int s = 0; s <= key; s++) {
                    visited[i][j][s] = false;
                }
            }
        }
    }

    static int shortestPathAllKeys(vector<string>& g) {
        build(g);
        int level = 1;
        while (l < r) {
            for (int k = 0, size = r - l, x, y, s; k < size; k++) {
                x = queue[l][0];
                y = queue[l][1];
                s = queue[l++][2];
                for (int i = 0, nx, ny, ns; i < 4; i++) {
                    nx = x + move[i];
                    ny = y + move[i + 1];
                    ns = s;
                    if (nx < 0 || nx == n || ny < 0 || ny == m || grid[nx][ny] == '#') {
                        // 越界或者障碍
                        continue;
                    }
                    if (grid[nx][ny] >= 'A' && grid[nx][ny] <= 'F' && ((ns & (1 << (grid[nx][ny] - 'A'))) == 0)) {
                        // 是锁，又没有对应的钥匙
                        continue;
                    }
                    if (grid[nx][ny] >= 'a' && grid[nx][ny] <= 'f') {
                        // 是某一把钥匙
                        ns |= (1 << (grid[nx][ny] - 'a'));
                    }
                    if (ns == key) {
                        // 常见剪枝
                        // 发现终点直接返回
                        // 不用等都结束
                        return level;
                    }
                    if (!visited[nx][ny][ns]) {
                        visited[nx][ny][ns] = true;
                        queue[r][0] = nx;
                        queue[r][1] = ny;
                        queue[r++][2] = ns;
                    }
                }
            }
            level++;
        }
        return -1;
    }

};

#ifndef NO_MAIN
// 本地自测：n，然后 n 行网格串
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<string> g(n);
    for (int i = 0; i < n; i++) {
        cin >> g[i];
    }
    cout << Code04_ShortestPathToGetAllKeys::shortestPathAllKeys(g) << '\n';
    return 0;
}
#endif