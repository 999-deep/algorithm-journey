// ============================================================
// 第 064 集【必备】Dijkstra算法、分层图最短路  ·  Code05_VisitCityMinCost
// 题目：电动车游城市（LeetCode 落谷/LCP 类题，测试链接为力扣题）
//   N 个景点编号 0..N-1，paths[i] = {城市A, 城市B, 距离} 是双向通路；
//   电动车满电可行驶 cnt，每走 1 单位距离耗 1 电量、花 1 单位时间；
//   初始电量为 0，每个城市都能充电，charge[i] 是每充 1 单位电花的时间。
//   求从 start 到 end 的最少总时间。
// 题目链接：https://leetcode.cn/problems/DFPeFJ/
// 原文件  ：src/class064/Code05_VisitCityMinCost.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_VisitCityMinCost.cpp -o Code05
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           这是"分层图"：把 (城市, 电量) 当成图上的一个点再做 Dijkstra。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 电动车游城市
// 小明的电动车电量充满时可行驶距离为 cnt，每行驶 1 单位距离消耗 1 单位电量，且花费 1 单位时间
// 小明想选择电动车作为代步工具。地图上共有 N 个景点，景点编号为 0 ~ N-1
// 他将地图信息以 [城市 A 编号,城市 B 编号,两城市间距离] 格式整理在在二维数组 paths，
// 表示城市 A、B 间存在双向通路。
// 初始状态，电动车电量为 0。每个城市都设有充电桩，
// charge[i] 表示第 i 个城市每充 1 单位电量需要花费的单位时间。
// 请返回小明最少需要花费多少单位时间从起点城市 start 抵达终点城市 end
// 测试链接 : https://leetcode.cn/problems/DFPeFJ/

// 保留原 Java 类名（提交 LeetCode 时改名 Solution）
struct Code05_VisitCityMinCost {

    // 小根堆比较器：原 Java 是 (a, b) -> (a[2] - b[2])
    // 0 : 当前点
    // 1 : 来到当前点的电量
    // 2 : 花费时间
    struct Cmp {
        bool operator()(const array<int, 3>& a, const array<int, 3>& b) const {
            return a[2] > b[2];
        }
    };

    // 电动车总电量，cnt
    static int electricCarPlan(vector<vector<int>>& paths, int cnt, int start, int end, vector<int>& charge) {
        int n = (int)charge.size();
        vector<vector<array<int, 2>>> graph(n);
        for (auto& path : paths) {
            graph[path[0]].push_back({ path[1], path[2] });
            graph[path[1]].push_back({ path[0], path[2] });
        }
        // n : 0 ~ n-1，不代表图上的点
        // (点，到达这个点的电量)图上的点！
        vector<vector<int>> distance(n, vector<int>(cnt + 1, INT_MAX));
        distance[start][0] = 0;
        vector<vector<bool>> visited(n, vector<bool>(cnt + 1, false));
        // 0 : 当前点
        // 1 : 来到当前点的电量
        // 2 : 花费时间
        priority_queue<array<int, 3>, vector<array<int, 3>>, Cmp> heap;
        heap.push({ start, 0, 0 });
        while (!heap.empty()) {
            array<int, 3> record = heap.top();
            heap.pop();
            int cur = record[0];
            int power = record[1];
            int cost = record[2];
            if (visited[cur][power]) {
                continue;
            }
            if (cur == end) {
                // 常见剪枝
                // 发现终点直接返回
                // 不用等都结束
                return cost;
            }
            visited[cur][power] = true;
            if (power < cnt) {
                // 充一格电
                // cur, power+1
                if (!visited[cur][power + 1] && cost + charge[cur] < distance[cur][power + 1]) {
                    distance[cur][power + 1] = cost + charge[cur];
                    heap.push({ cur, power + 1, cost + charge[cur] });
                }
            }
            for (auto& edge : graph[cur]) {
                // 不充电去别的城市
                int nextCity = edge[0];
                int restPower = power - edge[1];
                int nextCost = cost + edge[1];
                if (restPower >= 0 && !visited[nextCity][restPower] && nextCost < distance[nextCity][restPower]) {
                    distance[nextCity][restPower] = nextCost;
                    heap.push({ nextCity, restPower, nextCost });
                }
            }
        }
        return -1;
    }

};

#ifndef NO_MAIN
// 本地自测：n cnt start end，然后 n 个 charge，然后 pathNum 行 {a b w}
int main() {
    int n, cnt, start, end;
    if (!(cin >> n >> cnt >> start >> end)) return 0;
    vector<int> charge(n);
    for (int i = 0; i < n; i++) {
        cin >> charge[i];
    }
    int p;
    cin >> p;
    vector<vector<int>> paths(p, vector<int>(3));
    for (int i = 0; i < p; i++) {
        cin >> paths[i][0] >> paths[i][1] >> paths[i][2];
    }
    cout << Code05_VisitCityMinCost::electricCarPlan(paths, cnt, start, end, charge) << '\n';
    return 0;
}
#endif