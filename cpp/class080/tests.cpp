// ============================================================
// 第 080 集【必备】状压dp-上  ·  tests.cpp
// 对拍 + 边界检查：
//   Code01_CanIWin                       状压dp  vs  无记忆化纯递归（同一博弈的独立实现）
//   Code02_MatchsticksToSquare           状压dp  vs  4^n 暴力分配 / Code03 剪枝暴搜
//   Code03_PartitionToKEqualSumSubsets   状压dp  vs  k^n 暴力分配 / 剪枝暴搜
//   Code04_TSP1 / Code04_TSP2            状压dp  vs  全排列暴力，且两版互相校验
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN

#include "Code01_CanIWin.cpp"
#include "Code02_MatchsticksToSquare.cpp"
#include "Code03_PartitionToKEqualSumSubsets.cpp"
#include "Code04_TSP1.cpp"
#include "Code04_TSP2.cpp"

static int fails = 0;
static long long checks = 0;

static void check(bool ok, const string& msg) {
    checks++;
    if (!ok) {
        fails++;
        cout << "[FAIL] " << msg << "\n";
    }
}

// ============================================================
// 一、Code01_CanIWin
// 暴力：完全相同的博弈规则，但不做记忆化，纯递归展开全部走法。
// 返回 0 = 当前走的人必输，1 = 必赢，2 = 和棋（谁都到不了 m）。
// 注意：这里必须显式区分「和棋」和「输」，因为 1~n 全取完仍可能达不到 m，
// 此时游戏无人获胜，先手不算赢 —— 这正是原版 canIWin 里
// 「n*(n+1)/2 < m 直接返回 false」那一行的来历。
// ============================================================
static int bruteOutcome(int n, int status, int rest) {
    if (rest <= 0) {
        return 0; // 上一个人已经让累加和到 m 了，我输
    }
    bool hasMove = false;
    bool canDraw = false;
    for (int i = 1; i <= n; i++) {
        if ((status & (1 << i)) != 0) {
            hasMove = true;
            int sub = bruteOutcome(n, status ^ (1 << i), rest - i);
            if (sub == 0) {
                return 1; // 有一手直接让对手必输，我就必赢
            }
            if (sub == 2) {
                canDraw = true;
            }
        }
    }
    if (!hasMove) {
        return 2; // 数字取完了也没人达到 m，和棋
    }
    return canDraw ? 2 : 0;
}

static bool bruteCanIWin(int n, int status, int rest) {
    return bruteOutcome(n, status, rest) == 1;
}

static void testCanIWin() {
    // 小数据全枚举对拍：n = 1..8，m 从 1 到总和 + 2
    for (int n = 1; n <= 8; n++) {
        int sum = n * (n + 1) / 2;
        int full = (1 << (n + 1)) - 1;
        for (int m = 1; m <= sum + 2; m++) {
            bool got = Code01_CanIWin::canIWin(n, m);
            bool exp = bruteCanIWin(n, full, m);
            if (got != exp) {
                check(false, "CanIWin n=" + to_string(n) + " m=" + to_string(m) +
                                 " got=" + (got ? "true" : "false") +
                                 " exp=" + (exp ? "true" : "false"));
            } else {
                checks++;
            }
        }
        // m == 0 时题目规定先手赢（特判分支）
        check(Code01_CanIWin::canIWin(n, 0) == true, "CanIWin n=" + to_string(n) + " m=0 应为 true");
    }

    // 题目示例 / 边界
    check(Code01_CanIWin::canIWin(10, 11) == false, "CanIWin(10,11) 应为 false（官方示例）");
    check(Code01_CanIWin::canIWin(10, 0) == true, "CanIWin(10,0) 应为 true（官方示例）");
    check(Code01_CanIWin::canIWin(10, 1) == true, "CanIWin(10,1) 应为 true（先手直接取1）");
    // 1~20 全加起来只有 210，m=300 谁也达不到 → 先手必输
    check(Code01_CanIWin::canIWin(20, 300) == false, "CanIWin(20,300) 应为 false（总和不足）");
    // 边界 n = 20：dp 大小 2^21，验证不越界且答案正确
    // m = 210 恰好等于总数，只能在第 20 次取数时达标，第 20 次是后手 → 先手输
    check(Code01_CanIWin::canIWin(20, 210) == false, "CanIWin(20,210) 应为 false（最后一手是后手）");
    check(Code01_CanIWin::canIWin(20, 1) == true, "CanIWin(20,1) 应为 true");
}

// ============================================================
// 二、Code02_MatchsticksToSquare
// 暴力：把每根火柴依次丢进 4 条边里的任意一条，4^n 完全枚举
// ============================================================
static bool bruteSquareRec(vector<int>& a, vector<int>& g, int idx, int side) {
    if (idx == (int)a.size()) {
        return g[0] == side && g[1] == side && g[2] == side && g[3] == side;
    }
    for (int i = 0; i < 4; i++) {
        if (g[i] + a[idx] <= side) {
            g[i] += a[idx];
            if (bruteSquareRec(a, g, idx + 1, side)) {
                g[i] -= a[idx];
                return true;
            }
            g[i] -= a[idx];
        }
    }
    return false;
}

static bool bruteSquare(vector<int>& a) {
    int sum = 0;
    for (int x : a) {
        sum += x;
    }
    if (sum % 4 != 0) {
        return false;
    }
    int side = sum / 4;
    vector<int> g(4, 0);
    return bruteSquareRec(a, g, 0, side);
}

static void testMatchsticks() {
    // 官方示例
    {
        vector<int> a = {1, 1, 2, 2, 2};
        check(Code02_MatchsticksToSquare::makesquare(a) == true, "marksquare [1,1,2,2,2] 应为 true");
        vector<int> b = {3, 3, 3, 3, 4};
        check(Code02_MatchsticksToSquare::makesquare(b) == false, "marksquare [3,3,3,3,4] 应为 false");
        vector<int> c = {5, 5, 5, 5, 16, 4, 4, 4, 4, 4, 3, 3, 3, 3, 4};
        check(Code02_MatchsticksToSquare::makesquare(c) == false, "marksquare 官方示例3 应为 false");
    }

    // 随机对拍：n = 1..8，用 4^n 暴力做裁判
    mt19937 rng(12345);
    for (int iter = 0; iter < 400; iter++) {
        int n = 1 + (int)(rng() % 8);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = 1 + (int)(rng() % 10);
        }
        bool got = Code02_MatchsticksToSquare::makesquare(a);
        bool exp = bruteSquare(a);
        if (got != exp) {
            check(false, "makesquare 对拍失败 n=" + to_string(n));
        } else {
            checks++;
        }
    }

    // 较大 n（最多 15）：用 Code03 的剪枝暴搜（完全不同的实现）做交叉验证
    for (int iter = 0; iter < 200; iter++) {
        int n = 9 + (int)(rng() % 7); // 9..15
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = 1 + (int)(rng() % 8);
        }
        bool got = Code02_MatchsticksToSquare::makesquare(a);
        vector<int> b = a;
        bool exp = Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets2(b, 4);
        if (got != exp) {
            check(false, "makesquare 大n交叉验证失败 n=" + to_string(n));
        } else {
            checks++;
        }
    }

    // 构造一定能拼成的情况：边长 S 随机切 4 份，打乱
    for (int iter = 0; iter < 100; iter++) {
        int side = 20 + (int)(rng() % 20);
        vector<int> a;
        for (int k = 0; k < 4; k++) {
            int remain = side;
            while (remain > 0) {
                int x = 1 + (int)(rng() % min(remain, 8));
                a.push_back(x);
                remain -= x;
            }
        }
        while ((int)a.size() > 15) { // LeetCode n <= 15，超了就重来
            a.clear();
            for (int k = 0; k < 4; k++) {
                int remain = side;
                while (remain > 0) {
                    int x = 1 + (int)(rng() % min(remain, 8));
                    a.push_back(x);
                    remain -= x;
                }
            }
            side = 8 + (int)(rng() % 12);
        }
        shuffle(a.begin(), a.end(), rng);
        check(Code02_MatchsticksToSquare::makesquare(a) == true, "makesquare 构造可解用例应为 true");
    }
}

// ============================================================
// 三、Code03_PartitionToKEqualSumSubsets
// 暴力：每个数依次丢进 k 个集合中的任意一个，k^n 完全枚举
// ============================================================
static bool bruteKRec(vector<int>& a, vector<int>& g, int idx, int target) {
    if (idx == (int)a.size()) {
        for (int x : g) {
            if (x != target) {
                return false;
            }
        }
        return true;
    }
    for (int i = 0; i < (int)g.size(); i++) {
        if (g[i] + a[idx] <= target) {
            g[i] += a[idx];
            if (bruteKRec(a, g, idx + 1, target)) {
                g[i] -= a[idx];
                return true;
            }
            g[i] -= a[idx];
        }
    }
    return false;
}

static bool bruteK(vector<int>& a, int k) {
    int sum = 0;
    for (int x : a) {
        sum += x;
    }
    if (k <= 0 || sum % k != 0) {
        return false;
    }
    vector<int> g(k, 0);
    return bruteKRec(a, g, 0, sum / k);
}

static void testPartitionK() {
    // 官方示例
    {
        vector<int> a = {4, 3, 2, 3, 5, 2, 1};
        check(Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets1(a, 4) == true, "partition [4,3,2,3,5,2,1] k=4 应为 true");
        vector<int> b = {1, 2, 3, 4};
        check(Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets1(b, 3) == false, "partition [1,2,3,4] k=3 应为 false");
    }

    mt19937 rng(998244353);
    // 小数据：三份实现（状压dp / 剪枝暴搜 / k^n 暴力）全部对齐
    for (int iter = 0; iter < 500; iter++) {
        int n = 1 + (int)(rng() % 8);
        int k = 1 + (int)(rng() % 4);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = 1 + (int)(rng() % 6);
        }
        bool v1 = Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets1(a, k);
        vector<int> b = a;
        bool v2 = Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets2(b, k);
        bool v3 = bruteK(a, k);
        if (v1 != v3 || v2 != v3) {
            check(false, "partition 对拍失败 n=" + to_string(n) + " k=" + to_string(k) +
                             " v1=" + to_string(v1) + " v2=" + to_string(v2) + " brute=" + to_string(v3));
        } else {
            checks += 2;
        }
    }

    // 大 n（最多 16，LeetCode 上限）：状压dp 与剪枝暴搜互相校验
    for (int iter = 0; iter < 200; iter++) {
        int n = 9 + (int)(rng() % 8); // 9..16
        int k = 2 + (int)(rng() % 3);
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            a[i] = 1 + (int)(rng() % 10);
        }
        bool v1 = Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets1(a, k);
        vector<int> b = a;
        bool v2 = Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets2(b, k);
        if (v1 != v2) {
            check(false, "partition 大n交叉验证失败 n=" + to_string(n) + " k=" + to_string(k));
        } else {
            checks++;
        }
    }

    // 构造一定可解：k 个 target 各自随机切分
    for (int iter = 0; iter < 100; iter++) {
        int k = 1 + (int)(rng() % 4);
        int target = 5 + (int)(rng() % 10);
        vector<int> a;
        for (int g = 0; g < k; g++) {
            int remain = target;
            while (remain > 0) {
                int x = 1 + (int)(rng() % min(remain, 5));
                a.push_back(x);
                remain -= x;
            }
        }
        shuffle(a.begin(), a.end(), rng);
        check(Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets1(a, k) == true,
              "partition 构造可解用例应为 true");
    }

    // 边界：单元素 k=1
    {
        vector<int> a = {7};
        check(Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets1(a, 1) == true, "partition [7] k=1 应为 true");
        vector<int> b = {7};
        check(Code03_PartitionToKEqualSumSubsets::canPartitionKSubsets1(b, 2) == false, "partition [7] k=2 应为 false");
    }
}

// ============================================================
// 四、Code04_TSP1 / Code04_TSP2
// 暴力：枚举 1..n-1 的全排列，算出每条环路的代价取最小
// ============================================================
static int bruteTSP(vector<vector<int>>& g) {
    int n = (int)g.size();
    if (n == 1) {
        return g[0][0]; // 与 TSP1 的 f 基态保持一致
    }
    vector<int> p;
    for (int i = 1; i < n; i++) {
        p.push_back(i);
    }
    int best = INT_MAX;
    do {
        int cost = g[0][p[0]];
        for (int i = 0; i + 1 < (int)p.size(); i++) {
            cost += g[p[i]][p[i + 1]];
        }
        cost += g[p.back()][0];
        best = min(best, cost);
    } while (next_permutation(p.begin(), p.end()));
    return best;
}

static int runTSP1(vector<vector<int>>& g) {
    int n = (int)g.size();
    Code04_TSP1::n = n;
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            Code04_TSP1::graph[i][j] = g[i][j];
        }
    }
    Code04_TSP1::build();
    return Code04_TSP1::compute();
}

static int runTSP2(vector<vector<int>>& g) {
    int N = (int)g.size();
    int n = N - 1;
    Code04_TSP2::n = n;
    for (int i = 0; i < n; i++) {
        Code04_TSP2::start[i] = g[0][i + 1];
        Code04_TSP2::back[i] = g[i + 1][0];
        for (int j = 0; j < n; j++) {
            Code04_TSP2::graph[i][j] = g[i + 1][j + 1];
        }
    }
    Code04_TSP2::build();
    return Code04_TSP2::compute();
}

static vector<vector<int>> randGraph(int n, mt19937& rng, int hi) {
    vector<vector<int>> g(n, vector<int>(n, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            if (i != j) {
                g[i][j] = 1 + (int)(rng() % hi);
            }
        }
    }
    return g;
}

static void testTSP() {
    mt19937 rng(20261031);

    // n = 1 只有 TSP1 有定义（TSP2 原本就不支持 n = 1）
    {
        vector<vector<int>> g(1, vector<int>(1, 0));
        check(runTSP1(g) == 0, "TSP1 n=1 应为 0");
    }

    // n = 2..9：全排列暴力对拍，两版一起校验
    for (int n = 2; n <= 9; n++) {
        int rounds = (n <= 7) ? 40 : 6;
        for (int iter = 0; iter < rounds; iter++) {
            vector<vector<int>> g = randGraph(n, rng, 60);
            int exp = bruteTSP(g);
            int a = runTSP1(g);
            int b = runTSP2(g);
            if (a != exp || b != exp) {
                check(false, "TSP 对拍失败 n=" + to_string(n) + " TSP1=" + to_string(a) +
                                 " TSP2=" + to_string(b) + " brute=" + to_string(exp));
            } else {
                checks += 2;
            }
        }
    }

    // 最大数据边界 n = 20：两版必须一致，且等权图有解析解 n * c
    {
        vector<vector<int>> g = randGraph(20, rng, 1000);
        int a = runTSP1(g);
        int b = runTSP2(g);
        check(a == b, "TSP n=20 两版结果不一致 TSP1=" + to_string(a) + " TSP2=" + to_string(b));
        check(a > 0 && a < INT_MAX, "TSP n=20 结果应在合理范围内，实际=" + to_string(a));
    }
    {
        // 所有边权都等于 7 的 20 村图：任何哈密顿回路都恰好 20 条边 → 答案 140
        vector<vector<int>> g(20, vector<int>(20, 7));
        for (int i = 0; i < 20; i++) {
            g[i][i] = 0;
        }
        int a = runTSP1(g);
        int b = runTSP2(g);
        check(a == 140, "TSP n=20 等权图 TSP1 应为 140，实际=" + to_string(a));
        check(b == 140, "TSP n=20 等权图 TSP2 应为 140，实际=" + to_string(b));
    }
    {
        // 最小边界 n = 2 的极端值：1 和 1000
        vector<vector<int>> g(2, vector<int>(2, 0));
        g[0][1] = 1;
        g[1][0] = 1000;
        check(runTSP1(g) == 1001, "TSP n=2 (1,1000) 应为 1001");
        check(runTSP2(g) == 1001, "TSP n=2 (1,1000) TSP2 应为 1001");
        g[0][1] = 1000;
        g[1][0] = 1;
        check(runTSP1(g) == 1001, "TSP n=2 (1000,1) 应为 1001");
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    testCanIWin();
    cout << "CanIWin ................ done, checks = " << checks << "\n";
    testMatchsticks();
    cout << "MatchsticksToSquare .... done, checks = " << checks << "\n";
    testPartitionK();
    cout << "PartitionKEqualSum ..... done, checks = " << checks << "\n";
    testTSP();
    cout << "TSP1 / TSP2 ............ done, checks = " << checks << "\n";

    if (fails == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "FAILED: " << fails << " case(s)\n";
    return 1;
}