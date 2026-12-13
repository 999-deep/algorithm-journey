// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code04_WordChain2
// 题目：词链 · 洛谷 P1127
//   本文件对应原 java 里「C++ 版」的那份代码，逻辑与 Code04_WordChain1
//   完全一样，区别是按原 C++ 版用全局数组 + 自由函数写。
// 题目链接：https://www.luogu.com.cn/problem/P1127
// 原文件  ：src/class188/Code04_WordChain2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_WordChain2.cpp -o Code04_2
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 27;
const int MAXM = 1002;
int n = 26, m;

string str[MAXM];
int a[MAXM];
int b[MAXM];
int eidArr[MAXM];

int head[MAXN];
int nxt[MAXM];
int to[MAXM];
string weight[MAXM];
int cntg;

int cur[MAXN];
int outDeg[MAXN];
int inDeg[MAXN];

string path[MAXM];
int cntp;

bool EdgeCmp(int i, int j) {
    if (a[i] != a[j]) {
        return a[i] < a[j];
    }
    return str[i] < str[j];
}

void addEdge(int u, int v, const string& w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    weight[cntg] = w;
    head[u] = cntg;
}

int startNode(const string& s) {
    return s[0] - 'a' + 1;
}

int endNode(const string& s) {
    return s[(int)s.size() - 1] - 'a' + 1;
}

void connect() {
    sort(eidArr + 1, eidArr + m + 1, EdgeCmp);
    for (int l = 1, r = 1; l <= m; l = ++r) {
        while (r + 1 <= m && a[eidArr[l]] == a[eidArr[r + 1]]) {
            r++;
        }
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

int directedStart() {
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

void euler(int u, const string& w) {
    for (int e = cur[u]; e > 0; e = cur[u]) {
        cur[u] = nxt[e];
        euler(to[e], weight[e]);
    }
    path[++cntp] = w;
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> m;
    for (int i = 1; i <= m; i++) {
        cin >> str[i];
        a[i] = startNode(str[i]);
        b[i] = endNode(str[i]);
        eidArr[i] = i;
    }
    connect();
    int start = directedStart();
    if (start == -1) {
        cout << "***\n";
    } else {
        euler(start, "");
        if (cntp != m + 1) {
            cout << "***\n";
        } else {
            cout << path[cntp - 1];
            for (int i = cntp - 2; i >= 1; i--) {
                cout << "." << path[i];
            }
            cout << "\n";
        }
    }
    return 0;
}
#endif