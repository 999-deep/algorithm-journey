// ============================================================
// 096【必备】博弈类问题必备内容详解-下  ·  对拍与边界测试（单独存放）
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 说明：本文件把 7 个题目文件都 include 进来（靠 NO_MAIN 屏蔽它们的 main），
//       每个实现只编译一次，测试只写一份。
// ============================================================
#define NO_MAIN
#include "Code01_BashGameSG.cpp"
#include "Code02_NimGameSG.cpp"
#include "Code03_TwoStonesBashGame.cpp"
#include "Code04_ThreeStonesPickFibonacci.cpp"
#include "Code05_EDGame1.cpp"
#include "Code05_EDGame2.cpp"
#include "Code06_SplitGame.cpp"

#include <map>
#include <random>
#include <sstream>

static mt19937 rng(20261211u);

// ============================================================
// 独立暴力实现（尽量和被测代码不同构，避免「自己验证自己」）
// ============================================================

// Code01：巴什博弈的朴素 DP，win[i] 表示「面对 i 颗石子的当前玩家能否赢」
// win[0] = false（没石子可拿，当前玩家输），win[i] = 存在 j∈[1,m] 使 !win[i-j]
static vector<char> bashBruteTable(int n, int m) {
    vector<char> win(n + 1, 0);
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m && j <= i; j++) {
            if (!win[i - j]) {
                win[i] = 1;
                break;
            }
        }
    }
    return win;
}

// Code02：尼姆博弈的朴素搜索（把堆排序后当状态，记忆化）
// 只要存在一步走到必败局面，当前局面必胜
static map<vector<int>, char> nimMemo;

static bool nimBrute(vector<int> piles) {
    sort(piles.begin(), piles.end());  // 状态规范化：同一堆集合只存一份
    bool allZero = true;
    for (int x : piles) {
        if (x > 0) {
            allZero = false;
            break;
        }
    }
    if (allZero) {
        return false;  // 无法行动，当前玩家输
    }
    auto it = nimMemo.find(piles);
    if (it != nimMemo.end()) {
        return it->second != 0;
    }
    bool res = false;
    for (int i = 0; i < (int)piles.size() && !res; i++) {
        for (int v = 0; v < piles[i] && !res; v++) {
            vector<int> nxt = piles;
            nxt[i] = v;
            sort(nxt.begin(), nxt.end());
            if (!nimBrute(nxt)) {
                res = true;
            }
        }
    }
    nimMemo[piles] = res ? 1 : 0;
    return res;
}

// Code03：两堆巴什博弈的朴素极小极大（无记忆化，只用于很小的 a、b）
static bool twoStonesBrute(int a, int b, int m) {
    if (a == 0 && b == 0) {
        return false;  // 没有石子可拿，当前玩家输
    }
    for (int pick = 1; pick <= m && pick <= a; pick++) {
        if (!twoStonesBrute(a - pick, b, m)) {
            return true;
        }
    }
    for (int pick = 1; pick <= m && pick <= b; pick++) {
        if (!twoStonesBrute(a, b - pick, m)) {
            return true;
        }
    }
    return false;
}

// Code04：三堆拿斐波那契数的朴素极小极大（无记忆化，只用于总和很小的局面）
static const int FIB[11] = { 1, 2, 3, 5, 8, 13, 21, 34, 55, 89, 144 };

static bool fibBrute(int a, int b, int c) {
    if (a + b + c == 0) {
        return false;
    }
    for (int i = 0; i < 11; i++) {
        int v = FIB[i];
        if (v <= a && !fibBrute(a - v, b, c)) return true;
        if (v <= b && !fibBrute(a, b - v, c)) return true;
        if (v <= c && !fibBrute(a, b, c - v)) return true;
    }
    return false;
}

// Code06：分裂游戏的朴素搜索（状态 = 各瓶糖豆数，尽量按题面规则直接模拟）
struct SplitBrute {
    int n;
    map<vector<int>, char> memo;

    bool win(const vector<int>& c) {
        bool canMove = false;
        for (int i = 1; i < n; i++) {
            if (c[i] > 0) {
                canMove = true;
                break;
            }
        }
        if (!canMove) {
            return false;  // 糖豆全在 0 号位（题面的 n-1 号瓶），无法行动
        }
        auto it = memo.find(c);
        if (it != memo.end()) {
            return it->second != 0;
        }
        bool res = false;
        for (int i = 1; i < n && !res; i++) {
            if (c[i] == 0) continue;
            for (int j = i - 1; j >= 0 && !res; j--) {
                for (int k = j; k >= 0 && !res; k--) {
                    vector<int> d = c;
                    d[i]--;
                    d[j]++;
                    d[k]++;
                    if (!win(d)) {
                        res = true;
                    }
                }
            }
        }
        memo[c] = res ? 1 : 0;
        return res;
    }

    // 返回 {第一步字符串, 方案数}，和 compute() 的输出格式一致
    string expect(const vector<int>& c) {
        if (!win(c)) {
            return "-1 -1 -1\n0";
        }
        int cnt = 0;
        int bi = -1, bj = -1, bk = -1;
        // 题面输出的是 (n-1-i, n-1-j, n-1-k)，所以「字典序最小」等价于
        // 在代码编号下按 i、j、k 的**降序**扫描，第一次命中的就是答案
        for (int i = n - 1; i >= 1; i--) {
            if (c[i] == 0) continue;
            for (int j = i - 1; j >= 0; j--) {
                for (int k = j; k >= 0; k--) {
                    vector<int> d = c;
                    d[i]--;
                    d[j]++;
                    d[k]++;
                    if (!win(d)) {
                        cnt++;
                        // 扫描顺序是 i、j、k 全递减，第一次命中的就是
                        // 换成题面编号后字典序最小的那个
                        if (bi == -1) {
                            bi = i; bj = j; bk = k;
                        }
                    }
                }
            }
        }
        return to_string(n - 1 - bi) + " " + to_string(n - 1 - bj) + " " +
               to_string(n - 1 - bk) + "\n" + to_string(cnt);
    }
};

// ============================================================
int main() {
    int fail = 0;

    // ---------- Code01 巴什博弈 ----------
    {
        int f = 0;
        // 1) bash1 vs bash2，小范围穷举
        for (int n = 0; n <= 80 && !f; n++) {
            for (int m = 0; m <= 80 && !f; m++) {
                string g1 = Code01_BashGameSG::bash1(n, m);
                string g2 = Code01_BashGameSG::bash2(n, m);
                if (g1 != g2) {
                    cout << "Code01 结论 vs SG FAIL n=" << n << " m=" << m
                         << " bash1=" << g1 << " bash2=" << g2 << "\n";
                    f++;
                }
            }
        }
        // 2) 再和一个独立的朴素 DP 对拍
        for (int m = 1; m <= 8 && !f; m++) {
            vector<char> bd = bashBruteTable(120, m);
            for (int n = 0; n <= 120 && !f; n++) {
                string e = bd[n] ? "先手" : "后手";
                if (Code01_BashGameSG::bash1(n, m) != e ||
                    Code01_BashGameSG::bash2(n, m) != e) {
                    cout << "Code01 朴素DP FAIL n=" << n << " m=" << m
                         << " expect=" << e << "\n";
                    f++;
                }
            }
        }
        // 3) 随机 + 边界
        for (int t = 0; t < 2000 && !f; t++) {
            int n = (int)(rng() % 301);
            int m = (int)(rng() % 301);
            if (Code01_BashGameSG::bash1(n, m) != Code01_BashGameSG::bash2(n, m)) {
                cout << "Code01 随机 FAIL n=" << n << " m=" << m << "\n";
                f++;
            }
        }
        // 原版数据上限 V=1000 附近
        if (Code01_BashGameSG::bash1(999, 999) != Code01_BashGameSG::bash2(999, 999)) {
            cout << "Code01 边界 999,999 FAIL\n";
            f++;
        }
        if (Code01_BashGameSG::bash1(0, 0) != "后手" ||
            Code01_BashGameSG::bash2(0, 0) != "后手") {
            cout << "Code01 边界 0,0 FAIL\n";
            f++;
        }
        // m=1 时先手赢当且仅当 n 是奇数
        for (int n = 0; n <= 999 && !f; n += 7) {
            string e = (n % 2 == 1) ? "先手" : "后手";
            if (Code01_BashGameSG::bash1(n, 1) != e) {
                cout << "Code01 m=1 FAIL n=" << n << "\n";
                f++;
            }
        }
        if (f) fail += f; else cout << "Code01 BashGameSG OK（0..80 穷举 + 朴素DP + 999 边界）\n";
    }

    // ---------- Code02 尼姆博弈 ----------
    {
        int f = 0;
        // 1) nim1 vs nim2
        for (int t = 0; t < 2000 && !f; t++) {
            int n = (int)(rng() % 30) + 1;
            vector<int> arr(n);
            for (int i = 0; i < n; i++) arr[i] = (int)(rng() % 1000);
            if (Code02_NimGameSG::nim1(arr) != Code02_NimGameSG::nim2(arr)) {
                cout << "Code02 nim1 vs nim2 FAIL t=" << t << "\n";
                f++;
            }
        }
        // 2) 和独立朴素搜索对拍：1~3 堆，每堆 0~5
        for (int n = 1; n <= 3 && !f; n++) {
            vector<int> arr(n, 0);
            while (!f) {
                string e = nimBrute(arr) ? "先手" : "后手";
                if (Code02_NimGameSG::nim1(arr) != e ||
                    Code02_NimGameSG::nim2(arr) != e) {
                    cout << "Code02 朴素搜索 FAIL arr=";
                    for (int x : arr) cout << x << " ";
                    cout << " expect=" << e << "\n";
                    f++;
                }
                int pos = 0;
                while (pos < n && ++arr[pos] > 5) {
                    arr[pos] = 0;
                    pos++;
                }
                if (pos == n) break;
            }
        }
        // 3) 边界：全 0、单堆
        {
            vector<int> z(50, 0);
            if (Code02_NimGameSG::nim1(z) != "后手" || Code02_NimGameSG::nim2(z) != "后手") {
                cout << "Code02 全0 FAIL\n";
                f++;
            }
            vector<int> one = {0, 0, 7, 0};
            if (Code02_NimGameSG::nim1(one) != "先手" || Code02_NimGameSG::nim2(one) != "先手") {
                cout << "Code02 单堆 FAIL\n";
                f++;
            }
            // 两堆相等必为后手（SG 定理的直接推论）
            vector<int> eq = {123, 123};
            if (Code02_NimGameSG::nim1(eq) != "后手" || Code02_NimGameSG::nim2(eq) != "后手") {
                cout << "Code02 两堆相等 FAIL\n";
                f++;
            }
            // 大边界：原版 N=200 堆、每堆 <1000
            vector<int> big(200);
            for (int i = 0; i < 200; i++) big[i] = (int)(rng() % 1000);
            if (Code02_NimGameSG::nim1(big) != Code02_NimGameSG::nim2(big)) {
                cout << "Code02 200堆 FAIL\n";
                f++;
            }
        }
        if (f) fail += f; else cout << "Code02 NimGameSG OK（2000 随机 + 1~3 堆全枚举 + 全0/单堆/两堆相等）\n";
    }

    // ---------- Code03 两堆巴什博弈 ----------
    {
        int f = 0;
        // 1) 三版本全量对拍：a、b ∈ [0,100]，m ∈ [1,100]
        for (int a = 0; a < Code03_TwoStonesBashGame::MAXN && !f; a++) {
            for (int b = 0; b < Code03_TwoStonesBashGame::MAXN && !f; b++) {
                for (int m = 1; m < Code03_TwoStonesBashGame::MAXN && !f; m++) {
                    string g1 = Code03_TwoStonesBashGame::win1(a, b, m);
                    string g2 = Code03_TwoStonesBashGame::win2(a, b, m);
                    string g3 = Code03_TwoStonesBashGame::win3(a, b, m);
                    if (g1 != g2 || g1 != g3) {
                        cout << "Code03 FAIL a=" << a << " b=" << b << " m=" << m
                             << " win1=" << g1 << " win2=" << g2 << " win3=" << g3 << "\n";
                        f++;
                    }
                }
            }
        }
        // 2) 和朴素极小极大（无记忆化）对拍，小范围
        for (int a = 0; a <= 14 && !f; a++) {
            for (int b = 0; b <= 14 && !f; b++) {
                for (int m = 1; m <= 6 && !f; m++) {
                    string e = twoStonesBrute(a, b, m) ? "先手" : "后手";
                    if (Code03_TwoStonesBashGame::win3(a, b, m) != e ||
                        Code03_TwoStonesBashGame::win1(a, b, m) != e) {
                        cout << "Code03 朴素博弈 FAIL a=" << a << " b=" << b
                             << " m=" << m << " expect=" << e << "\n";
                        f++;
                    }
                }
            }
        }
        // 3) 极端 m：m >= max(a,b) 时只要 a != b 就先手
        {
            if (Code03_TwoStonesBashGame::win1(3, 5, 100) != "先手" ||
                Code03_TwoStonesBashGame::win2(3, 5, 100) != "先手" ||
                Code03_TwoStonesBashGame::win3(3, 5, 100) != "先手") {
                cout << "Code03 大 m FAIL\n";
                f++;
            }
            if (Code03_TwoStonesBashGame::win1(7, 7, 3) != "后手" ||
                Code03_TwoStonesBashGame::win3(7, 7, 3) != "后手") {
                cout << "Code03 a==b FAIL\n";
                f++;
            }
        }
        if (f) fail += f; else cout << "Code03 TwoStonesBashGame OK（101x101x100 三版本全量 + 小范围朴素博弈）\n";
    }

    // ---------- Code04 三堆拿斐波那契数 ----------
    {
        int f = 0;
        Code04_ThreeStonesPickFibonacci::build();
        // sg 表自检：sg[0]=0；sg 值不超过可行动方案数（很小的数）
        if (Code04_ThreeStonesPickFibonacci::sg[0] != 0) {
            cout << "Code04 sg[0] FAIL\n";
            f++;
        }
        for (int i = 1; i < Code04_ThreeStonesPickFibonacci::MAXN && !f; i++) {
            if (Code04_ThreeStonesPickFibonacci::sg[i] < 0 ||
                Code04_ThreeStonesPickFibonacci::sg[i] > 40) {
                cout << "Code04 sg 值异常 i=" << i
                     << " sg=" << Code04_ThreeStonesPickFibonacci::sg[i] << "\n";
                f++;
            }
        }
        // 1) 小范围全量：win1（极小极大 DP）vs win2（SG 定理）
        for (int a = 0; a <= 60 && !f; a++) {
            for (int b = 0; b <= 60 && !f; b++) {
                for (int c = 0; c <= 60 && !f; c++) {
                    string g1 = Code04_ThreeStonesPickFibonacci::win1(a, b, c);
                    string g2 = Code04_ThreeStonesPickFibonacci::win2(a, b, c);
                    if (g1 != g2) {
                        cout << "Code04 FAIL a=" << a << " b=" << b << " c=" << c
                             << " win1=" << g1 << " win2=" << g2 << "\n";
                        f++;
                    }
                }
            }
        }
        // 2) 和独立朴素搜索对拍：总和 <= 12
        for (int a = 0; a <= 12 && !f; a++) {
            for (int b = 0; b + a <= 12 && !f; b++) {
                for (int c = 0; a + b + c <= 12 && !f; c++) {
                    string e = fibBrute(a, b, c) ? "先手" : "后手";
                    if (Code04_ThreeStonesPickFibonacci::win2(a, b, c) != e) {
                        cout << "Code04 朴素搜索 FAIL " << a << " " << b << " " << c
                             << " expect=" << e << "\n";
                        f++;
                    }
                }
            }
        }
        // 3) 大边界随机：0..200 全范围
        for (int t = 0; t < 3000 && !f; t++) {
            int a = (int)(rng() % 201), b = (int)(rng() % 201), c = (int)(rng() % 201);
            if (Code04_ThreeStonesPickFibonacci::win1(a, b, c) !=
                Code04_ThreeStonesPickFibonacci::win2(a, b, c)) {
                cout << "Code04 随机 FAIL " << a << " " << b << " " << c << "\n";
                f++;
            }
        }
        // 4) 边界值
        {
            if (Code04_ThreeStonesPickFibonacci::win2(0, 0, 0) != "后手") {
                cout << "Code04 0,0,0 FAIL\n";
                f++;
            }
            if (Code04_ThreeStonesPickFibonacci::win1(200, 200, 200) !=
                Code04_ThreeStonesPickFibonacci::win2(200, 200, 200)) {
                cout << "Code04 200,200,200 FAIL\n";
                f++;
            }
            // 144 是 f 里最大的数，一堆正好 144 颗：一步拿光，先手必赢
            if (Code04_ThreeStonesPickFibonacci::win2(144, 0, 0) != "先手") {
                cout << "Code04 144 FAIL\n";
                f++;
            }
            if (Code04_ThreeStonesPickFibonacci::win2(0, 0, 1) != "先手") {
                cout << "Code04 0,0,1 FAIL\n";
                f++;
            }
        }
        if (f) fail += f; else cout << "Code04 ThreeStonesPickFibonacci OK（61^3 全量 + 总和<=12 朴素搜索 + 200 边界）\n";
    }

    // ---------- Code05-1 两堆石子 SG（E&D 打表） ----------
    {
        int f = 0;
        Code05_EDGame1::build();
        // 1) 全量：sg(a,b) == lowZero((a-1)|(b-1))，1..300
        for (int a = 1; a <= 300 && !f; a++) {
            for (int b = 1; b <= 300 && !f; b++) {
                int g1 = Code05_EDGame1::sg(a, b);
                int g2 = Code05_EDGame1::lowZero((a - 1) | (b - 1));
                if (g1 != g2) {
                    cout << "Code05_1 FAIL a=" << a << " b=" << b
                         << " sg=" << g1 << " lowZero=" << g2 << "\n";
                    f++;
                }
            }
        }
        // 2) sg 的定义自检：终局 sg(1,1)=0；sg 值只和局面有关，与顺序无关
        if (Code05_EDGame1::sg(1, 1) != 0) {
            cout << "Code05_1 sg(1,1) FAIL\n";
            f++;
        }
        for (int t = 0; t < 5000 && !f; t++) {
            int a = (int)(rng() % 1000) + 1;
            int b = (int)(rng() % 1000) + 1;
            if (Code05_EDGame1::sg(a, b) != Code05_EDGame1::sg(b, a)) {
                cout << "Code05_1 对称性 FAIL a=" << a << " b=" << b << "\n";
                f++;
            }
            if (Code05_EDGame1::sg(a, b) != Code05_EDGame1::lowZero((a - 1) | (b - 1))) {
                cout << "Code05_1 随机 FAIL a=" << a << " b=" << b << "\n";
                f++;
            }
        }
        // 3) 边界：1..1000 全范围两端
        if (Code05_EDGame1::sg(1000, 1000) != Code05_EDGame1::lowZero(999 | 999)) {
            cout << "Code05_1 1000,1000 FAIL\n";
            f++;
        }
        if (Code05_EDGame1::sg(1, 1000) != Code05_EDGame1::lowZero(0 | 999)) {
            cout << "Code05_1 1,1000 FAIL\n";
            f++;
        }
        if (f) fail += f; else cout << "Code05_1 EDGame1 OK（1..300 全量 + 5000 随机 + 1000 边界）\n";
    }

    // ---------- Code05-2 E&D 游戏（洛谷 P2148） ----------
    {
        int f = 0;
        // 1) 端到端：把数据喂给 solve(istream&, ostream&)，核对整段输出
        {
            // 3 组：第 1 组两堆 1 1（必败）；第 2 组两堆 2 3；第 3 组四堆 1 1 2 2
            string inStr = "3\n2\n1 1\n2\n2 3\n4\n1 1 2 2\n";
            istringstream in(inStr);
            ostringstream out;
            Code05_EDGame2::solve(in, out);
            string got = out.str();
            // 期望值用 Code05_EDGame1 的 sg 独立算一遍
            int g1 = Code05_EDGame1::sg(1, 1);
            int g2 = Code05_EDGame1::sg(2, 3);
            int g3 = Code05_EDGame1::sg(1, 1) ^ Code05_EDGame1::sg(2, 2);
            string expect;
            expect += (g1 != 0 ? "YES" : "NO");
            expect += "\n";
            expect += (g2 != 0 ? "YES" : "NO");
            expect += "\n";
            expect += (g3 != 0 ? "YES" : "NO");
            expect += "\n";
            if (got != expect) {
                cout << "Code05_2 端到端 FAIL got=[" << got << "] expect=[" << expect << "]\n";
                f++;
            }
            // 第 1 组必败、第 2 组必胜，单独确认一遍，避免期望值本身算错
            if (g1 != 0 || g2 == 0) {
                cout << "Code05_2 期望值前提 FAIL g1=" << g1 << " g2=" << g2 << "\n";
                f++;
            }
        }
        // 2) 随机多组对拍：输出必须和「逐组 sg 异或」一致
        for (int t = 0; t < 300 && !f; t++) {
            int groups = (int)(rng() % 5) + 1;
            int n = groups * 2;
            string inStr = "1\n" + to_string(n) + "\n";
            int eor = 0;
            vector<pair<int, int>> ps;
            for (int i = 0; i < groups; i++) {
                int a = (int)(rng() % 1000) + 1;
                int b = (int)(rng() % 1000) + 1;
                ps.push_back({a, b});
                inStr += to_string(a) + " " + to_string(b) + "\n";
                eor ^= Code05_EDGame1::sg(a, b);
            }
            istringstream in(inStr);
            ostringstream out;
            Code05_EDGame2::solve(in, out);
            string e = (eor != 0 ? "YES\n" : "NO\n");
            if (out.str() != e) {
                cout << "Code05_2 随机 FAIL t=" << t << " got=[" << out.str()
                     << "] expect=[" << e << "]\n";
                f++;
            }
        }
        // 3) 大数值边界：洛谷数据里石子数可达 1e9 量级，lowZero 不能溢出
        {
            string inStr = "2\n2\n1000000000 1000000000\n2\n1000000000 999999999\n";
            istringstream in(inStr);
            ostringstream out;
            Code05_EDGame2::solve(in, out);
            int g1 = Code05_EDGame2::lowZero((1000000000 - 1) | (1000000000 - 1));
            int g2 = Code05_EDGame2::lowZero((1000000000 - 1) | (999999999 - 1));
            string e;
            e += (g1 != 0 ? "YES" : "NO");
            e += "\n";
            e += (g2 != 0 ? "YES" : "NO");
            e += "\n";
            if (out.str() != e) {
                cout << "Code05_2 1e9 FAIL got=[" << out.str() << "] expect=[" << e << "]\n";
                f++;
            }
        }
        if (f) fail += f; else cout << "Code05_2 EDGame2 OK（端到端 + 300 随机多组 + 1e9 边界）\n";
    }

    // ---------- Code06 分裂游戏（洛谷 P3185） ----------
    {
        int f = 0;
        Code06_SplitGame::build();
        // 1) 小规模全枚举：n = 1..4，每瓶 0..2 颗，和朴素搜索对拍
        for (int n = 1; n <= 4 && !f; n++) {
            vector<int> c(n, 0);
            while (!f) {
                SplitBrute brute;
                brute.n = n;
                string e = brute.expect(c);

                fill(Code06_SplitGame::nums, Code06_SplitGame::nums + Code06_SplitGame::MAXN, 0);
                for (int i = 0; i < n; i++) {
                    Code06_SplitGame::nums[i] = c[i];
                }
                Code06_SplitGame::n = n;
                string g = Code06_SplitGame::compute();
                if (g != e) {
                    cout << "Code06 FAIL n=" << n << " c=[";
                    for (int x : c) cout << x << " ";
                    cout << "] got=[" << g << "] expect=[" << e << "]\n";
                    f++;
                }
                int pos = 0;
                while (pos < n && ++c[pos] > 2) {
                    c[pos] = 0;
                    pos++;
                }
                if (pos == n) break;
            }
        }
        // 2) n = 5 随机小规模，仍然对拍朴素搜索
        for (int t = 0; t < 40 && !f; t++) {
            int n = 5;
            vector<int> c(n);
            for (int i = 0; i < n; i++) c[i] = (int)(rng() % 3);
            c[n - 1] = (int)(rng() % 2);
            SplitBrute brute;
            brute.n = n;
            string e = brute.expect(c);

            fill(Code06_SplitGame::nums, Code06_SplitGame::nums + Code06_SplitGame::MAXN, 0);
            for (int i = 0; i < n; i++) Code06_SplitGame::nums[i] = c[i];
            Code06_SplitGame::n = n;
            string g = Code06_SplitGame::compute();
            if (g != e) {
                cout << "Code06 n=5 FAIL c=[";
                for (int x : c) cout << x << " ";
                cout << "] got=[" << g << "] expect=[" << e << "]\n";
                f++;
            }
        }
        // 3) 边界：只有 0 号位有糖豆（题面里全在 n-1 号瓶）→ 必败
        {
            fill(Code06_SplitGame::nums, Code06_SplitGame::nums + Code06_SplitGame::MAXN, 0);
            Code06_SplitGame::n = 21;
            Code06_SplitGame::nums[0] = 100;
            if (Code06_SplitGame::compute() != "-1 -1 -1\n0") {
                cout << "Code06 全死局面 FAIL\n";
                f++;
            }
            // 0 号位固定 sg=0，所以奇偶不影响结论
            Code06_SplitGame::nums[0] = 99;
            if (Code06_SplitGame::compute() != "-1 -1 -1\n0") {
                cout << "Code06 全死局面(奇数) FAIL\n";
                f++;
            }
        }
        // 4) 最大规模 n=21、每瓶最多 100 颗：只检查输出格式和必胜/必败自洽
        {
            for (int t = 0; t < 200 && !f; t++) {
                fill(Code06_SplitGame::nums, Code06_SplitGame::nums + Code06_SplitGame::MAXN, 0);
                int n = 21;
                for (int i = 0; i < n; i++) Code06_SplitGame::nums[i] = (int)(rng() % 101);
                Code06_SplitGame::n = n;
                string g = Code06_SplitGame::compute();
                // 必败时必须是 "-1 -1 -1\n0"；必胜时第一行三个数在 [0,20] 内且 i<j<k 升序
                size_t nl = g.find('\n');
                if (nl == string::npos) {
                    cout << "Code06 输出缺换行 FAIL\n";
                    f++;
                    break;
                }
                string first = g.substr(0, nl);
                string cntStr = g.substr(nl + 1);
                if (first == "-1 -1 -1") {
                    if (cntStr != "0") {
                        cout << "Code06 必败但方案数非0 FAIL\n";
                        f++;
                    }
                } else {
                    istringstream ss(first);
                    int x, y, z;
                    ss >> x >> y >> z;
                    // 题面要求 i < j <= k，换成 0 基编号就是 x < y && y <= z
                    if (!(0 <= x && x < y && y <= z && z < n)) {
                        cout << "Code06 必胜第一步格式 FAIL got=" << first << "\n";
                        f++;
                    }
                    if (cntStr == "0" || cntStr.empty()) {
                        cout << "Code06 必胜但方案数为0 FAIL\n";
                        f++;
                    }
                }
            }
        }
        if (f) fail += f; else cout << "Code06 SplitGame OK（n<=4 全枚举 + n=5 随机 + n=21 边界）\n";
    }

    if (fail) {
        cout << "FAILED: " << fail << "\n";
        return 1;
    }
    cout << "all pass" << "\n";
    return 0;
}