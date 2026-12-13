// ============================================================
// 第 136 集【扩展】线性基-上  ·  Code04_Lanterns
// 题目：彩灯（洛谷 P3857）
//   n 个灯泡初始全灭，m 个开关各能翻转若干灯泡；问能形成多少种亮灯状态
//   答案对 2008 取模（开关用 XXOOO 这样的 0/1 串描述）
// 题目链接：https://www.luogu.com.cn/problem/P3857
// 原文件  ：src/class136/Code04_Lanterns.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Lanterns.cpp -o Code04
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 彩灯
// 一共有n个灯泡，开始都是不亮的状态，有m个开关
// 每个开关能改变若干灯泡的状态，改变是指，亮变不亮、不亮变亮
// 比如n=5，某个开关为XXOOO，表示这个开关只能改变后3个灯泡的状态
// 可以随意使用开关，返回有多少种亮灯的组合，全不亮也算一种组合
// 答案可能很大，对 2008 取模
// 1 <= n <= 50
// 1 <= m <= 50
// 测试链接 : https://www.luogu.com.cn/problem/P3857
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 原 java 里手写了一个 Kattio 做读入（本题要读字符串），
// C++ 用 cin >> string 天然按空白切分，等价于 StringTokenizer，故不再移植。
// 保留原 Java 类名
struct Code04_Lanterns {

    static const int MAXN = 51;

    static const int MOD = 2008;

    inline static long long arr[MAXN];

    inline static long long basis[MAXN];

    // n 在 main 里被写成「灯泡数 - 1」，即最高位的下标
    inline static int n, m;

    // 普通消元
    // 计算线性基的大小
    static int compute() {
        int size = 0;
        for (int i = 1; i <= m; i++) {
            if (insert(arr[i])) {
                size++;
            }
        }
        return size;
    }

    // 线性基里插入num，如果线性基增加了返回true，否则返回false
    static bool insert(long long num) {
        for (int i = n; i >= 0; i--) {
            if ((num >> i) == 1) {
                if (basis[i] == 0) {
                    basis[i] = num;
                    return true;
                }
                num ^= basis[i];
            }
        }
        return false;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using T = Code04_Lanterns;
    // 原 java：n = io.nextInt() - 1，之后循环 j <= n，
    // 所以 n 这里表示「最大位下标」，开关串长度是 n + 1
    T::n = 0;
    T::m = 0;
    cin >> T::n >> T::m;
    T::n -= 1;
    string s;
    for (int i = 1; i <= T::m; i++) {
        cin >> s;
        long long num = 0;
        for (int j = 0; j <= T::n && j < (int) s.size(); j++) {
            if (s[j] == 'O') {
                num |= 1LL << j;
            }
        }
        T::arr[i] = num;
    }
    int size = T::compute();
    cout << ((1LL << size) % T::MOD) << "\n";
    return 0;
}
#endif