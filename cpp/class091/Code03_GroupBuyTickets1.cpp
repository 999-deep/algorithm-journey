// ============================================================
// 第 091 集【必备】贪心经典题目专题3  ·  Code03_GroupBuyTickets1
// 题目：组团买票（课上版，对数器验证）
//   景区有 m 个项目，项目 i 的两个参数 game[i] = {Ki, Bi}，Ki、Bi 一定是正数。
//   如果有 x 个人买项目 i 的票，单张门票价格 = Bi - Ki * x，
//   x 个人游玩该项目的总花费是 max{ x * (Bi - Ki * x), 0 }（倒贴钱不算）。
//   单位有 n 个人，每人最多选 1 个项目，也可以不选，求最保险的钱数
//   （即所有人都任意选择之后，最坏情况下的总花费）。
// 数据量描述 :
//   1 <= M、N、Ki、Bi <= 10^5
// 来自真实大厂笔试，没有在线测试，对数器验证
// 原文件  ：src/class091/Code03_GroupBuyTickets1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_GroupBuyTickets1.cpp -o Code03
// ============================================================
// 【与原 Java 的差异（原版 bug，已修）】
//   原版所有返回值、ans、earn() 都是 int。但题目给的上界是
//   N、M、Ki、Bi <= 10^5：若 m = n = 10^5 且 Ki 很小、Bi 很大，
//   每个人都能贡献接近 Bi 的增费，答案可以到 10^10，int 会溢出。
//   这里统一改成 long long，贪心逻辑一字未动。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_GroupBuyTickets1 {

    // 暴力方法
    // 为了验证
    // 每个人做出所有可能的选择
    // 时间复杂度O((m+1)的n次方)
    static long long enough1(int n, vector<vector<int>>& games) {
        int m = (int)games.size();
        vector<int> cnts(m, 0);
        return f(0, n, m, games, cnts);
    }

    static long long f(int i, int n, int m, vector<vector<int>>& games, vector<int>& cnts) {
        if (i == n) {
            long long ans = 0;
            for (int j = 0, k, b, x; j < m; j++) {
                k = games[j][0];
                b = games[j][1];
                x = cnts[j];
                // 原版是 int 乘法，b*x 能到 10^10，这里先转 long long
                ans += std::max((long long)b * x - (long long)k * x * x, 0LL);
            }
            return ans;
        } else {
            // 这个人谁也不选
            long long ans = f(i + 1, n, m, games, cnts);
            // 这个人选第 j 个项目
            for (int j = 0; j < m; j++) {
                cnts[j]++;
                ans = std::max(ans, f(i + 1, n, m, games, cnts));
                cnts[j]--;
            }
            return ans;
        }
    }

    struct Game {
        int ki;     // 折扣系数
        int bi;     // 门票原价
        int people; // 之前的人数

        Game(int k = 0, int b = 0) {
            ki = k;
            bi = b;
            people = 0;
        }

        // 如果再来一人，这个项目得到多少钱
        long long earn() const {
            // bi - (people + 1) * ki : 当前的人，门票原价减少了，当前的门票价格
            // people * ki : 当前人的到来，之前的所有人，门票价格都再减去ki
            // 两项合起来就是「再来一个人，这个项目的总花费增加多少」
            // 原版是 int 运算，这里转 long long 防止 (people+1)*ki 溢出
            return (long long)bi - (long long)(people + 1) * ki - (long long)people * ki;
        }
    };

    // 大根堆比较器：earn() 大的在堆顶
    // 对应 Java 的 (a, b) -> b.earn() - a.earn()
    struct GameCmp {
        bool operator()(const Game& a, const Game& b) const {
            return a.earn() < b.earn();
        }
    };

    // 正式方法
    // 时间复杂度O(n * logm)
    static long long enough2(int n, vector<vector<int>>& games) {
        // 哪个项目，再来一人挣得最多
        // 大根堆
        priority_queue<Game, vector<Game>, GameCmp> heap;
        for (auto& g : games) {
            heap.push(Game(g[0], g[1]));
        }
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            // 一个个的人，依次送到当前最挣钱的项目里去
            // 增费 <= 0 说明再塞人也不会让总花费变大，剩下的钱不用准备
            if (heap.top().earn() <= 0) {
                break;
            }
            Game cur = heap.top();
            heap.pop();
            ans += cur.earn();
            cur.people++;
            heap.push(cur);
        }
        return ans;
    }

    // 为了验证
    static vector<vector<int>> randomGames(int m, int v, mt19937& rng) {
        vector<vector<int>> ans(m, vector<int>(2, 0));
        for (int i = 0; i < m; i++) {
            ans[i][0] = (int)(rng() % v) + 1;
            ans[i][1] = (int)(rng() % v) + 1;
        }
        return ans;
    }

    // 为了验证
    static void mainTest() {
        int N = 8;
        int M = 8;
        int V = 20;
        int testTimes = 2000;
        mt19937 rng(20261211u);
        cout << "测试开始" << "\n";
        for (int i = 1; i <= testTimes; i++) {
            int n = (int)(rng() % N) + 1;
            int m = (int)(rng() % M) + 1;
            vector<vector<int>> games = randomGames(m, V, rng);
            long long ans1 = enough1(n, games);
            long long ans2 = enough2(n, games);
            if (ans1 != ans2) {
                cout << "出错了！" << "\n";
            }
            if (i % 100 == 0) {
                cout << "测试到第" << i << "组" << "\n";
            }
        }
        cout << "测试结束" << "\n";
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 的 main 是对数器（暴力 vs 贪心，随机 2000 组），照搬
    Code03_GroupBuyTickets1::mainTest();
    return 0;
}
#endif