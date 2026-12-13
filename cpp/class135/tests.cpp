// ============================================================
// 第 135 集 测试：高斯消元解同余方程组（Code01 / Code02 / ShowDetails）
//   1) ShowDetails 的四个课堂例子：唯一解 / 矛盾 / 多解 / 主元受自由元影响
//   2) Code01 Gambler Bo：随机小网格（3^s 全枚举对拍）+ 30*30 最大边界
//   3) Code02 Widget Factory：随机小方程组（7^n 全枚举对拍）+ addRecord 建行
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_GamblerBo.cpp"
#include "Code02_WidgetFactory.cpp"
#include "ShowDetails.cpp"

static std::mt19937 rng(20261211u);

static int rndInt(int lo, int hi) {
    std::uniform_int_distribution<int> d(lo, hi);
    return d(rng);
}

static int checks = 0;

static void check(bool ok, const std::string& what) {
    checks++;
    if (!ok) {
        cout << "FAIL: " << what << "\n";
        exit(1);
    }
}

// ---------------- 暴力：枚举 mod p 下的全部解 ----------------
struct BruteRes {
    long long count = 0;
    vector<vector<int>> sols;   // 最多存 3000 个
};

static BruteRes bruteSolve(const vector<vector<int>>& A, const vector<int>& b, int p) {
    BruteRes res;
    int m = (int) A.size();
    int n = m ? (int) A[0].size() : 0;
    vector<int> x(n, 0);
    while (true) {
        bool ok = true;
        for (int i = 0; i < m && ok; i++) {
            int s = 0;
            for (int j = 0; j < n; j++) {
                s = (s + A[i][j] * x[j]) % p;
            }
            if (s != ((b[i] % p) + p) % p) {
                ok = false;
            }
        }
        if (ok) {
            res.count++;
            if (res.sols.size() < 3000) {
                res.sols.push_back(x);
            }
        }
        int k = 0;
        while (k < n && ++x[k] == p) {
            x[k] = 0;
            k++;
        }
        if (k == n) {
            break;
        }
    }
    return res;
}

// 第 i 个变量在全部解里是否取值固定
static bool valueFixed(const BruteRes& br, int i) {
    for (size_t k = 1; k < br.sols.size(); k++) {
        if (br.sols[k][i] != br.sols[0][i]) {
            return false;
        }
    }
    return true;
}

// ================= 1. ShowDetails 的四个课堂例子 =================
static void clearShow() {
    for (int i = 1; i <= 10; i++) {
        for (int j = 1; j <= 11; j++) {
            ShowDetails::mat[i][j] = 0;
        }
    }
}

static void loadShow(const vector<vector<int>>& A, const vector<int>& b) {
    clearShow();
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            ShowDetails::mat[i + 1][j + 1] = A[i][j];
        }
        ShowDetails::mat[i + 1][4] = b[i];
    }
}

// 校验：消元后，所有「不受自由元影响的主元」都被解出来了
static void checkDet(int (*mat)[101], const BruteRes& br, int n, const string& tag) {
    for (int i = 0; i < n; i++) {
        bool influenced = false;
        for (int j = i + 1; j < n; j++) {
            if (mat[i + 1][j + 1] != 0) {
                influenced = true;
            }
        }
        if (mat[i + 1][i + 1] != 0 && !influenced) {
            check(mat[i + 1][n + 1] == br.sols[0][i], tag + " 主元值不对");
        }
    }
}

static void testShowDetails() {
    using T = ShowDetails;
    T::initInv();

    // 例 1：唯一解
    {
        vector<vector<int>> A = { {4, 2, 4}, {2, 5, 2}, {6, 3, 4} };
        vector<int> b = { 3, 2, 5 };
        BruteRes br = bruteSolve(A, b, 7);
        check(br.count == 1, "ShowDetails 例1 应当唯一解");
        loadShow(A, b);
        T::gauss(3);
        vector<int> X(3);
        for (int i = 0; i < 3; i++) {
            X[i] = T::mat[i + 1][4];
        }
        check(X == br.sols[0], "ShowDetails 例1 解的值不对");
        // 主元被归一成 1
        for (int i = 0; i < 3; i++) {
            check(T::mat[i + 1][i + 1] == 1, "ShowDetails 例1 主元未归一");
        }
        cout << "ShowDetails 例1（唯一解）x = " << X[0] << " " << X[1] << " " << X[2] << "\n";
    }

    // 例 2：矛盾
    {
        vector<vector<int>> A = { {1, 2, 3}, {2, 4, 6}, {0, 3, 4} };
        vector<int> b = { 2, 5, 2 };
        BruteRes br = bruteSolve(A, b, 7);
        check(br.count == 0, "ShowDetails 例2 应当无解");
        loadShow(A, b);
        T::gauss(3);
        bool contradiction = false;
        for (int i = 1; i <= 3; i++) {
            if (T::mat[i][i] == 0 && T::mat[i][4] != 0) {
                contradiction = true;
            }
        }
        check(contradiction, "ShowDetails 例2 应当在矩阵里留下矛盾行");
        cout << "ShowDetails 例2（矛盾）消元后留下矛盾行：ok\n";
    }

    // 例 3：多解
    {
        vector<vector<int>> A = { {1, 2, 3}, {2, 4, 6}, {0, 3, 4} };
        vector<int> b = { 2, 4, 2 };
        BruteRes br = bruteSolve(A, b, 7);
        check(br.count > 1, "ShowDetails 例3 应当多解");
        loadShow(A, b);
        T::gauss(3);
        checkDet(T::mat, br, 3, "例3");
        cout << "ShowDetails 例3（多解）解个数 = " << br.count << "，主元关系：ok\n";
    }

    // 例 4：主元 x1 可定，x2 受自由元 x3 影响
    {
        vector<vector<int>> A = { {1, 1, 1}, {2, 1, 1}, {0, 3, 3} };
        vector<int> b = { 3, 5, 3 };
        BruteRes br = bruteSolve(A, b, 7);
        check(br.count > 1, "ShowDetails 例4 应当多解");
        loadShow(A, b);
        T::gauss(3);
        checkDet(T::mat, br, 3, "例4");
        // x1 没有自由元系数，值直接确定
        check(T::mat[1][2] == 0 && T::mat[1][3] == 0, "ShowDetails 例4 x1 不应受自由元影响");
        check(T::mat[1][4] == br.sols[0][0], "ShowDetails 例4 x1 的值不对");
        check(valueFixed(br, 0), "ShowDetails 例4 x1 应当取值固定");
        // x2 受 x3 影响：第 2 行在 3 列上还有系数
        check(T::mat[2][3] != 0, "ShowDetails 例4 x2 应当保留对自由元 x3 的系数");
        check(!valueFixed(br, 1), "ShowDetails 例4 x2 不应取值固定");
        cout << "ShowDetails 例4（主元受自由元影响）6*x2+6*x3=6 的关系保留：ok\n";
    }
}

// ================= 2. Code01 Gambler Bo =================
static void testGamblerBo() {
    using T = Code01_GamblerBo;
    T::initInv();

    int grids[][2] = { {1, 1}, {2, 2}, {2, 3}, {3, 3} };
    for (auto& g : grids) {
        for (int rep = 0; rep < 3; rep++) {
            int n = g[0], m = g[1];
            T::n = n;
            T::m = m;
            T::s = n * m;
            T::prepare();
            int s = T::s;
            vector<vector<int>> A(s, vector<int>(s));
            for (int i = 1; i <= s; i++) {
                for (int j = 1; j <= s; j++) {
                    A[i - 1][j - 1] = T::mat[i][j];
                }
            }
            // 随机造一组解，反推 b，保证一定有解
            vector<int> x0(s);
            for (int i = 0; i < s; i++) {
                x0[i] = rndInt(0, 2);
            }
            vector<int> b(s, 0);
            for (int i = 0; i < s; i++) {
                int acc = 0;
                for (int j = 0; j < s; j++) {
                    acc += A[i][j] * x0[j];
                }
                b[i] = acc % 3;
                T::mat[i + 1][s + 1] = b[i];
            }
            T::gauss(s);
            vector<int> X(s);
            for (int i = 0; i < s; i++) {
                X[i] = T::mat[i + 1][s + 1];
            }
            // 解必须真的满足原方程组
            for (int i = 0; i < s; i++) {
                int acc = 0;
                for (int j = 0; j < s; j++) {
                    acc += A[i][j] * X[j];
                }
                check(acc % 3 == b[i], "GamblerBo 得到的解不满足方程");
            }
            // 暴力枚举，确认解存在且返回值确实是一组解
            BruteRes br = bruteSolve(A, b, 3);
            check(br.count >= 1, "GamblerBo 构造的题面应当有解");
            bool found = false;
            for (auto& sol : br.sols) {
                if (sol == X) {
                    found = true;
                }
            }
            check(found, "GamblerBo 的解不在暴力枚举的解集里");
        }
    }
    cout << "GamblerBo 随机小网格（1*1 / 2*2 / 2*3 / 3*3，各 3 组）全枚举对拍：ok\n";

    // 最大边界 30*30
    {
        int n = 30, m = 30;
        T::n = n;
        T::m = m;
        T::s = n * m;
        T::prepare();
        int s = T::s;
        vector<vector<int>> A(s, vector<int>(s));
        for (int i = 1; i <= s; i++) {
            for (int j = 1; j <= s; j++) {
                A[i - 1][j - 1] = T::mat[i][j];
            }
        }
        vector<int> x0(s);
        for (int i = 0; i < s; i++) {
            x0[i] = rndInt(0, 2);
        }
        vector<int> b(s, 0);
        for (int i = 0; i < s; i++) {
            int acc = 0;
            for (int j = 0; j < s; j++) {
                acc = (acc + A[i][j] * x0[j]) % 3;
            }
            b[i] = acc;
            T::mat[i + 1][s + 1] = b[i];
        }
        T::gauss(s);
        for (int i = 0; i < s; i++) {
            int acc = 0;
            for (int j = 0; j < s; j++) {
                acc = (acc + A[i][j] * T::mat[j + 1][s + 1]) % 3;
            }
            check(acc == b[i], "GamblerBo 30*30 得到的解不满足方程");
        }
        cout << "GamblerBo 30*30 最大边界（900 元方程组）：ok\n";
    }
}

// ================= 3. Code02 Widget Factory =================
static void testWidgetFactoryMatrix() {
    using T = Code02_WidgetFactory;
    T::initInv();

    for (int rep = 0; rep < 300; rep++) {
        int n = rndInt(1, 4);
        int m = rndInt(1, 4);
        int s = max(n, m);
        T::n = n;
        T::m = m;
        T::s = s;
        T::prepare();
        vector<vector<int>> A(m, vector<int>(n));
        vector<int> b(m);
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                A[i][j] = rndInt(0, 6);
                T::mat[i + 1][j + 1] = A[i][j];
            }
            b[i] = rndInt(0, 6);
            T::mat[i + 1][s + 1] = b[i];
        }
        T::gauss(s);
        int sign = T::classify();
        BruteRes br = bruteSolve(A, b, 7);
        int expect = br.count == 0 ? -1 : (br.count == 1 ? 1 : 0);
        if (sign != expect) {
            cout << "case: n=" << n << " m=" << m << " sign=" << sign << " brute=" << br.count << "\n";
        }
        check(sign == expect, "WidgetFactory 判定与暴力不一致");
        if (sign == 1) {
            // 唯一解：输出值（映射回 3..9）必须等于唯一解
            for (int i = 0; i < n; i++) {
                int v = T::mat[i + 1][s + 1];
                if (v < 3) {
                    v += 7;
                }
                int want = br.sols[0][i];
                if (want < 3) {
                    want += 7;
                }
                check(v == want, "WidgetFactory 唯一解的值不对");
            }
        }
    }
    cout << "WidgetFactory 300 组随机方程组（7^n 全枚举对拍）：ok\n";

    // addRecord：按天的记录建行，左端是工具编号的计数，右端是跨过的天数
    for (int rep = 0; rep < 100; rep++) {
        int n = rndInt(1, 4);
        int m = rndInt(1, 5);
        int s = max(n, m);
        T::n = n;
        T::m = m;
        T::s = s;
        T::prepare();
        vector<vector<int>> A(m, vector<int>(n, 0));
        vector<int> b(m, 0);
        vector<int> tools;
        for (int i = 0; i < m; i++) {
            int k = rndInt(1, 3);
            int st = rndInt(0, 6);
            int et = (st + rndInt(0, 8)) % 7;
            tools.clear();
            for (int j = 0; j < k; j++) {
                int tool = rndInt(1, n);
                tools.push_back(tool);
                A[i][tool - 1]++;
            }
            for (int j = 0; j < n; j++) {
                A[i][j] %= 7;
            }
            b[i] = ((et - st + 1) % 7 + 7) % 7;
            T::addRecord(i + 1, k, tools.data(), st, et);
        }
        for (int i = 0; i < m; i++) {
            for (int j = 0; j < n; j++) {
                check(T::mat[i + 1][j + 1] == A[i][j], "addRecord 左端系数不对");
            }
            check(T::mat[i + 1][s + 1] == b[i], "addRecord 右端常数不对");
        }
        T::gauss(s);
        int sign = T::classify();
        BruteRes br = bruteSolve(A, b, 7);
        int expect = br.count == 0 ? -1 : (br.count == 1 ? 1 : 0);
        check(sign == expect, "WidgetFactory(addRecord) 判定与暴力不一致");
    }
    cout << "WidgetFactory addRecord 建行 + 100 组对拍：ok\n";

    // 课堂题面样例：2 种工具 3 条记录（输入格式与 POJ 一致）
    {
        T::n = 2;
        T::m = 3;
        T::s = 3;   // max(n, m)
        T::prepare();
        int r1[] = { 1, 2 };
        T::addRecord(1, 2, r1, T::day("MON"), T::day("THU"));
        int r2[] = { 1, 1, 2 };
        T::addRecord(2, 3, r2, T::day("MON"), T::day("FRI"));
        int r3[] = { 1, 2, 2 };
        T::addRecord(3, 3, r3, T::day("MON"), T::day("SUN"));
        T::gauss(T::s);
        int sign = T::classify();
        check(sign == 1, "POJ 样例应当是唯一解");
        int v1 = T::mat[1][T::s + 1] < 3 ? T::mat[1][T::s + 1] + 7 : T::mat[1][T::s + 1];
        int v2 = T::mat[2][T::s + 1] < 3 ? T::mat[2][T::s + 1] + 7 : T::mat[2][T::s + 1];
        // 用解回代三条记录
        int A1[3][2] = { {1, 1}, {2, 1}, {1, 2} };
        int b1[3] = { 4, 5, 0 };
        for (int i = 0; i < 3; i++) {
            int acc = (A1[i][0] * v1 + A1[i][1] * v2) % 7;
            check(acc == b1[i], "POJ 样例回代不成立");
        }
        cout << "POJ 2947 样例：x1 = " << v1 << ", x2 = " << v2 << "\n";
    }
}

int main() {
    ios::sync_with_stdio(false);
    cout << "=== class135 tests ===\n";
    testShowDetails();
    testGamblerBo();
    testWidgetFactoryMatrix();
    cout << "checks = " << checks << "\n";
    cout << "all pass\n";
    return 0;
}