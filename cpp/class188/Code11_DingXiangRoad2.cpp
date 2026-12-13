// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code11_DingXiangRoad2
// 题目：丁香之路 · 洛谷 P6628 [省选联考 2020 B 卷]
//   本文件对应原 java 里「C++ 版」的那份代码，逻辑与 Code11_DingXiangRoad1
//   完全一样，区别是按原 C++ 版用全局数组 + struct Edge + 自由函数。
//   注意：java 里的 union 方法在 C++ 是关键字，原 C++ 版改名为 Union。
//   1 <= n <= 2500
// 题目链接：https://www.luogu.com.cn/problem/P6628
// 原文件  ：src/class188/Code11_DingXiangRoad2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code11_DingXiangRoad2.cpp -o Code11_2
// 说明    ：ACM 模式。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

using ll = long long;

struct Edge {
    int u, v, w;
};

bool EdgeCmp(Edge e1, Edge e2) {
    if (e1.w != e2.w) {
        return e1.w < e2.w;
    }
    if (e1.u != e2.u) {
        return e1.u < e2.u;
    }
    return e1.v < e2.v;
}

const int MAXN = 3001;
const int MAXM = 3000001;
int n, m, s;
int a[MAXM];
int b[MAXM];

bool fix[MAXN];
set<int> nodeSet;
int nodeArr[MAXN];
int cnt;

int fa1[MAXN];
int deg1[MAXN];
int fa2[MAXN];
int deg2[MAXN];

Edge edgeArr[MAXN];

ll sum;

int dist(int x, int y) {
    return abs(x - y);
}

int find(int fa[], int x) {
    if (x != fa[x]) {
        fa[x] = find(fa, fa[x]);
    }
    return fa[x];
}

void Union(int fa[], int x, int y) {
    int fx = find(fa, x);
    int fy = find(fa, y);
    if (fx != fy) {
        fa[fx] = fy;
    }
}

ll kruskal() {
    ll cost = 0;
    int edgeCnt = cnt - 1;
    sort(edgeArr + 1, edgeArr + edgeCnt + 1, EdgeCmp);
    for (int i = 1; i <= edgeCnt; i++) {
        int u = edgeArr[i].u;
        int v = edgeArr[i].v;
        int w = edgeArr[i].w;
        if (find(fa2, u) != find(fa2, v)) {
            cost += 1LL * w * 2;
            Union(fa2, u, v);
        }
    }
    return cost;
}

ll compute(int start, int end) {
    cnt = 0;
    for (int x : nodeSet) {
        nodeArr[++cnt] = x;
    }
    for (int i = 1; i <= n; i++) {
        fa2[i] = find(fa1, i);
        deg2[i] = deg1[i];
    }
    ll ans = sum;
    deg2[start]++;
    deg2[end]++;
    Union(fa2, start, end);
    for (int i = 1, p = 0; i <= cnt; i++) {
        if ((deg2[nodeArr[i]] & 1) == 1) {
            if (p == 0) {
                p = i;
            } else {
                ans += dist(nodeArr[p], nodeArr[i]);
                while (p < i) {
                    Union(fa2, nodeArr[p++], nodeArr[i]);
                }
                p = 0;
            }
        }
    }
    for (int i = 1; i <= cnt - 1; i++) {
        edgeArr[i].u = nodeArr[i];
        edgeArr[i].v = nodeArr[i + 1];
        edgeArr[i].w = nodeArr[i + 1] - nodeArr[i];
    }
    ans += kruskal();
    return ans;
}

void prepare() {
    fix[s] = true;
    nodeSet.insert(s);
    sum = 0;
    for (int i = 1; i <= n; i++) {
        fa1[i] = i;
    }
    for (int i = 1, u, v; i <= m; i++) {
        u = a[i];
        v = b[i];
        deg1[u]++;
        deg1[v]++;
        fix[u] = true;
        fix[v] = true;
        nodeSet.insert(u);
        nodeSet.insert(v);
        Union(fa1, u, v);
        sum += dist(u, v);
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> s;
    for (int i = 1; i <= m; i++) {
        cin >> a[i] >> b[i];
    }
    prepare();
    for (int i = 1; i <= n; i++) {
        if (!fix[i]) {
            nodeSet.insert(i);
        }
        cout << compute(s, i) << " ";
        if (!fix[i]) {
            nodeSet.erase(i);
        }
    }
    cout << "\n";
    return 0;
}
#endif