// ============================================================
// 第 138 集【扩展】01分数规划  ·  Code01_DroppingTests
// 题目：Dropping tests（放弃测试 / 01分数规划模版题）
//   给定 n 个 (a, b)，舍弃 k 个，让剩下数据的 sum(a) / sum(b) 尽量大，
//   比值 *100 四舍五入后的整数就是答案
// 题目链接：https://www.luogu.com.cn/problem/P10505
//           http://poj.org/problem?id=2976
// 原文件  ：src/class138/Code01_DroppingTests.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_DroppingTests.cpp -o Code01
// ============================================================
// 01分数规划模版题
// 给定n个数据，每个数据有(a, b)两个值，都为整数，并且都是非负的
// 请舍弃掉k个数据，希望让剩下数据做到，所有a的和 / 所有b的和，这个比值尽量大
// 如果剩下数据所有b的和为0，认为无意义
// 最后，将该比值 * 100，小数部分四舍五入的整数结果返回
// 1 <= n <= 100
// 0 <= a、b <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P10505
// 测试链接 : http://poj.org/problem?id=2976
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_DroppingTests {

    static const int MAXN = 1001;

    static constexpr double sml = 1e-6;

    // arr[i][0] = i号数据的a
    // arr[i][1] = i号数据的b
    // arr[i][2] = i号数据的结余，a - x * b
    inline static array<double, 3> arr[MAXN];   // 原 Java 的 double[MAXN][3]

    inline static int n, k;

    // poj平台java版本较老，不支持Lambda表达式方式的比较器，需要自己定义
    // （C++ 里照样保留一个命名的比较器；判据用严格大于，等价于原版的 o1[2] >= o2[2] ? -1 : 1）
    struct MyComparator {
        bool operator()(const array<double, 3>& o1, const array<double, 3>& o2) const {
            return o1[2] > o2[2];
        }
    };

    static bool check(double x) {
        // x固定的情况下，得到所有数据的结余
        for (int i = 1; i <= n; i++) {
            arr[i][2] = arr[i][0] - x * arr[i][1];
        }
        // 结余从大到小排序
        sort(arr + 1, arr + n + 1, MyComparator());
        // 最大k个结余的累加和
        double sum = 0;
        for (int i = 1; i <= k; i++) {
            sum += arr[i][2];
        }
        return sum >= 0;
    }
};

#ifndef NO_MAIN
int main() {
    using S = Code01_DroppingTests;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    double d;
    cin >> d;
    S::n = (int)d;
    cin >> d;
    S::k = (int)d;
    while (S::n != 0 || S::k != 0) {
        // 题目要求舍弃掉k个，其实就是挑选n-k个
        S::k = S::n - S::k;
        for (int i = 1; i <= S::n; i++) {
            cin >> S::arr[i][0];
        }
        for (int i = 1; i <= S::n; i++) {
            cin >> S::arr[i][1];
        }
        double l = 0, r = 0, x;
        for (int i = 1; i <= S::n; i++) {
            r += S::arr[i][0];
        }
        double ans = 0;
        while (l < r && r - l >= S::sml) {
            x = (l + r) / 2;
            if (S::check(x)) {
                ans = x;
                l = x + S::sml;
            } else {
                r = x - S::sml;
            }
        }
        cout << (int)(100 * (ans + 0.005)) << "\n";
        cin >> d;
        S::n = (int)d;
        cin >> d;
        S::k = (int)d;
    }
    cout.flush();
    return 0;
}
#endif