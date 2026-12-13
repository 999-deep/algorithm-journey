// ============================================================
// 第 140 集【扩展】扩展欧几里得和二元一次不定方程  ·  Code04_Area
// 题目：Area（POJ 1265）
//   机器人从 (0,0) 出发走 n 段 (dx,dy) 后回到原点，路线逆时针围成多边形。
//   输出内部格点数、边上格点数、多边形面积（保留一位小数）。
// 题目链接：http://poj.org/problem?id=1265
// 原文件  ：src/class140/Code04_Area.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Area.cpp -o Code04
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 机器人的移动区域
// 二维网格中只有x和y的值都为整数的坐标，才叫格点
// 某个机器人从格点(0,0)出发，每次机器人都走直线到达(x + dx, y + dy)的格点
// 一共移动n次，每次的(dx, dy)都给定，途中路线不会交叉，输入保证机器人最终回到(0,0)
// 机器人走的路线所围成的区域一定是多边形，输入保证机器人一定沿着逆时针方向行动
// 返回多边形的内部一共几个格点，多边形的边上一共几个格点，多边形的面积
// 3 <= n <= 100
// -100 <= dx、dy <= 100
// 测试链接 : http://poj.org/problem?id=1265
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code04_Area {

    static long long gcd(long long a, long long b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    // 把原 main 的循环体抽出来，便于对拍；输入为 n 段位移，顺序不变
    static string solve(int t, const vector<pair<int, int>>& moves) {
        int n = (int) moves.size();
        int edges = 0;
        double area = 0;
        for (int i = 0, x = 0, y = 0, dx, dy; i < n; i++) {
            dx = moves[i].first;
            dy = moves[i].second;
            // 题目3的重要结论
            edges += (int) gcd(std::llabs((long long) dx), std::llabs((long long) dy));
            // 逆时针方向转动的鞋带公式
            area += (double) ((long long) x * (y + dy) - (long long) (x + dx) * y);
            x += dx;
            y += dy;
        }
        // 鞋带公式最后要/2
        area /= 2;
        // pick定理
        // 多边形面积 = 边界上格点数/2 + 内部格点数 - 1
        // 内部格点数 = 多边形面积 - 边界上格点数/2 + 1
        int inners = (int) (area) - edges / 2 + 1;
        ostringstream out;
        out << "Scenario #" << t << ":\n";
        out << inners << " " << edges << " ";
        out << fixed << setprecision(1) << area;
        out << "\n\n";
        return out.str();
    }

};

#ifndef NO_MAIN
int main() {
    // 等价于原 java 的 StreamTokenizer 读入
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int cases;
    cin >> cases;
    for (int t = 1; t <= cases; t++) {
        int n;
        cin >> n;
        vector<pair<int, int>> moves(n);
        for (int i = 0; i < n; i++) {
            cin >> moves[i].first >> moves[i].second;
        }
        cout << Code04_Area::solve(t, moves);
    }
    cout.flush();
    return 0;
}
#endif