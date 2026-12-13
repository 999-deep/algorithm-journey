// ============================================================
// 第 135 集【扩展】高斯消元专题3-解决同余方程组  ·  Code01_GamblerBo
// 题目：Gambler Bo（HDU 5755）
//   在 n*m 的网格上刷，每次刷 (i,j)：自身 +2，上下左右各 +1（全部模 3）
//   求把所有格子变成 0 的一种方案（题保证有解，不保证唯一）
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=5755
// 原文件  ：src/class135/Code01_GamblerBo.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_GamblerBo.cpp -o Code01
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 格子全变成0的操作方案
// 有一个n*m的二维网格，给定每个网格的初始值，一定是0、1、2中的一个
// 如果某个网格获得了一些数值加成，也会用%3的方式变成0、1、2中的一个
// 比如有个网格一开始值是1，获得4的加成之后，值为(1+4)%3 = 2
// 有一个神奇的刷子，一旦在某个网格处刷一下，该网格会获得2的加成
// 并且该网格上、下、左、右的格子，都会获得1的加成
// 最终目标是所有网格都变成0，题目保证一定有解，但不保证唯一解
// 得到哪一种方案都可以，打印一共需要刷几下，并且把操作方案打印出来
// 1 <= n、m <= 30
// 测试链接 : https://acm.hdu.edu.cn/showproblem.php?pid=5755
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code01_GamblerBo {

    static const int MOD = 3;

    static const int MAXS = 1001;

    inline static int mat[MAXS][MAXS];   // 类内静态数组用 inline static（C++17）

    inline static int dir[5] = { 0, -1, 0, 1, 0 };

    inline static int n, m, s;

    inline static int inv[MOD];

    // 原 java 里字段 inv[] 与方法 inv() 同名，C++ 不允许数据成员与成员函数重名，
    // 故把建表方法改名为 initInv()，字段 inv[] 名字保留，逻辑完全不变。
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
        int cur, row, col;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                cur = i * m + j + 1;
                mat[cur][cur] = 2;
                for (int d = 0; d <= 3; d++) {
                    row = i + dir[d];
                    col = j + dir[d + 1];
                    if (row >= 0 && row < n && col >= 0 && col < m) {
                        mat[cur][row * m + col + 1] = 1;
                    }
                }
            }
        }
    }

    // 这道题目比较特殊，打印任何一种方案都可以
    // 于是认为所有自由元的操作次数为0
    // 也就是认为消元之后，主元不被任何自由元影响
    // 所以代码可以简化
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
                            // 只需要调整，j行主元的系数，也就是j行j列的值
                            // 不需要调整，j行，j+1列 ~ i-1列的值，所对应自由元的系数
                            // 因为最终方案默认所有自由元都不操作
                            mat[j][j] = (mat[j][j] * a) % MOD;
                        }
                        // 正常消元
                        for (int k = i; k <= n + 1; k++) {
                            mat[j][k] = ((mat[j][k] * a - mat[i][k] * b) % MOD + MOD) % MOD;
                        }
                    }
                }
            }
        }
        // 由于本题的特殊性，不需要去管任何自由元的影响
        // 就当自由元不操作，直接求主元的操作次数即可
        for (int i = 1; i <= n; i++) {
            if (mat[i][i] != 0) {
                mat[i][n + 1] = (mat[i][n + 1] * inv[mat[i][i]]) % MOD;
            }
        }
    }

    // 原 java 交换的是行引用，C++ 用数组必须逐列交换（s <= 900，代价可忽略）
    static void swap(int a, int b) {
        for (int k = 1; k <= s + 1; k++) {
            std::swap(mat[a][k], mat[b][k]);
        }
    }

};

#ifndef NO_MAIN
int main() {
    // 等价于原 java 的 StreamTokenizer 读入
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    using T = Code01_GamblerBo;
    T::initInv();
    int test;
    cin >> test;
    for (int t = 1; t <= test; t++) {
        cin >> T::n >> T::m;
        T::s = T::n * T::m;
        T::prepare();
        for (int i = 1; i <= T::s; i++) {
            int v;
            cin >> v;
            T::mat[i][T::s + 1] = (3 - v) % T::MOD;
        }
        T::gauss(T::s);
        int ans = 0;
        for (int i = 1; i <= T::s; i++) {
            ans += T::mat[i][T::s + 1];
        }
        cout << ans << "\n";
        for (int i = 1, id = 1; i <= T::n; i++) {
            for (int j = 1; j <= T::m; j++, id++) {
                while (T::mat[id][T::s + 1]-- > 0) {
                    cout << i << " " << j << "\n";
                }
            }
        }
    }
    cout.flush();
    return 0;
}
#endif