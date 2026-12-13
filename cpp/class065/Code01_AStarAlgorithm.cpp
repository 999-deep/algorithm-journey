// ============================================================
// 第 065 集【必备】A星、Floyd、Bellman-Ford与SPFA  ·  Code01_AStarAlgorithm
// 题目：A* 算法模版（对数器验证）
//   grid[i][j]==0 代表障碍、==1 代表道路，只能走上、下、左、右，
//   返回从 (startX,startY) 到 (targetX,targetY) 的最短距离（起点记为 1 步）。
// 题目链接：（课堂模版，无外链，用对数器 minDistance1 vs minDistance2 验证）
// 原文件  ：src/class065/Code01_AStarAlgorithm.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_AStarAlgorithm.cpp -o Code01
// 说明    ：模版模式，不带输入；main 就是原 java 的「功能测试 + 性能测试」。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// A*算法模版（对数器验证）
// 保留原 Java 类名
struct Code01_AStarAlgorithm {

    // 0:上，1:右，2:下，3:左
    inline static int move[5] = { -1, 0, 1, 0, -1 };

    // 堆上的一条记录
    // x : 行
    // y : 列
    // d : 排序用的代价（Dijkstra 是「源点到当前点的距离」，A* 是「距离 + 到终点的预估」）
    struct Node {
        int x, y, d;
    };

    // 小根堆比较器，只按 d 排
    struct Cmp {
        bool operator()(const Node& a, const Node& b) const {
            return a.d > b.d;
        }
    };

    // Dijkstra算法
    // grid[i][j] == 0 代表障碍
    // grid[i][j] == 1 代表道路
    // 只能走上、下、左、右，不包括斜线方向
    // 返回从(startX, startY)到(targetX, targetY)的最短距离
    static int minDistance1(const vector<vector<int>>& grid, int startX, int startY, int targetX, int targetY) {
        if (grid[startX][startY] == 0 || grid[targetX][targetY] == 0) {
            return -1;
        }
        int n = (int) grid.size();
        int m = (int) grid[0].size();
        vector<vector<int>> distance(n, vector<int>(m, INT_MAX));
        distance[startX][startY] = 1;
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        priority_queue<Node, vector<Node>, Cmp> heap;
        // 0 : 行
        // 1 : 列
        // 2 : 从源点出发到达当前点的距离
        heap.push({ startX, startY, 1 });
        while (!heap.empty()) {
            Node cur = heap.top();
            heap.pop();
            int x = cur.x;
            int y = cur.y;
            if (visited[x][y]) {
                continue;
            }
            visited[x][y] = true;
            if (x == targetX && y == targetY) {
                return distance[x][y];
            }
            for (int i = 0, nx, ny; i < 4; i++) {
                nx = x + move[i];
                ny = y + move[i + 1];
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && grid[nx][ny] == 1 && !visited[nx][ny]
                        && distance[x][y] + 1 < distance[nx][ny]) {
                    distance[nx][ny] = distance[x][y] + 1;
                    heap.push({ nx, ny, distance[x][y] + 1 });
                }
            }
        }
        return -1;
    }

    // A*算法
    // grid[i][j] == 0 代表障碍
    // grid[i][j] == 1 代表道路
    // 只能走上、下、左、右，不包括斜线方向
    // 返回从(startX, startY)到(targetX, targetY)的最短距离
    static int minDistance2(const vector<vector<int>>& grid, int startX, int startY, int targetX, int targetY) {
        if (grid[startX][startY] == 0 || grid[targetX][targetY] == 0) {
            return -1;
        }
        int n = (int) grid.size();
        int m = (int) grid[0].size();
        vector<vector<int>> distance(n, vector<int>(m, INT_MAX));
        distance[startX][startY] = 1;
        vector<vector<bool>> visited(n, vector<bool>(m, false));
        // 0 : 行
        // 1 : 列
        // 2 : 从源点出发到达当前点的距离 + 当前点到终点的预估距离
        priority_queue<Node, vector<Node>, Cmp> heap;
        heap.push({ startX, startY, 1 + f1(startX, startY, targetX, targetY) });
        while (!heap.empty()) {
            Node cur = heap.top();
            heap.pop();
            int x = cur.x;
            int y = cur.y;
            if (visited[x][y]) {
                continue;
            }
            visited[x][y] = true;
            if (x == targetX && y == targetY) {
                return distance[x][y];
            }
            for (int i = 0, nx, ny; i < 4; i++) {
                nx = x + move[i];
                ny = y + move[i + 1];
                if (nx >= 0 && nx < n && ny >= 0 && ny < m && grid[nx][ny] == 1 && !visited[nx][ny]
                        && distance[x][y] + 1 < distance[nx][ny]) {
                    distance[nx][ny] = distance[x][y] + 1;
                    heap.push({ nx, ny, distance[x][y] + 1 + f1(nx, ny, targetX, targetY) });
                }
            }
        }
        return -1;
    }

    // 曼哈顿距离
    static int f1(int x, int y, int targetX, int targetY) {
        return (abs(targetX - x) + abs(targetY - y));
    }

    // 对角线距离
    static int f2(int x, int y, int targetX, int targetY) {
        return max(abs(targetX - x), abs(targetY - y));
    }

    // 欧式距离
    static double f3(int x, int y, int targetX, int targetY) {
        return sqrt(pow((double) (targetX - x), 2) + pow((double) (targetY - y), 2));
    }

    // 为了测试
    static vector<vector<int>> randomGrid(int n, mt19937& rng) {
        vector<vector<int>> grid(n, vector<int>(n));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                // Java 的 Math.random() < 0.3，这里用 mt19937
                if ((rng() % 1000000) < 300000) {
                    // 每个格子有30%概率是0
                    grid[i][j] = 0;
                } else {
                    // 每个格子有70%概率是1
                    grid[i][j] = 1;
                }
            }
        }
        return grid;
    }

};

#ifndef NO_MAIN
// 为了测试
int main() {
    using C = Code01_AStarAlgorithm;
    mt19937 rng((unsigned) chrono::system_clock::now().time_since_epoch().count());
    int len = 100;
    int testTime = 10000;
    cout << "功能测试开始" << endl;
    for (int i = 0; i < testTime; i++) {
        int n = (int) (rng() % (unsigned) len) + 2;
        vector<vector<int>> grid = C::randomGrid(n, rng);
        int startX = (int) (rng() % (unsigned) n);
        int startY = (int) (rng() % (unsigned) n);
        int targetX = (int) (rng() % (unsigned) n);
        int targetY = (int) (rng() % (unsigned) n);
        int ans1 = C::minDistance1(grid, startX, startY, targetX, targetY);
        int ans2 = C::minDistance2(grid, startX, startY, targetX, targetY);
        if (ans1 != ans2) {
            cout << "出错了!" << endl;
        }
    }
    cout << "功能测试结束" << endl;

    cout << "性能测试开始" << endl;
    vector<vector<int>> grid = C::randomGrid(4000, rng);
    int startX = 0;
    int startY = 0;
    int targetX = 3900;
    int targetY = 3900;
    auto start = chrono::steady_clock::now();
    int ans1 = C::minDistance1(grid, startX, startY, targetX, targetY);
    auto end = chrono::steady_clock::now();
    cout << "运行dijskra算法结果: " << ans1
         << ", 运行时间(毫秒) : " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << endl;
    start = chrono::steady_clock::now();
    int ans2 = C::minDistance2(grid, startX, startY, targetX, targetY);
    end = chrono::steady_clock::now();
    cout << "运行A*算法结果: " << ans2
         << ", 运行时间(毫秒) : " << chrono::duration_cast<chrono::milliseconds>(end - start).count() << endl;
    cout << "性能测试结束" << endl;
    return 0;
}
#endif