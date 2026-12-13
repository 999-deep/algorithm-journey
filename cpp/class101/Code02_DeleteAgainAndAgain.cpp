// ============================================================
// 第 101 集【扩展】KMP算法相关题目  ·  Code02_DeleteAgainAndAgain
// 题目：不停删除之后剩下的字符串（洛谷 P4824 [USACO15FEB] Censoring S）
//   给定一个字符串s1，如果其中含有s2字符串，就删除最左出现的那个
//   删除之后s1剩下的字符重新拼接在一起，再删除最左出现的那个
//   如此周而复始，返回最终剩下的字符串
// 题目链接：https://www.luogu.com.cn/problem/P4824
// 原文件  ：src/class101/Code02_DeleteAgainAndAgain.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_DeleteAgainAndAgain.cpp -o Code02
// 提交时把 struct 名改成 Main（原 Java 注释要求）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_DeleteAgainAndAgain {

    inline static string s1, s2;

    static const int MAXN = 1000001;

    inline static int next[MAXN];

    // stack1 存「这个字符在原串里的下标」
    // stack2 存「这个字符匹配到 s2 的第几个位置」，-1 表示从 0 开始重配
    inline static int stack1[MAXN];

    inline static int stack2[MAXN];

    inline static int size;

    static void mainIO() {
        getline(cin, s1);
        getline(cin, s2);
    }

    // 边匹配边入栈；匹配满 m 个就一次性弹出 m 个（相当于删除了一段 s2）
    static void compute() {
        size = 0;
        int n = (int) s1.size(), m = (int) s2.size(), x = 0, y = 0;
        nextArray(m);
        while (x < n) {
            if (s1[x] == s2[y]) {
                stack1[size] = x;
                stack2[size] = y;
                size++;
                x++;
                y++;
            } else if (y == 0) {
                stack1[size] = x;
                stack2[size] = -1;
                size++;
                x++;
            } else {
                y = next[y];
            }
            if (y == m) {
                // 相当于栈直接弹出了m条记录
                size -= m;
                y = size > 0 ? (stack2[size - 1] + 1) : 0;
            }
        }
    }

    static void nextArray(int m) {
        next[0] = -1;
        next[1] = 0;
        int i = 2, cn = 0;
        while (i < m) {
            if (s2[i - 1] == s2[cn]) {
                next[i++] = ++cn;
            } else if (cn > 0) {
                cn = next[cn];
            } else {
                next[i++] = 0;
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code02_DeleteAgainAndAgain::mainIO();
    Code02_DeleteAgainAndAgain::compute();
    for (int i = 0; i < Code02_DeleteAgainAndAgain::size; i++) {
        cout << Code02_DeleteAgainAndAgain::s1[Code02_DeleteAgainAndAgain::stack1[i]];
    }
    cout << "\n";
    return 0;
}
#endif