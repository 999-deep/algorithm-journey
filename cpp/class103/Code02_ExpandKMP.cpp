// ============================================================
// 第 103 集【扩展】 Manacher算法、扩展KMP  ·  Code02_ExpandKMP
// 题目：扩展 KMP（Z 算法 / Z 函数）模版
//   给定两个字符串 a、b：
//   z[i] = b 与 b 的 i 号后缀的最长公共前缀长度（z 数组）
//   e[i] = b 与 a 的 i 号后缀的最长公共前缀长度（e 数组）
//   输出两个数组各自的「权值」，权值 = 所有位置 (i * (x[i] + 1)) 的异或和。
// 题目链接：https://www.luogu.com.cn/problem/P5410
// 原文件  ：src/class103/Code02_ExpandKMP.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_ExpandKMP.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_ExpandKMP {

    static const int MAXN = 20000001;

    inline static int z[MAXN];
    inline static int e[MAXN];

    // 非常像Manacher算法
    static void zArray(const string& s, int n) {
        z[0] = n;
        for (int i = 1, c = 1, r = 1, len; i < n; i++) {
            len = r > i ? min(r - i, z[i - c]) : 0;
            while (i + len < n && s[i + len] == s[len]) {
                len++;
            }
            if (i + len > r) {
                r = i + len;
                c = i;
            }
            z[i] = len;
        }
    }

    // 非常像Manacher算法
    static void eArray(const string& a, const string& b, int n, int m) {
        for (int i = 0, c = 0, r = 0, len; i < n; i++) {
            len = r > i ? min(r - i, z[i - c]) : 0;
            while (i + len < n && len < m && a[i + len] == b[len]) {
                len++;
            }
            if (i + len > r) {
                r = i + len;
                c = i;
            }
            e[i] = len;
        }
    }

    // 数组权值：所有位置 (i * (x[i] + 1)) 的异或和，i 从 1 开始
    static long long eor(const int* arr, int n) {
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            // 原 java 是 (long)(i + 1) * (arr[i] + 1)，C++ 必须也升到 64 位再乘
            ans ^= (long long) (i + 1) * (arr[i] + 1);
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 原 java 是两次 in.readLine()：第一行 a，第二行 b
    string a, b;
    if (!(cin >> a)) {
        return 0;
    }
    if (!(cin >> b)) {
        return 0;
    }
    int n = (int) a.size();
    int m = (int) b.size();
    Code02_ExpandKMP::zArray(b, m);
    Code02_ExpandKMP::eArray(a, b, n, m);
    cout << Code02_ExpandKMP::eor(Code02_ExpandKMP::z, m) << "\n";
    cout << Code02_ExpandKMP::eor(Code02_ExpandKMP::e, n) << "\n";
    return 0;
}
#endif