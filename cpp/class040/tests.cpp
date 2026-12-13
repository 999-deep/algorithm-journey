// ============================================================
// 第 040 集【必备】N皇后问题-重点是位运算的版本  ·  tests.cpp
// 对拍 + 边界检查：
//   1. n <= 0 的退化输入，两版都返回 0
//   2. 独立第三实现（枚举列的全排列再查对角线）当标准答案，
//      与 totalNQueens1 / totalNQueens2 三方对拍 n = 1..9
//   3. totalNQueens1 与 totalNQueens2 互相对拍 n = 10..12
//   4. 已知答案表 n = 1..16，并跑到最大边界 16 皇后
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// ============================================================
#define NO_MAIN
#include "NQueens.cpp"

// ------------------------------------------------------------
// 独立第三实现：枚举 0..n-1 列的全排列，逐个检查对角线冲突。
// 和原题两个版本都不共享任何代码：不看 path 的语义，也不用位运算，
// 只靠「全排列 + 暴力判斜线」，所以适合当标准答案。
// ------------------------------------------------------------
static long long permCount(int n) {
    if (n < 1) {
        return 0;
    }
    vector<int> p(n);
    iota(p.begin(), p.end(), 0);
    long long ans = 0;
    do {
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            for (int k = 0; k < i; k++) {
                if (abs(i - k) == abs(p[i] - p[k])) {
                    ok = false;
                    break;
                }
            }
        }
        if (ok) {
            ans++;
        }
    } while (next_permutation(p.begin(), p.end()));
    return ans;
}

static int fails = 0;

static void expectEq(const string& what, long long got, long long want) {
    if (got != want) {
        cout << "FAIL " << what << " : got " << got << " want " << want << "\n";
        fails++;
    }
}

int main() {
    // ---------- 1. 退化输入 ----------
    for (int n = -3; n <= 0; n++) {
        expectEq("totalNQueens1(" + to_string(n) + ")", NQueens::totalNQueens1(n), 0);
        expectEq("totalNQueens2(" + to_string(n) + ")", NQueens::totalNQueens2(n), 0);
    }
    cout << "退化输入 ok\n";

    // ---------- 2. 三方对拍 n = 1..9 ----------
    for (int n = 1; n <= 9; n++) {
        long long base = permCount(n);
        long long v1 = NQueens::totalNQueens1(n);
        long long v2 = NQueens::totalNQueens2(n);
        expectEq("对拍 n=" + to_string(n) + " v1", v1, base);
        expectEq("对拍 n=" + to_string(n) + " v2", v2, base);
    }
    cout << "三方对拍 1..9 ok\n";

    // ---------- 3. 两版互相对拍 n = 10..12 ----------
    for (int n = 10; n <= 12; n++) {
        expectEq("互拍 n=" + to_string(n),
                 NQueens::totalNQueens1(n), NQueens::totalNQueens2(n));
    }
    cout << "互相对拍 10..12 ok\n";

    // ---------- 4. 已知答案表 + 最大边界 ----------
    // 来源：N 皇后解的个数 OEIS A000170（n = 1..16）
    static const long long known[17] = {
        0, 1, 0, 0, 2, 10, 4, 40, 92, 352, 724,
        2680, 14200, 73712, 365596, 2279184, 14772512
    };
    for (int n = 1; n <= 12; n++) {
        expectEq("已知表 v1 n=" + to_string(n), NQueens::totalNQueens1(n), known[n]);
    }
    for (int n = 1; n <= 16; n++) {
        expectEq("已知表 v2 n=" + to_string(n), NQueens::totalNQueens2(n), known[n]);
    }
    cout << "已知答案表 1..16 ok（16 皇后 = 14772512）\n";

    if (fails == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << "failed : " << fails << "\n";
    return 1;
}