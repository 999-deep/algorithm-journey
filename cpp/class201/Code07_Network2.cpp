// ============================================================
// 第 201 集【挺难】Link-Cut Tree（动态树）  ·  Code07_Network2
// 题目：网络 · 洛谷 P2173 [ZJOI2012] 网络
//   和 Code07_Network1 同一道题、同一套逻辑：
//   Network1 是 java 版（类 + 静态数组 + HashMap<Long,Integer>），
//   Network2 是作者给的 C++ 版（全局数组 + 自由函数 + map<pair<int,int>,int>）。
//   原 java 文件里这段 C++ 整段被 // 注掉了，这里恢复成能直接编译的 cpp。
// 题目链接：https://www.luogu.com.cn/problem/P2173
// 原文件  ：src/class201/Code07_Network2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_Network2.cpp -o Code07_Network2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

const int MAXN = 100001;
int n, m, C, q;

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];
int sta[MAXN];
bool rev[MAXN];

int arr[MAXN];
int maxv[MAXN];

int nodeDegree[MAXN];
map<pair<int, int>, int> edgeColor;

void up(int x) {
    maxv[x] = max(max(maxv[ls[x]], maxv[rs[x]]), arr[x]);
}

bool isroot(int x) {
    return ls[fa[x]] != x && rs[fa[x]] != x;
}

int lr(int x) {
    return ls[fa[x]] == x ? 0 : 1;
}

void reverse(int x) {
    if (x != 0) {
        swap(ls[x], rs[x]);
        rev[x] = !rev[x];
    }
}

void down(int x) {
    if (rev[x]) {
        reverse(ls[x]);
        reverse(rs[x]);
        rev[x] = false;
    }
}

void rotate(int x) {
    int f = fa[x], g = fa[f];
    if (lr(x) == 0) {
        ls[f] = rs[x];
        if (ls[f] != 0) {
            fa[ls[f]] = f;
        }
        rs[x] = f;
    } else {
        rs[f] = ls[x];
        if (rs[f] != 0) {
            fa[rs[f]] = f;
        }
        ls[x] = f;
    }
    if (!isroot(f)) {
        if (lr(f) == 0) {
            ls[g] = x;
        } else {
            rs[g] = x;
        }
    }
    fa[f] = x;
    fa[x] = g;
    up(f);
    up(x);
}

void splay(int x) {
    int siz = 0;
    sta[++siz] = x;
    for (int y = x; !isroot(y); y = fa[y]) {
        sta[++siz] = fa[y];
    }
    while (siz != 0) {
        down(sta[siz--]);
    }
    while (!isroot(x)) {
        int f = fa[x];
        if (!isroot(f)) {
            if (lr(x) == lr(f)) {
                rotate(f);
            } else {
                rotate(x);
            }
        }
        rotate(x);
    }
}

void access(int x) {
    for (int y = 0; x != 0; y = x, x = fa[x]) {
        splay(x);
        rs[x] = y;
        up(x);
    }
}

void makeroot(int x) {
    access(x);
    splay(x);
    reverse(x);
}

int findroot(int x) {
    access(x);
    splay(x);
    down(x);
    while (ls[x] != 0) {
        x = ls[x];
        down(x);
    }
    splay(x);
    return x;
}

void split(int x, int y) {
    makeroot(x);
    access(y);
    splay(y);
}

void link(int x, int y) {
    makeroot(x);
    if (findroot(y) != x) {
        fa[x] = y;
    }
}

void cut(int x, int y) {
    makeroot(x);
    if (findroot(y) == x && fa[y] == x && ls[y] == 0 && rs[x] == y) {
        fa[y] = rs[x] = 0;
        up(x);
    }
}

int node(int c, int x) {
    return c * n + x;
}

pair<int, int> edge(int x, int y) {
    int a = min(x, y);
    int b = max(x, y);
    return {a, b};
}

void connect(int c, int x, int y) {
    int u = node(c, x);
    int v = node(c, y);
    nodeDegree[u]++;
    nodeDegree[v]++;
    link(u, v);
    edgeColor[edge(x, y)] = c;
}

void disconnect(int c, int x, int y) {
    int u = node(c, x);
    int v = node(c, y);
    nodeDegree[u]--;
    nodeDegree[v]--;
    cut(u, v);
    edgeColor.erase(edge(x, y));
}

void updateNode(int x, int v) {
    for (int c = 0; c < C; c++) {
        int cur = node(c, x);
        splay(cur);
        arr[cur] = v;
        up(cur);
    }
}

int updateEdge(int x, int y, int c) {
    auto it = edgeColor.find(edge(x, y));
    if (it == edgeColor.end()) {
        return 3;
    }
    int p = it->second;
    if (p == c) {
        return 4;
    }
    if (nodeDegree[node(c, x)] >= 2 || nodeDegree[node(c, y)] >= 2) {
        return 1;
    }
    if (findroot(node(c, x)) == findroot(node(c, y))) {
        return 2;
    }
    disconnect(p, x, y);
    connect(c, x, y);
    return 4;
}

int query(int c, int x, int y) {
    int u = node(c, x);
    int v = node(c, y);
    if (findroot(u) != findroot(v)) {
        return -1;
    }
    split(u, v);
    return maxv[v];
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> C >> q;
    for (int i = 1, v; i <= n; i++) {
        cin >> v;
        for (int c = 0; c < C; c++) {
            int cur = node(c, i);
            arr[cur] = v;
            maxv[cur] = v;
        }
    }
    for (int i = 1, x, y, c; i <= m; i++) {
        cin >> x >> y >> c;
        connect(c, x, y);
    }
    for (int i = 1, op, x, y, c; i <= q; i++) {
        cin >> op;
        if (op == 0) {
            cin >> x >> y;
            updateNode(x, y);
        } else if (op == 1) {
            cin >> x >> y >> c;
            int ans = updateEdge(x, y, c);
            if (ans == 1) {
                cout << "Error 1." << "\n";
            }
            if (ans == 2) {
                cout << "Error 2." << "\n";
            }
            if (ans == 3) {
                cout << "No such edge." << "\n";
            }
            if (ans == 4) {
                cout << "Success." << "\n";
            }
        } else {
            cin >> c >> x >> y;
            cout << query(c, x, y) << "\n";
        }
    }
    return 0;
}
#endif