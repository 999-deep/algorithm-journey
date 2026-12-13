// ============================================================
// 第 136 集【扩展】线性基-上  ·  ShowDetails
// 题目：课堂演示（无 OJ）
//   把「普通消元」和「高斯消元」构建异或空间线性基的过程各跑一遍，
//   并枚举原数组 / 线性基能得到的所有异或和，直观对比两者差别
// 题目链接：无（课堂演示代码）
// 原文件  ：src/class136/ShowDetails.java
// 编译    ：g++ -std=c++17 -O2 -Wall ShowDetails.cpp -o ShowDetails
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 课上讲述普通消元、高斯消元构建异或空间线性基的例子

// 保留原 Java 类名
struct ShowDetails {

    static const int MAXN = 101;

    // 最高位从哪开始
    static const int BIT = 60;

    inline static long long arr[MAXN];

    inline static int n;

    // 普通消元
    inline static long long basis1[BIT + 1];

    inline static bool zero1;

    static void compute1() {
        zero1 = false;
        for (int i = 1; i <= n; i++) {
            if (!insert(arr[i])) {
                zero1 = true;
            }
        }
    }

    // 线性基里插入num，如果线性基增加了返回true，否则返回false
    static bool insert(long long num) {
        for (int i = BIT; i >= 0; i--) {
            if ((num >> i) == 1) {
                if (basis1[i] == 0) {
                    basis1[i] = num;
                    return true;
                }
                num ^= basis1[i];
            }
        }
        return false;
    }

    // 高斯消元
    // 因为不需要维护主元和自由元的依赖关系
    // 所以高斯消元的写法可以得到简化
    inline static long long basis2[MAXN];

    inline static int len;

    inline static bool zero2;

    static void compute2() {
        len = 1;
        for (long long i = BIT; i >= 0; i--) {
            for (int j = len; j <= n; j++) {
                if ((basis2[j] & (1LL << i)) != 0) {
                    swap(j, len);
                    break;
                }
            }
            if ((basis2[len] & (1LL << i)) != 0) {
                for (int j = 1; j <= n; j++) {
                    if (j != len && (basis2[j] & (1LL << i)) != 0) {
                        basis2[j] ^= basis2[len];
                    }
                }
                len++;
            }
        }
        len--;
        zero2 = len != n;
    }

    static void swap(int a, int b) {
        long long tmp = basis2[a];
        basis2[a] = basis2[b];
        basis2[b] = tmp;
    }

    // nums中1~n的范围
    // 所有可能的异或和打印出来
    // 要求去重并且至少选择一个数字
    //
    // 原 java 用 HashSet<Long> 收集、遍历顺序不确定；
    // 这里换成 std::set，输出升序，便于人工核对，集合内容完全一致。
    static void printXor(long long nums[], int n) {
        set<long long> s;
        dfs(nums, n, 1, false, 0, s);
        cout << "至少选择一个数字所有可能的异或和:\n";
        for (long long v : s) {
            cout << v << ", ";
        }
        cout << "\n";
    }

    // 当前来到i位置
    // 之前是否选择过数字用pick表示
    // 之前做的决定形成的异或和是path
    // 当前i位置的数字要或者不要全决策
    // 收集所有可能的异或和
    static void dfs(long long nums[], int n, int i, bool pick, long long path, set<long long>& s) {
        if (i > n) {
            if (pick) {
                s.insert(path);
            }
        } else {
            dfs(nums, n, i + 1, pick, path, s);
            dfs(nums, n, i + 1, true, path ^ nums[i], s);
        }
    }
};

#ifndef NO_MAIN
int main() {
    using T = ShowDetails;
    // 课上讲的普通消元，例子1
    // 12, 9, 14, 11
    cout << "例子1\n";
    fill(T::basis1, T::basis1 + T::BIT + 1, 0);
    T::arr[1] = 12;
    T::arr[2] = 9;
    T::arr[3] = 14;
    T::arr[4] = 11;
    T::n = 4;
    cout << "原始数组得到的异或结果如下\n";
    T::printXor(T::arr, T::n);

    cout << "===========================\n";
    cout << "普通消元得到的线性基 : \n";
    T::compute1();
    long long b1[T::MAXN] = {0};
    int s1 = 0;
    for (int i = T::BIT; i >= 0; i--) {
        if (T::basis1[i] != 0) {
            cout << T::basis1[i] << " ";
            b1[++s1] = T::basis1[i];
        }
    }
    cout << "\n";
    cout << "是否能异或出0 : " << (T::zero1 ? "true" : "false") << "\n";
    cout << "普通消元得到的异或结果如下\n";
    T::printXor(b1, s1);
    cout << "===========================\n";

    cout << "\n";
    cout << "\n";

    // 课上讲的普通消元，例子2
    // 2, 5, 11, 6
    cout << "例子2\n";
    fill(T::basis1, T::basis1 + T::BIT + 1, 0);
    T::arr[1] = 2;
    T::arr[2] = 5;
    T::arr[3] = 11;
    T::arr[4] = 6;
    T::n = 4;
    cout << "原始数组得到的异或结果如下\n";
    T::printXor(T::arr, T::n);
    cout << "===========================\n";
    cout << "普通消元得到的线性基 : \n";
    T::compute1();
    long long b2[T::MAXN] = {0};
    int s2 = 0;
    for (int i = T::BIT; i >= 0; i--) {
        if (T::basis1[i] != 0) {
            cout << T::basis1[i] << " ";
            b2[++s2] = T::basis1[i];
        }
    }
    cout << "\n";
    cout << "是否能异或出0 : " << (T::zero1 ? "true" : "false") << "\n";
    cout << "普通消元得到的异或结果如下\n";
    T::printXor(b2, s2);
    cout << "===========================\n";

    cout << "\n";
    cout << "\n";

    // 课上讲的高斯消元的例子，例子3
    // 6, 37, 35, 33
    cout << "例子3\n";
    fill(T::basis2, T::basis2 + T::MAXN, 0);
    T::arr[1] = T::basis2[1] = 6;
    T::arr[2] = T::basis2[2] = 37;
    T::arr[3] = T::basis2[3] = 35;
    T::arr[4] = T::basis2[4] = 33;
    T::n = 4;
    cout << "原始数组得到的异或结果如下\n";
    T::printXor(T::arr, T::n);
    cout << "===========================\n";
    cout << "高斯消元得到的线性基 : \n";
    T::compute2();
    for (int i = 1; i <= T::len; i++) {
        cout << T::basis2[i] << " ";
    }
    cout << "\n";
    cout << "是否能异或出0 : " << (T::zero2 ? "true" : "false") << "\n";
    cout << "高斯消元得到的异或结果如下\n";
    T::printXor(T::basis2, T::len);
    cout << "===========================\n";

    cout << "\n";
    cout << "\n";

    // 课上讲的高斯消元的例子，例子4
    // 如果想得到第k小的非0异或和
    // 必须用高斯消元，不能用普通消元，比如
    // arr = { 7, 10, 4 }
    // 普通消元得到的异或空间线性基是 : 10 7 3
    // 第三小异或和是4，第四小异或和是10，这是错误的
    // 高斯消元可以得到正确结果
    // 高斯消元得到的异或空间线性基是 : 9 4 3
    // 第三小异或和是7，第四小异或和是9，这是正确的
    cout << "例子4\n";
    fill(T::basis1, T::basis1 + T::BIT + 1, 0);
    fill(T::basis2, T::basis2 + T::MAXN, 0);
    T::arr[1] = T::basis2[1] = 7;
    T::arr[2] = T::basis2[2] = 10;
    T::arr[3] = T::basis2[3] = 4;
    T::n = 3;
    cout << "原始数组得到的异或结果如下\n";
    T::printXor(T::arr, T::n);
    cout << "===========================\n";
    cout << "普通消元\n";
    T::compute1();
    for (int i = T::BIT; i >= 0; i--) {
        if (T::basis1[i] != 0) {
            cout << T::basis1[i] << " ";
        }
    }
    cout << "\n";
    cout << "是否能异或出0 : " << (T::zero1 ? "true" : "false") << "\n";

    cout << "===========================\n";

    cout << "高斯消元\n";
    T::compute2();
    for (int i = 1; i <= T::len; i++) {
        cout << T::basis2[i] << " ";
    }
    cout << "\n";
    cout << "是否能异或出0 : " << (T::zero2 ? "true" : "false") << "\n";
    return 0;
}
#endif