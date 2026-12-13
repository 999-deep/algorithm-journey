// ============================================================
// 第 055 集 tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests && ./tests
// 内容：3 个 cpp 的暴力对拍 + 题目最大数据边界检查
// ============================================================
#define NO_MAIN
#include "Code01_ShortestSubarrayWithSumAtLeastK.cpp"
#include "Code02_MaxValueOfEquation.cpp"
#include "Code03_MaximumNumberOfTasksYouCanAssign.cpp"

#include <random>

static mt19937 rng(55);
static int rnd(int l, int r) { return (int)(rng() % (unsigned)(r - l + 1)) + l; }

// ---------------- Code01 : 和至少为 K 的最短子数组 ----------------
static int brute01(const vector<int>& a, int k) {
    int n = (int)a.size();
    int best = INT_MAX;
    for (int i = 0; i < n; i++) {
        long long s = 0;
        for (int j = i; j < n; j++) {
            s += a[j];
            if (s >= k) {
                best = min(best, j - i + 1);
                break;  // 固定左端点，第一个达标的就是最短
            }
        }
    }
    return best == INT_MAX ? -1 : best;
}

static void test01() {
    // 小数据对拍：含负数、0、正数
    for (int tc = 0; tc < 2000; tc++) {
        int n = rnd(1, 9);
        vector<int> a(n);
        for (int i = 0; i < n; i++) a[i] = rnd(-10, 10);
        int k = rnd(1, 20);
        int want = brute01(a, k);
        vector<int> cp = a;
        int got = Code01_ShortestSubarrayWithSumAtLeastK::shortestSubarray(cp, k);
        if (got != want) {
            cout << "Code01 FAIL n=" << n << " k=" << k << " got=" << got
                 << " want=" << want << "\n";
            exit(1);
        }
    }
    // 全负数 / 全 0：一定无解
    {
        vector<int> a(50, -3);
        if (Code01_ShortestSubarrayWithSumAtLeastK::shortestSubarray(a, 1) != -1) {
            cout << "Code01 FAIL allneg\n"; exit(1);
        }
        vector<int> z(50, 0);
        if (Code01_ShortestSubarrayWithSumAtLeastK::shortestSubarray(z, 1) != -1) {
            cout << "Code01 FAIL allzero\n"; exit(1);
        }
    }
    // 边界 n = 100000：全 1，k = 100000 -> 100000；k = 1 -> 1
    {
        int n = 100000;
        vector<int> a(n, 1);
        if (Code01_ShortestSubarrayWithSumAtLeastK::shortestSubarray(a, n) != n) {
            cout << "Code01 FAIL big-n\n"; exit(1);
        }
        if (Code01_ShortestSubarrayWithSumAtLeastK::shortestSubarray(a, 1) != 1) {
            cout << "Code01 FAIL big-1\n"; exit(1);
        }
        // 前缀和溢出检查：全 100000，k = 1e9 -> 需要 10000 个
        vector<int> b(n, 100000);
        if (Code01_ShortestSubarrayWithSumAtLeastK::shortestSubarray(b, 1000000000) != 10000) {
            cout << "Code01 FAIL overflow\n"; exit(1);
        }
        // k 比总和还大 -> -1（总和 1e8，k 取 1e8 + 1）
        vector<int> c(1000, 100000);
        if (Code01_ShortestSubarrayWithSumAtLeastK::shortestSubarray(c, 100000000 + 1) != -1) {
            cout << "Code01 FAIL toolarge\n"; exit(1);
        }
    }
    cout << "Code01 ok\n";
}

// ---------------- Code02 : 满足不等式的最大值 ----------------
static int brute02(const vector<vector<int>>& p, int k) {
    int n = (int)p.size();
    int ans = INT_MIN;
    for (int i = 0; i < n; i++)
        for (int j = i + 1; j < n; j++)
            if (p[j][0] - p[i][0] <= k)
                ans = max(ans, p[i][1] + p[j][1] + p[j][0] - p[i][0]);
    return ans;
}

static void test02() {
    // 小数据对拍：x 严格升序
    for (int tc = 0; tc < 2000; tc++) {
        int n = rnd(2, 8);
        vector<vector<int>> p(n, vector<int>(2));
        int x = rnd(-10, 0);
        for (int i = 0; i < n; i++) {
            p[i][0] = x;
            p[i][1] = rnd(-10, 10);
            x += rnd(1, 4);  // 严格升序
        }
        int k = rnd(1, 12);
        int want = brute02(p, k);
        // 题目保证至少有一对满足距离 <= k；没有的话两边都看 INT_MIN 也行
        vector<vector<int>> cp = p;
        int got = Code02_MaxValueOfEquation::findMaxValueOfEquation(cp, k);
        if (got != want) {
            cout << "Code02 FAIL n=" << n << " k=" << k << " got=" << got
                 << " want=" << want << "\n";
            exit(1);
        }
    }
    // 边界：n = 100000，x 间隔 2，k = 100，与 multiset 滑窗独立实现交叉验证
    {
        int n = 100000, k = 100;
        vector<vector<int>> p(n, vector<int>(2));
        for (int i = 0; i < n; i++) {
            p[i][0] = i * 2;
            p[i][1] = rnd(-1000000, 1000000);
        }
        // 独立实现：窗口内维护 (y - x) 的最大值
        int want = INT_MIN;
        multiset<int> win;
        int left = 0;
        for (int j = 0; j < n; j++) {
            while (p[j][0] - p[left][0] > k) {
                win.erase(win.find(p[left][1] - p[left][0]));
                left++;
            }
            if (!win.empty()) {
                want = max(want, p[j][0] + p[j][1] + *win.rbegin());
            }
            win.insert(p[j][1] - p[j][0]);
        }
        vector<vector<int>> cp = p;
        int got = Code02_MaxValueOfEquation::findMaxValueOfEquation(cp, k);
        if (got != want) {
            cout << "Code02 FAIL big got=" << got << " want=" << want << "\n";
            exit(1);
        }
        // 极端值：y 取 ±1e8 级别，x 取到 1e8，不溢出 int
        vector<vector<int>> q = {{0, -100000000}, {1, -100000000}};
        if (Code02_MaxValueOfEquation::findMaxValueOfEquation(q, 1) != -199999999) {
            cout << "Code02 FAIL extreme\n"; exit(1);
        }
    }
    cout << "Code02 ok\n";
}

// ---------------- Code03 : 你可以安排的最多任务数目 ----------------
// 精确暴力：按工人逐个决策，用「任务位掩码」记录哪些任务已被做掉
struct Brute03 {
    static const int MAXS = 1 << 10;
    vector<int> tasks, workers;
    int pills, strength;
    int memo[11][MAXS][11];
    bool vis[11][MAXS][11];

    int dfs(int w, int mask, int left) {
        if (w == (int)workers.size()) return 0;
        if (vis[w][mask][left]) return memo[w][mask][left];
        vis[w][mask][left] = true;
        int best = dfs(w + 1, mask, left);  // 这个工人不干活
        for (int i = 0; i < (int)tasks.size(); i++) {
            if (mask >> i & 1) continue;
            if (workers[w] >= tasks[i]) {
                best = max(best, 1 + dfs(w + 1, mask | (1 << i), left));
            } else if (left > 0 && workers[w] + strength >= tasks[i]) {
                best = max(best, 1 + dfs(w + 1, mask | (1 << i), left - 1));
            }
        }
        return memo[w][mask][left] = best;
    }

    int solve(vector<int> ts, vector<int> ws, int p, int s) {
        tasks = ts;
        workers = ws;
        pills = p;
        strength = s;
        memset(vis, 0, sizeof(vis));
        return dfs(0, 0, p);
    }
};

static void test03() {
    for (int tc = 0; tc < 1500; tc++) {
        int tn = rnd(1, 7), wn = rnd(1, 7);
        vector<int> ts(tn), ws(wn);
        for (int i = 0; i < tn; i++) ts[i] = rnd(1, 12);
        for (int i = 0; i < wn; i++) ws[i] = rnd(1, 12);
        int pills = rnd(0, 3);
        int strength = rnd(1, 10);
        Brute03 b;
        int want = b.solve(ts, ws, pills, strength);
        vector<int> c1 = ts, c2 = ws;
        int got = Code03_MaximumNumberOfTasksYouCanAssign::maxTaskAssign(c1, c2, pills, strength);
        if (got != want) {
            cout << "Code03 FAIL got=" << got << " want=" << want << "\n  tasks:";
            for (int v : ts) cout << ' ' << v;
            cout << "\n  workers:";
            for (int v : ws) cout << ' ' << v;
            cout << "\n  pills=" << pills << " strength=" << strength << "\n";
            exit(1);
        }
    }
    // 边界 1：n = m = 50000，全一样的力量，pills = 0 -> 50000
    {
        int n = 50000;
        vector<int> ts(n, 5), ws(n, 10);
        if (Code03_MaximumNumberOfTasksYouCanAssign::maxTaskAssign(ts, ws, 0, 0) != n) {
            cout << "Code03 FAIL big-all\n"; exit(1);
        }
        // 边界 2：工人全 1，任务全 1000000000，pills = 50000，药效 1e9 -> 全都能做
        vector<int> t2(n, 1000000000), w2(n, 1);
        if (Code03_MaximumNumberOfTasksYouCanAssign::maxTaskAssign(t2, w2, n, 1000000000) != n) {
            cout << "Code03 FAIL big-pill\n"; exit(1);
        }
        // 边界 3：同样的数据但药不够 -> 0
        if (Code03_MaximumNumberOfTasksYouCanAssign::maxTaskAssign(t2, w2, 0, 1000000000) != 0) {
            cout << "Code03 FAIL big-nopill\n"; exit(1);
        }
        // 边界 4：任务数远多于工人数 -> 只能做工人数那么多
        vector<int> t3(50000, 1), w3(3, 1);
        if (Code03_MaximumNumberOfTasksYouCanAssign::maxTaskAssign(t3, w3, 5, 5) != 3) {
            cout << "Code03 FAIL fewer-workers\n"; exit(1);
        }
    }
    // 边界 5：worker 数远多于 task 数
    {
        vector<int> ts = {100};
        vector<int> ws(50000, 1);
        // 没人够力量，吃药也不行 -> 0
        if (Code03_MaximumNumberOfTasksYouCanAssign::maxTaskAssign(ts, ws, 0, 0) != 0) {
            cout << "Code03 FAIL fewer-tasks-0\n"; exit(1);
        }
        // 有人吃药就行 -> 1（答案受任务数限制）
        if (Code03_MaximumNumberOfTasksYouCanAssign::maxTaskAssign(ts, ws, 1, 99) != 1) {
            cout << "Code03 FAIL fewer-tasks-1\n"; exit(1);
        }
    }
    cout << "Code03 ok\n";
}

int main() {
    test01();
    test02();
    test03();
    cout << "all pass\n";
    return 0;
}