// ============================================================
// 第 133 集【扩展】高斯消元专题1-解决加法方程组  ·  Code04_FindMaxWeighing2
// 题目：有一次错误称重求最重物品（洛谷 P5027）—— 整数精确版
//   题意同 Code04_FindMaxWeighing；这一版把 double 换成整数辗转消元，
//   规避新增测试数据卡 double 精度的问题。
// 题目链接：https://www.luogu.com.cn/problem/P5027
// 原文件  ：src/class133/Code04_FindMaxWeighing2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_FindMaxWeighing2.cpp -o Code04b
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_FindMaxWeighing2 {

    static const int MAXN = 102;
    inline static int data[MAXN][MAXN];

    // mat改成long[][]，删除sml，整数直接判断是否为0，不使用浮点误差阈值
    // 注意：Java 的 long 是 64 位，Windows 下 C++ 的 long 只有 32 位，
    // 所以这里必须写 long long，否则会溢出
    inline static long long mat[MAXN][MAXN];
    inline static int n;

    static void swap(int a, int b) {
        std::swap(mat[a], mat[b]);
    }

    static void gauss(int n) {
        for (int i = 1; i <= n; i++) {
            int max = i;
            for (int j = 1; j <= n; j++) {
                // 原来是Math.abs(mat[j][j]) >= sml
                if (j < i && mat[j][j] != 0) {
                    continue;
                }
                if (abs(mat[j][i]) > abs(mat[max][i])) {
                    max = j;
                }
            }
            swap(i, max);
            // 找不到主元直接返回，由check检查零对角元素并判不合法
            if (mat[i][i] == 0) {
                return;
            }
            // 原版把主元行除以主元，使主元变为1的操作
            // long除法会截断分数，所以不再进行这种归一化
            // 原版消去当前列其他所有行的元素
            // 现在只消去下方元素，得到上三角矩阵，之后再回代
            for (int j = i + 1; j <= n; j++) {
                // 反复进行整行相减、交换，直到mat[j][i]变为0
                while (mat[j][i] != 0) {
                    // 原来是double rate = mat[j][i] / mat[i][i]
                    // 现在使用反方向的整数商，进行辗转消元
                    long long rate = mat[i][i] / mat[j][i];
                    // 商为0时可以跳过相减，但仍然需要交换两行
                    if (rate != 0) {
                        for (int k = i; k <= n + 1; k++) {
                            // 原版更新第j行，现在更新第i行
                            // 当前列的元素变成整数除法的余数
                            mat[i][k] -= mat[j][k] * rate;
                        }
                    }
                    // 设当前列两元素为a、b
                    // 相减再交换后，变成b、a%b，与辗转相除相同
                    // 在运算不溢出的前提下，最终下方元素变为0
                    swap(i, j);
                }
            }
        }
    }

    static int check() {
        gauss(n);
        // 原版消元后直接读取最后一列，现在需要倒序回代
        // 因为只消去了下方元素，第i行仍然可能包含编号大于i的变量
        for (int i = n; i >= 1; i--) {
            if (mat[i][i] == 0) {
                return 0;
            }
            // 编号大于i的变量已经求出，保存在对应行的最后一列
            // 从当前方程右侧减去这些变量的贡献
            for (int j = i + 1; j <= n; j++) {
                mat[i][n + 1] -= mat[i][j] * mat[j][n + 1];
            }
            // 通过余数精确判断重量是否为整数
            if (mat[i][n + 1] % mat[i][i] != 0) {
                return 0;
            }
            // 除以当前变量的系数，得到重量，仍保存在最后一列
            mat[i][n + 1] /= mat[i][i];
        }
        // 原来是double maxv = Double.MIN_VALUE;
        long long maxv = 0;
        int maxt = 0;
        int ans = 0;
        for (int i = 1; i <= n; i++) {
            if (mat[i][i] == 0) {
                return 0;
            }
            // 删除原来的浮点判整：
            // mat[i][n + 1] != (int) mat[i][n + 1]
            // 整数条件已在回代时检查，这里只检查正数
            if (mat[i][n + 1] <= 0) {
                return 0;
            }
            if (maxv < mat[i][n + 1]) {
                maxv = mat[i][n + 1];
                maxt = 1;
                ans = i;
            } else if (maxv == mat[i][n + 1]) {
                maxt++;
            }
        }
        if (maxt > 1) {
            return 0;
        }
        return ans;
    }

    static void swapData(int i, int j) {
        std::swap(data[i], data[j]);
    }

    // 读写工具类
    struct FastReader {
        static const int BUFSZ = 1 << 16;
        char buffer[BUFSZ];
        int ptr = 0, len = 0;
        FILE* in;
        explicit FastReader(FILE* f) : in(f) {}

        int readByte() {
            if (ptr >= len) {
                len = (int) fread(buffer, 1, BUFSZ, in);
                ptr = 0;
                if (len <= 0) return -1;
            }
            return (unsigned char) buffer[ptr++];
        }

        int nextInt() {
            int c;
            do {
                c = readByte();
            } while (c <= ' ' && c != -1);
            bool neg = false;
            if (c == '-') {
                neg = true;
                c = readByte();
            }
            int val = 0;
            while (c > ' ' && c != -1) {
                val = val * 10 + (c - '0');
                c = readByte();
            }
            return neg ? -val : val;
        }
    };
};

#ifndef NO_MAIN
int main() {
    Code04_FindMaxWeighing2::FastReader in(stdin);
    int n = in.nextInt();
    Code04_FindMaxWeighing2::n = n;
    for (int i = 1, m; i <= n + 1; i++) {
        m = in.nextInt();
        for (int j = 1, cur; j <= m; j++) {
            cur = in.nextInt();
            Code04_FindMaxWeighing2::data[i][cur] = 1;
        }
        Code04_FindMaxWeighing2::data[i][n + 1] = in.nextInt();
    }
    int ans = 0;
    int times = 0;
    for (int k = 1; k <= n + 1; k++) {
        Code04_FindMaxWeighing2::swapData(k, n + 1);
        for (int i = 1; i <= n; i++) {
            for (int j = 1; j <= n + 1; j++) {
                Code04_FindMaxWeighing2::mat[i][j] = Code04_FindMaxWeighing2::data[i][j];
            }
        }
        Code04_FindMaxWeighing2::swapData(k, n + 1);
        int cur = Code04_FindMaxWeighing2::check();
        if (cur != 0) {
            times++;
            ans = cur;
        }
    }
    if (times != 1) {
        printf("illegal\n");
    } else {
        printf("%d\n", ans);
    }
    return 0;
}
#endif