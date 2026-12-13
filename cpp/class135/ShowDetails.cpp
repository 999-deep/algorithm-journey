// ============================================================
// 第 135 集【扩展】高斯消元专题3-解决同余方程组  ·  ShowDetails
// 题目：课上讲述高斯消元解决同余方程组的例子（无 OJ，纯演示）
//   唯一解 / 矛盾 / 多解 三类同余方程组，跑完消元后把矩阵打印出来
// 题目链接：无（课堂演示代码）
// 原文件  ：src/class135/ShowDetails.java
// 编译    ：g++ -std=c++17 -O2 -Wall ShowDetails.cpp -o ShowDetails
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 课上讲述高斯消元解决同余方程组的例子

// 保留原 Java 类名
struct ShowDetails {

    // 题目会保证取模的数字为质数
    static const int MOD = 7;

    static const int MAXN = 101;

    inline static int mat[MAXN][MAXN];

    // 逆元线性递推公式求逆元表，讲解099 - 除法同余
    inline static int inv[MOD];

    // 原 java 里字段 inv[] 与方法 inv() 同名，C++ 不允许重名，
    // 方法改名 initInv()，字段 inv[] 保留。
    static void initInv() {
        inv[1] = 1;
        for (int i = 2; i < MOD; i++) {
            inv[i] = (int) (MOD - (long long) inv[MOD % i] * (MOD / i) % MOD);
        }
    }

    // 求a和b的最大公约数，保证a和b都不等于0
    static int gcd(int a, int b) {
        return b == 0 ? a : gcd(b, a % b);
    }

    // 高斯消元解决同余方程组模版，保证初始系数没有负数
    // ((系数 % MOD) + MOD) % MOD
    static void gauss(int n) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n; j++) {
                // 已经成为主元的行不参与
                if (j < i && mat[j][j] != 0) {
                    continue;
                }
                // 找到系数不等于0的行做主元即可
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
                            // 如果j行有主元，那么从j列到i-1列的所有系数 * a
                            // 正确更新主元和自由元之间的关系
                            for (int k = j; k < i; k++) {
                                mat[j][k] = (mat[j][k] * a) % MOD;
                            }
                        }
                        // 正常消元
                        for (int k = i; k <= n + 1; k++) {
                            mat[j][k] = ((mat[j][k] * a - mat[i][k] * b) % MOD + MOD) % MOD;
                        }
                    }
                }
            }
        }
        for (int i = 1; i <= n; i++) {
            if (mat[i][i] != 0) {
                // 检查当前主元是否被若干自由元影响
                // 如果当前主元不受自由元影响，那么可以确定当前主元的值
                // 否则保留这种影响，正确显示主元和自由元的关系
                bool flag = false;
                for (int j = i + 1; j <= n; j++) {
                    if (mat[i][j] != 0) {
                        flag = true;
                        break;
                    }
                }
                if (!flag) {
                    // 本来应该是，mat[i][n + 1] = mat[i][n + 1] / mat[i][i]
                    // 但是在模意义下应该求逆元，(a / b) % MOD = (a * b的逆元) % MOD
                    // 如果不会，去看讲解099 - 除法同余
                    mat[i][n + 1] = (mat[i][n + 1] * inv[mat[i][i]]) % MOD;
                    mat[i][i] = 1;
                }
            }
        }
    }

    // 原 java 交换的是行引用，C++ 用数组必须逐列交换（本题 n = 3，代价可忽略）
    static void swap(int a, int b) {
        for (int k = 1; k <= MAXN - 1; k++) {
            std::swap(mat[a][k], mat[b][k]);
        }
    }

    static void print(int n) {
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n + 1; j++) {
                cout << mat[i][j] << " ";
            }
            cout << "\n";
        }
        cout << "========================\n";
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using T = ShowDetails;
    // 逆元表建立好
    T::initInv();
    cout << "课上图解的例子，唯一解\n";
    // 4*x1 + 2*x2 + 4*x3 同余 3
    // 2*x1 + 5*x2 + 2*x3 同余 2
    // 6*x1 + 3*x2 + 4*x3 同余 5
    T::mat[1][1] = 4; T::mat[1][2] = 2; T::mat[1][3] = 4; T::mat[1][4] = 3;
    T::mat[2][1] = 2; T::mat[2][2] = 5; T::mat[2][3] = 2; T::mat[2][4] = 2;
    T::mat[3][1] = 6; T::mat[3][2] = 3; T::mat[3][3] = 4; T::mat[3][4] = 5;
    T::gauss(3);
    T::print(3);

    cout << "表达式存在矛盾的例子\n";
    // 1*x1 + 2*x2 + 3*x3 同余 2
    // 2*x1 + 4*x2 + 6*x3 同余 5
    // 0*x1 + 3*x2 + 4*x3 同余 2
    T::mat[1][1] = 1; T::mat[1][2] = 2; T::mat[1][3] = 3; T::mat[1][4] = 2;
    T::mat[2][1] = 2; T::mat[2][2] = 4; T::mat[2][3] = 6; T::mat[2][4] = 5;
    T::mat[3][1] = 0; T::mat[3][2] = 3; T::mat[3][3] = 4; T::mat[3][4] = 2;
    T::gauss(3);
    T::print(3);

    cout << "课上图解的例子，多解\n";
    cout << "只有确定了自由元，才能确定主元的值\n";
    cout << "如果是多解的情况，那么在消元结束后\n";
    cout << "二维矩阵中主元和自由元的关系是正确的\n";
    cout << "课上也进行了验证\n";
    // 1*x1 + 2*x2 + 3*x3 同余 2
    // 2*x1 + 4*x2 + 6*x3 同余 4
    // 0*x1 + 3*x2 + 4*x3 同余 2
    T::mat[1][1] = 1; T::mat[1][2] = 2; T::mat[1][3] = 3; T::mat[1][4] = 2;
    T::mat[2][1] = 2; T::mat[2][2] = 4; T::mat[2][3] = 6; T::mat[2][4] = 4;
    T::mat[3][1] = 0; T::mat[3][2] = 3; T::mat[3][3] = 4; T::mat[3][4] = 2;
    T::gauss(3);
    T::print(3);

    cout << "注意下面这个多解的例子\n";
    // 1*x1 + 1*x2 + 1*x3 同余 3
    // 2*x1 + 1*x2 + 1*x3 同余 5
    // 0*x1 + 3*x2 + 3*x3 同余 3
    T::mat[1][1] = 1; T::mat[1][2] = 1; T::mat[1][3] = 1; T::mat[1][4] = 3;
    T::mat[2][1] = 2; T::mat[2][2] = 1; T::mat[2][3] = 1; T::mat[2][4] = 5;
    T::mat[3][1] = 0; T::mat[3][2] = 3; T::mat[3][3] = 3; T::mat[3][4] = 3;
    T::gauss(3);
    T::print(3);
    cout << "最后一个例子里\n";
    cout << "主元x1，不受其他自由元影响，值可以直接确定\n";
    cout << "但是主元x2，受到自由元x3的影响，6*x2 + 6*x3 同余 6\n";
    cout << "只有自由元x3确定了值，主元x2的值才能确定\n";
    cout << "本节课提供的模版，对于能求出的主元可以得到正确结果\n";
    cout << "对于不能求出的主元，该模版也能给出，主元和自由元的正确关系\n";
    cout << "有些题目需要这种多解情况下，主元和自由元之间的正确关系\n";
    cout << "绝大多数模版和讲解都没有考虑这个，但值得引起重视\n";
    cout << "如果有些题目不需要这种正确关系\n";
    cout << "那么逻辑可以化简，让常数时间更快，比如本节课的题目1\n";
    return 0;
}
#endif