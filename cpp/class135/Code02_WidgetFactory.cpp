// ============================================================
// 第 135 集【扩展】高斯消元专题3-解决同余方程组  ·  Code02_WidgetFactory
// 题目：Widget Factory（POJ 2947）
//   每条记录给出工人连续加工 k 件工具的编号序列，以及开始、结束的星期
//   每种工具加工天数固定（3~9 天），求每种工具的天数；矛盾/多解要报出来
// 题目链接：http://poj.org/problem?id=2947
// 原文件  ：src/class135/Code02_WidgetFactory.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_WidgetFactory.cpp -o Code02
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 工具工厂
// 一共有n种工具，编号1~n，一共有m条记录，其中一条记录格式如下：
// 4 WED SUN 13 18 1 13
// 表示有个工人一共加工了4件工具，从某个星期三开始工作，到某个星期天结束工作
// 加工的工具依次为13号、18号、1号、13号
// 每个工人在工作期间不休息，每件工具都是串行加工的，完成一件后才开始下一件
// 每种工具制作天数是固定的，并且任何工具的制作天数最少3天、最多9天
// 但该数据丢失了，所以现在需要根据记录，推断出每种工具的制作天数
// 如果记录之间存在矛盾，打印"Inconsistent data."
// 如果记录无法确定每种工具的制作天数，打印"Multiple solutions."
// 如果记录能够确定每种工具的制作天数，打印所有结果
// 1 <= n、m <= 300
// 测试链接 : http://poj.org/problem?id=2947
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 说明：原 java 的 Kattio 只是把 StringTokenizer 包一层，用来读「数字 + 星期字符串」
// 混合的输入。C++ 的 cin >> 本来就能按空白切分、自动区分 int 和 string，
// 功能完全等价，因此不再移植 Kattio 类，也没有任何逻辑被删掉。
// 原注释（Kattio 类上方，保留备查）：
// Kattio类IO效率很好，但还是不如StreamTokenizer
// 只有StreamTokenizer无法正确处理时，才考虑使用这个类
// 参考链接 : https://oi-wiki.org/lang/java-pro/

// 保留原 Java 类名
struct Code02_WidgetFactory {

    static const int MOD = 7;

    static const int MAXN = 302;

    inline static int mat[MAXN][MAXN];

    inline static int inv[MOD];

    inline static const char* days[7] = { "MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN" };

    inline static int n, m, s;

    // 原 java 里字段 inv[] 与方法 inv() 同名，C++ 不允许重名，
    // 方法改名 initInv()，字段 inv[] 保留。
    static void initInv() {
        inv[1] = 1;
        for (int i = 2; i < MOD; i++) {
            inv[i] = (int) (MOD - (long long) inv[MOD % i] * (MOD / i) % MOD);
        }
    }

    static int gcd(int a, int b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    static void prepare() {
        for (int i = 1; i <= s; i++) {
            for (int j = 1; j <= s + 1; j++) {
                mat[i][j] = 0;
            }
        }
    }

    static int day(const string& str) {
        for (int i = 0; i < 7; i++) {
            if (str == days[i]) {
                return i;
            }
        }
        return -1;
    }

    // 把一条记录写进矩阵第 row 行：k 件工具的编号累加系数，右端是跨过的天数
    // （从原 main 的循环体原样提出来，方便 tests.cpp 复用，逻辑一字未改）
    static void addRecord(int row, int k, const int* tools, int startDay, int endDay) {
        for (int j = 1; j <= k; j++) {
            int tool = tools[j - 1];
            mat[row][tool] = (mat[row][tool] + 1) % MOD;
        }
        mat[row][s + 1] = ((endDay - startDay + 1) % MOD + MOD) % MOD;
    }

    // 高斯消元解决同余方程组模版，保证初始系数没有负数
    static void gauss(int n) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                if (j < i && mat[j][j] != 0) {
                    continue;
                }
                if (mat[j][i] != 0) {
                    swap(i, j);
                    break;
                }
            }
            if (mat[i][i] != 0) {
                for (int j = 1; j <= n; j++) {
                    if (i != j && mat[j][i] != 0) {
                        // 注：原 java 写作 int gcd = gcd(...)，C++ 中同名变量会遮蔽函数，
                        // 故局部变量改名为 g，语义不变
                        int g = gcd(mat[j][i], mat[i][i]);
                        int a = mat[i][i] / g;
                        int b = mat[j][i] / g;
                        if (j < i && mat[j][j] != 0) {
                            for (int k = j; k < i; k++) {
                                mat[j][k] = (mat[j][k] * a) % MOD;
                            }
                        }
                        for (int k = i; k <= n + 1; k++) {
                            mat[j][k] = ((mat[j][k] * a - mat[i][k] * b) % MOD + MOD) % MOD;
                        }
                    }
                }
            }
        }
        for (int i = 1; i <= n; i++) {
            if (mat[i][i] != 0) {
                bool flag = false;
                for (int j = i + 1; j <= n; j++) {
                    if (mat[i][j] != 0) {
                        flag = true;
                        break;
                    }
                }
                if (!flag) {
                    mat[i][n + 1] = (mat[i][n + 1] * inv[mat[i][i]]) % MOD;
                    mat[i][i] = 1;
                }
            }
        }
    }

    // 原 java 交换的是行引用，C++ 用数组必须逐列交换
    static void swap(int a, int b) {
        for (int k = 1; k <= s + 1; k++) {
            std::swap(mat[a][k], mat[b][k]);
        }
    }

    // 判定：-1 矛盾，0 多解，1 唯一解（原 main 里的 sign 逻辑原样提出）
    static int classify() {
        int sign = 1;
        for (int i = 1; i <= s; i++) {
            if (mat[i][i] == 0 && mat[i][s + 1] != 0) {
                sign = -1;
                break;
            }
            if (i <= n && mat[i][i] == 0) {
                sign = 0;
            }
        }
        return sign;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using T = Code02_WidgetFactory;
    T::initInv();
    vector<int> tools;
    cin >> T::n >> T::m;
    while (T::n != 0 && T::m != 0) {
        T::s = max(T::n, T::m);
        T::prepare();
        for (int i = 1; i <= T::m; i++) {
            int k;
            string st, et;
            cin >> k >> st >> et;
            tools.resize(k);
            for (int j = 1; j <= k; j++) {
                cin >> tools[j - 1];
            }
            T::addRecord(i, k, tools.data(), T::day(st), T::day(et));
        }
        T::gauss(T::s);
        int sign = T::classify();
        if (sign == -1) {
            cout << "Inconsistent data.\n";
        } else if (sign == 0) {
            cout << "Multiple solutions.\n";
        } else {
            for (int i = 1; i <= T::n; i++) {
                if (T::mat[i][T::s + 1] < 3) {
                    T::mat[i][T::s + 1] += 7;
                }
            }
            for (int i = 1; i < T::n; i++) {
                cout << T::mat[i][T::s + 1] << " ";
            }
            cout << T::mat[T::n][T::s + 1] << "\n";
        }
        // 下一组n和m
        cin >> T::n >> T::m;
    }
    cout.flush();
    return 0;
}
#endif