// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code04_WordChain1
// 题目：词链 · 洛谷 P1127 词链
//   给定 m 个小写单词，要求排成一条链，前一个词的尾字符 == 后一个词的首字符，
//   每个词恰好用一次，输出字典序最小的一条链（用 . 连接，. 的字典序小于字母），
//   无解输出 ***。
//   1 <= m <= 1000
// 题目链接：https://www.luogu.com.cn/problem/P1127
// 原文件  ：src/class188/Code04_WordChain1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_WordChain1.cpp -o Code04_1
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code04_WordChain1 {

    static constexpr int MAXN = 27;
    static constexpr int MAXM = 1002;

    // 26 个字母当点，n = 26 固定
    inline static int n = 26, m;

    inline static string str[MAXM];
    inline static int a[MAXM];   // 首字符编号
    inline static int b[MAXM];   // 尾字符编号
    inline static int eidArr[MAXM];

    inline static int head[MAXN];
    inline static int nxt[MAXM];
    inline static int to[MAXM];
    inline static string weight[MAXM];
    inline static int cntg;

    inline static int cur[MAXN];
    inline static int outDeg[MAXN];
    inline static int inDeg[MAXN];

    inline static string path[MAXM];
    inline static int cntp;

    static void addEdge(int u, int v, const string& w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    static int startNode(const string& s) {
        return s[0] - 'a' + 1;
    }

    static int endNode(const string& s) {
        return s[(int)s.size() - 1] - 'a' + 1;
    }

    static void connect() {
        // 原 java 的 Comparator<Integer>：先比首字符，再比单词本身
        sort(eidArr + 1, eidArr + m + 1, [](int i, int j) {
            if (a[i] != a[j]) {
                return a[i] < a[j];
            }
            return str[i] < str[j];
        });
        for (int l = 1, r = 1; l <= m; l = ++r) {
            while (r + 1 <= m && a[eidArr[l]] == a[eidArr[r + 1]]) {
                r++;
            }
            // 倒着插链式前向星，让出边按字典序升序被访问
            for (int i = r, u, v; i >= l; i--) {
                u = a[eidArr[i]];
                v = b[eidArr[i]];
                outDeg[u]++;
                inDeg[v]++;
                addEdge(u, v, str[eidArr[i]]);
            }
        }
        for (int i = 1; i <= n; i++) {
            cur[i] = head[i];
        }
    }

    static int directedStart() {
        int start = -1, end = -1;
        for (int i = 1; i <= n; i++) {
            int v = outDeg[i] - inDeg[i];
            if (v < -1 || v > 1 || (v == 1 && start != -1) || (v == -1 && end != -1)) {
                return -1;
            }
            if (v == 1) {
                start = i;
            }
            if (v == -1) {
                end = i;
            }
        }
        if ((start == -1) ^ (end == -1)) {
            return -1;
        }
        if (start != -1) {
            return start;
        }
        for (int i = 1; i <= n; i++) {
            if (outDeg[i] > 0) {
                return i;
            }
        }
        return -1;
    }

    // 边上带着单词本身，回溯时把单词压进 path
    static void euler(int u, const string& w) {
        for (int e = cur[u]; e > 0; e = cur[u]) {
            cur[u] = nxt[e];
            euler(to[e], weight[e]);
        }
        path[++cntp] = w;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code04_WordChain1;
    cin >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::str[i];
        C::a[i] = C::startNode(C::str[i]);
        C::b[i] = C::endNode(C::str[i]);
        C::eidArr[i] = i;
    }
    C::connect();
    int start = C::directedStart();
    if (start == -1) {
        cout << "***\n";
    } else {
        C::euler(start, "");
        if (C::cntp != C::m + 1) {
            cout << "***\n";
        } else {
            // path 是逆序的链条，path[cntp-1] 才是第一个词
            cout << C::path[C::cntp - 1];
            for (int i = C::cntp - 2; i >= 1; i--) {
                cout << "." << C::path[i];
            }
            cout << "\n";
        }
    }
    return 0;
}
#endif