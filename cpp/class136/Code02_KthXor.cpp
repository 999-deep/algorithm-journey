// ============================================================
// 第 136 集【扩展】线性基-上  ·  Code02_KthXor
// 题目：第 k 小的异或和（LOJ #114）
//   任选至少一个数，得到一堆异或和，去重后返回第 k 小的那个
//   k 超出范围输出 -1
// 题目链接：https://loj.ac/p/114
// 原文件  ：src/class136/Code02_KthXor.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_KthXor.cpp -o Code02
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 第k小的异或和
// 给定一个长度为n的数组arr，arr中都是long类型的非负数，可能有重复值
// 在这些数中选取任意个，至少要选一个数字
// 可以得到很多异或和，假设异或和的结果去重
// 返回第k小的异或和
// 1 <= n <= 10^5
// 0 <= arr[i] <= 2^50
// 1 <= k <= 2^50
// 测试链接 : https://loj.ac/p/114
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code02_KthXor {

    static const int MAXN = 100001;

    static const int BIT = 50;

    // 多留两位：compute 里会读到 arr[len]，len 最大是 n+1
    inline static long long arr[MAXN + 2];

    inline static int len;

    inline static bool zero;

    inline static int n;

    // 高斯消元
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

    // 返回第k小的异或和
    static long long query(long long k) {
        if (zero && k == 1) {
            return 0;
        }
        if (zero) {
            k--;
        }
        // 原 java 写 1L << len（Java 的 long 是 64 位）；
        // Windows 下 C++ 的 long 只有 32 位，必须写 1LL << len。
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
    using T = Code02_KthXor;
    cin >> T::n;
    for (int i = 1; i <= T::n; i++) {
        cin >> T::arr[i];
    }
    T::compute();
    int q;
    cin >> q;
    for (int i = 1; i <= q; i++) {
        long long k;
        cin >> k;
        cout << T::query(k) << "\n";
    }
    return 0;
}
#endif