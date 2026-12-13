// ============================================================
// 第 187 集【挺难】边分治和边分树  ·  Code02_Cobweb2
// 题目：红黑蛛网（CF833D / 洛谷 CF833D）
//   n 个点的树，每条边有重量 w 和颜色 c（0 红 / 1 黑）。
//   点对 (x,y)（x != y）的路径上红边 r 条、黑边 b 条，
//   若 2*min(r,b) >= max(r,b) 则合法，收益 = 路径所有边权乘积。
//   打印所有合法路径收益的总乘积 mod 1e9+7，没有合法路径输出 1。
//   2 <= n <= 10^5，1 <= w <= 1e9+6
// 题目链接：https://codeforces.com/problemset/problem/833/D
// 原文件  ：src/class187/Code02_Cobweb2.java
//           （原文件里整段是注释掉的 C++ 代码，这里整理成可编译的 .cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Cobweb2.cpp -o Code02_2
// 说明    ：作者的 C++ 版，递归实现（java 的 Code02_Cobweb1 也是递归，逻辑一样）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Node {
    int key;
    ll path;
};

bool NodeCmp(const Node& x, const Node& y) {
    return x.key < y.key;
}

const int MAXN = 200001;
const int MOD = 1000000007;
int n, cntn;

// 原树
int head1[MAXN];
int next1[MAXN << 1];
int to1[MAXN << 1];
int weight1[MAXN << 1];
int color1[MAXN << 1];
int cnt1;

// 三度化之后的树
int head2[MAXN];
int next2[MAXN << 1];
int to2[MAXN << 1];
int weight2[MAXN << 1];
int color2[MAXN << 1];
int cnt2;

bool vis[MAXN];
int siz[MAXN];

Node redArr[MAXN];
Node blackArr[MAXN];
int cnta;

ll ans1, ans2;

ll power(ll x, ll p) {
    ll ans = 1;
    x %= MOD;
    while (p != 0) {
        if (p & 1) {
            ans = ans * x % MOD;
        }
        p >>= 1;
        x = x * x % MOD;
    }
    return ans;
}

void addEdge1(int u, int v, int w, int c) {
    next1[++cnt1] = head1[u];
    to1[cnt1] = v;
    weight1[cnt1] = w;
    color1[cnt1] = c;
    head1[u] = cnt1;
}

void addEdge2(int u, int v, int w, int c) {
    next2[++cnt2] = head2[u];
    to2[cnt2] = v;
    weight2[cnt2] = w;
    color2[cnt2] = c;
    head2[u] = cnt2;
}

// 三度化，虚边 weight=1、color=-1
void rebuild(int u, int fa) {
    int last = 0;
    for (int e = head1[u]; e > 0; e = next1[e]) {
        int v = to1[e];
        int w = weight1[e];
        int c = color1[e];
        if (v != fa) {
            if (last == 0) {
                last = u;
                addEdge2(u, v, w, c);
                addEdge2(v, u, w, c);
            } else {
                int add = ++cntn;
                addEdge2(last, add, 1, -1);
                addEdge2(add, last, 1, -1);
                addEdge2(add, v, w, c);
                addEdge2(v, add, w, c);
                last = add;
            }
            rebuild(v, u);
        }
    }
}

void getSize(int u, int fa) {
    siz[u] = 1;
    for (int e = head2[u]; e > 0; e = next2[e]) {
        int v = to2[e];
        if (v != fa && !vis[e >> 1]) {
            getSize(v, u);
            siz[u] += siz[v];
        }
    }
}

int getCentroidEdge(int u, int fa) {
    getSize(u, fa);
    int total = siz[u];
    int half = total >> 1;
    bool find = false;
    while (!find) {
        find = true;
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa && !vis[e >> 1] && siz[v] > half) {
                fa = u;
                u = v;
                find = false;
                break;
            }
        }
    }
    int best = 0, edge = 0;
    for (int e = head2[u]; e > 0; e = next2[e]) {
        if (!vis[e >> 1]) {
            int v = to2[e];
            int sub = (v == fa ? (total - siz[u]) : siz[v]);
            if (sub > best) {
                best = sub;
                edge = e;
            }
        }
    }
    return edge;
}

// 1..len 里有多少个 key < num
int lessThan(Node arr[], int len, int num) {
    int l = 1, r = len, mid, ans = 0;
    while (l <= r) {
        mid = (l + r) >> 1;
        if (arr[mid].key < num) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return ans;
}

void dfsLeft(int u, int fa, int red, int black, ll path) {
    if (u <= n) {
        redArr[++cnta] = { 2 * red - black, path };
        blackArr[cnta] = { 2 * black - red, path };
    }
    for (int e = head2[u]; e > 0; e = next2[e]) {
        int v = to2[e];
        if (v != fa && !vis[e >> 1]) {
            int nextRed = red + (color2[e] == 0 ? 1 : 0);
            int nextBlack = black + (color2[e] == 1 ? 1 : 0);
            dfsLeft(v, u, nextRed, nextBlack, path * weight2[e] % MOD);
        }
    }
}

void dfsRight(int u, int fa, int red, int black, ll path) {
    if (u <= n) {
        int r = lessThan(redArr, cnta, black - 2 * red);
        int b = lessThan(blackArr, cnta, red - 2 * black);
        if (r > 0) {
            ans2 = ans2 * power(path, r) % MOD * redArr[r].path % MOD;
        }
        if (b > 0) {
            ans2 = ans2 * power(path, b) % MOD * blackArr[b].path % MOD;
        }
    }
    for (int e = head2[u]; e > 0; e = next2[e]) {
        int v = to2[e];
        if (v != fa && !vis[e >> 1]) {
            int nextRed = red + (color2[e] == 0 ? 1 : 0);
            int nextBlack = black + (color2[e] == 1 ? 1 : 0);
            dfsRight(v, u, nextRed, nextBlack, path * weight2[e] % MOD);
        }
    }
}

void calc(int edge) {
    cnta = 0;
    int v1 = to2[edge];
    dfsLeft(v1, 0, 0, 0, 1);
    sort(redArr + 1, redArr + cnta + 1, NodeCmp);
    sort(blackArr + 1, blackArr + cnta + 1, NodeCmp);
    for (int i = 2; i <= cnta; i++) {
        redArr[i].path = redArr[i - 1].path * redArr[i].path % MOD;
        blackArr[i].path = blackArr[i - 1].path * blackArr[i].path % MOD;
    }
    int v2 = to2[edge ^ 1];
    int red = (color2[edge] == 0 ? 1 : 0);
    int black = (color2[edge] == 1 ? 1 : 0);
    dfsRight(v2, 0, red, black, weight2[edge] % MOD);
}

void getAns2(int u) {
    int edge = getCentroidEdge(u, 0);
    if (edge > 0) {
        vis[edge >> 1] = true;
        calc(edge);
        getAns2(to2[edge]);
        getAns2(to2[edge ^ 1]);
    }
}

// 所有路径的收益总乘积
void getAns1(int u, int fa) {
    siz[u] = 1;
    for (int e = head1[u]; e > 0; e = next1[e]) {
        int v = to1[e];
        if (v != fa) {
            getAns1(v, u);
            siz[u] += siz[v];
            ans1 = ans1 * power(weight1[e], 1LL * siz[v] * (n - siz[v])) % MOD;
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1, u, v, w, c; i < n; i++) {
        cin >> u >> v >> w >> c;
        addEdge1(u, v, w, c);
        addEdge1(v, u, w, c);
    }
    cntn = n;
    cnt2 = 1;
    ans1 = ans2 = 1;
    getAns1(1, 0);
    rebuild(1, 0);
    getAns2(1);
    ll ans = ans1 * power(ans2, MOD - 2) % MOD;
    cout << ans << '\n';
    return 0;
}