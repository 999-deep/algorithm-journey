// ============================================================
// 第 136 集【扩展】线性基-上  ·  Code02_XOR
// 题目：XOR（HDU 3949）
//   多组数据，每组 n 个数，q 次询问第 k 小的异或和（非空子集，去重）
// 题目链接：https://acm.hdu.edu.cn/showproblem.php?pid=3949
// 原文件  ：src/class136/Code02_XOR.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_XOR.cpp -o Code02Xor
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 第k小的异或和，HDU的题目
// 这道题课上没有讲，核心逻辑和题目2一样，只是数据范围稍有不同
// 注意如下代码中，有注释的部分即可，其他代码都一样
// 给定一个长度为n的数组arr，arr中都是long类型的非负数，可能有重复值
// 在这些数中选取任意个，至少要选一个数字，可以得到很多异或和
// 假设异或和的结果去重，返回第k小的异或和
// 测试链接 : https://acm.hdu.edu.cn/showproblem.php?pid=3949
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 原 java 里手写了一个 FastReader 做快速读入；
// C++ 用 cin + sync_with_stdio(false) 已经足够快（本题输入量 ~1e5 级），
// 所以不再移植，输入格式与原 main 完全一致。
// 保留原 Java 类名
struct Code02_XOR {

    static const int MAXN = 100001;

    // 数字最大为10^18，需要更高的二进制位
    static const int BIT = 60;

    // 多留两位：compute 里会读到 arr[len]，main 里还会写 arr[n+1]
    inline static long long arr[MAXN + 2];

    inline static int len;

    inline static bool zero;

    inline static int t, n;

    static void compute() {
        len = 1;
        for (long long i = BIT; i >= 0; i--) {
            for (int j = len; j <= n; j++) {
                if ((arr[j] & (1LL << i)) != 0) {
                    swap(j, len);
                    break;
                }
            }
            if ((arr[len] & (1LL << i)) != 0) {
                for (int j = 1; j <= n; j++) {
                    if (j != len && (arr[j] & (1LL << i)) != 0) {
                        arr[j] ^= arr[len];
                    }
                }
                len++;
            }
        }
        len--;
        zero = len != n;
    }

    static void swap(int a, int b) {
        long long tmp = arr[a];
        arr[a] = arr[b];
        arr[b] = tmp;
    }

    static long long query(long long k) {
        if (zero && k == 1) {
            return 0;
        }
        if (zero) {
            k--;
        }
        // Java 的 1L 是 64 位；Windows 的 C++ 里 long 是 32 位，必须用 1LL
        if (k >= (1LL << len)) {
            return -1;
        }
        long long ans = 0;
        for (int i = len, j = 0; i >= 1; i--, j++) {
            if ((k & (1LL << j)) != 0) {
                ans ^= arr[i];
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using T = Code02_XOR;
    // 注意有多组测试
    cin >> T::t;
    for (int c = 1; c <= T::t; c++) {
        cin >> T::n;
        for (int i = 1; i <= T::n; i++) {
            cin >> T::arr[i];
        }
        // 确保arr[n + 1]是0
        T::arr[T::n + 1] = 0;
        T::compute();
        cout << "Case #" << c << ":\n";
        int q;
        cin >> q;
        for (int i = 1; i <= q; i++) {
            long long k;
            cin >> k;
            cout << T::query(k) << "\n";
        }
    }
    return 0;
}
#endif