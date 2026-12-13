// ============================================================
// 第 103 集【扩展】 Manacher算法、扩展KMP  ·  Code01_Manacher
// 题目：Manacher 算法模版（求字符串 s 中最长回文子串的长度）
//   给定一个只含小写字母的字符串，输出它的最长回文子串长度。
// 题目链接：https://www.luogu.com.cn/problem/P3805
// 原文件  ：src/class103/Code01_Manacher.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Manacher.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_Manacher {

    static const int MAXN = 11000001;

    // 原 java 是 char[] ss = new char[MAXN << 1]; int[] p = new int[MAXN << 1];
    // C++ 用类内 inline static 数组（C++17），不需要类外定义
    inline static char ss[MAXN << 1];
    inline static int p[MAXN << 1];
    inline static int n;

    // 求字符串 str 的最长回文子串长度
    static int manacher(const string& str) {
        manacherss(str);
        int max = 0;
        for (int i = 0, c = 0, r = 0, len; i < n; i++) {
            // 回文半径的初始下界：在回文右边界内就对称过来
            len = r > i ? min(p[2 * c - i], r - i) : 1;
            // 暴力扩，总复杂度 O(n)
            while (i + len < n && i - len >= 0 && ss[i + len] == ss[i - len]) {
                len++;
            }
            if (i + len > r) {
                r = i + len;
                c = i;
            }
            max = std::max(max, len);
            p[i] = len;
        }
        // 加工串里的回文半径 len，对应原串回文长度 len - 1
        return max - 1;
    }

    // 把原串加工成 " #a#b#c# " 的形式，长度 2m+1
    static void manacherss(const string& a) {
        int m = (int) a.size();
        n = m * 2 + 1;
        for (int i = 0, j = 0; i < n; i++) {
            ss[i] = (i & 1) == 0 ? '#' : a[j++];
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 原 java 用 BufferedReader.readLine() 读一整行；
    // 本题串内不含空格，读一个 token 等价（也更不怕 Windows 的 \r\n）
    string str;
    if (!(cin >> str)) {
        return 0;
    }
    cout << Code01_Manacher::manacher(str) << "\n";
    return 0;
}
#endif