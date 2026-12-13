// ============================================================
// 第 187 集【挺难】边分治和边分树  ·  Code02_Cobweb1
// 题目：红黑蛛网（CF833D / 洛谷 CF833D）
//   n 个点的树，每条边有重量 w 和颜色 c（0 红 / 1 黑）。
//   点对 (x,y)（x != y）的路径上红边 r 条、黑边 b 条，
//   若 2*min(r,b) >= max(r,b) 则合法，收益 = 路径所有边权乘积。
//   打印所有合法路径收益的总乘积 mod 1e9+7，没有合法路径输出 1。
//   2 <= n <= 10^5，1 <= w <= 1e9+6
// 题目链接：https://codeforces.com/problemset/problem/833/D
// 原文件  ：src/class187/Code02_Cobweb1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Cobweb1.cpp -o Code02_1
// 说明    ：ans1 是「所有路径」的收益总乘积（按边被经过的次数算幂），
//           ans2 是「不合法路径」的收益总乘积，答案 = ans1 * ans2^(MOD-2)。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

using ll = long long;

struct Code02_Cobweb1 {

    inline static const int MAXN = 200001;
    inline static const int MOD = 1000000007;
    inline static int n, cntn;

    // 原树
    inline static int head1[MAXN];
    inline static int next1[MAXN << 1];
    inline static int to1[MAXN << 1];
    inline static int weight1[MAXN << 1];
    inline static int color1[MAXN << 1];
    inline static int cnt1;

    // 三度化之后的树
    inline static int head2[MAXN];
    inline static int next2[MAXN << 1];
    inline static int to2[MAXN << 1];
    inline static int weight2[MAXN << 1];
    inline static int color2[MAXN << 1];
    inline static int cnt2;

    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    // 重心边左侧收集：key 是「差」，path 是「乘积」
    // 红边超标看 2*red - black，黑边超标看 2*black - red
    inline static int redKey[MAXN];
    inline static ll redPath[MAXN];
    inline static int blackKey[MAXN];
    inline static ll blackPath[MAXN];
    inline static int cnta;

    inline static ll ans1, ans2;

    static ll power(ll x, ll p) {
        ll ans = 1;
        while (p != 0) {
            if ((p & 1) != 0) {
                ans = ans * x % MOD;
            }
            p >>= 1;
            x = x * x % MOD;
        }
        return ans;
    }

    static void addEdge1(int u, int v, int w, int c) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        weight1[cnt1] = w;
        color1[cnt1] = c;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v, int w, int c) {
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        weight2[cnt2] = w;
        color2[cnt2] = c;
        head2[u] = cnt2;
    }

    // 三度化：多出来的儿子挂在虚点上，虚边 weight=1、color=-1（红黑都不算）
    // 注意这里虚边权不是 0 而是 1：路径收益是乘积，不能让虚边变成 0，
    // 而它颜色是 -1，所以既不计红也不计黑。
    static void rebuild(int u, int fa) {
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

    static void getSize(int u, int fa) {
        siz[u] = 1;
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa && !vis[e >> 1]) {
                getSize(v, u);
                siz[u] += siz[v];
            }
        }
    }

    static int getCentroidEdge(int u, int fa) {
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
                int sub = v == fa ? (total - siz[u]) : siz[v];
                if (sub > best) {
                    best = sub;
                    edge = e;
                }
            }
        }
        return edge;
    }

    // 手撸快排，按 key 升序，path 跟着换
    static void sort(int* key, ll* path, int l, int r) {
        if (l >= r) return;
        int i = l, j = r, pivot = key[(l + r) >> 1];
        while (i <= j) {
            while (key[i] < pivot) i++;
            while (key[j] > pivot) j--;
            if (i <= j) {
                int tmp1 = key[i]; key[i] = key[j]; key[j] = tmp1;
                ll tmp2 = path[i]; path[i] = path[j]; path[j] = tmp2;
                i++; j--;
            }
        }
        sort(key, path, l, j);
        sort(key, path, i, r);
    }

    // 1..len 里有多少个 < num（数组已升序）
    static int lessThan(int* arr, int len, int num) {
        int l = 1, r = len, mid, ans = 0;
        while (l <= r) {
            mid = (l + r) >> 1;
            if (arr[mid] < num) {
                ans = mid;
                l = mid + 1;
            } else {
                r = mid - 1;
            }
        }
        return ans;
    }

    // 重心边左侧：只收集信息，不配对
    static void dfsLeft(int u, int fa, int red, int black, ll path) {
        if (u <= n) {
            redKey[++cnta] = 2 * red - black;
            redPath[cnta] = path;
            blackKey[cnta] = 2 * black - red;
            blackPath[cnta] = path;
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

    // 重心边右侧：每条右路径去左侧找「和它凑起来不合法」的所有路径，
    // 左侧已经按 key 升序排好、path 做了前缀积，一次二分 + 两次乘法就能把它们全乘进 ans2
    static void dfsRight(int u, int fa, int red, int black, ll path) {
        if (u <= n) {
            int r = lessThan(redKey, cnta, black - 2 * red);
            int b = lessThan(blackKey, cnta, red - 2 * black);
            if (r > 0) {
                ans2 = ans2 * power(path, r) % MOD * redPath[r] % MOD;
            }
            if (b > 0) {
                ans2 = ans2 * power(path, b) % MOD * blackPath[b] % MOD;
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

    static void calc(int edge) {
        cnta = 0;
        int v1 = to2[edge];
        dfsLeft(v1, 0, 0, 0, 1);
        sort(redKey, redPath, 1, cnta);
        sort(blackKey, blackPath, 1, cnta);
        // 前缀积：一次乘法拿到「所有合法配对路径」的收益乘积
        for (int i = 2; i <= cnta; i++) {
            redPath[i] = redPath[i - 1] * redPath[i] % MOD;
            blackPath[i] = blackPath[i - 1] * blackPath[i] % MOD;
        }
        int v2 = to2[edge ^ 1];
        int red = (color2[edge] == 0 ? 1 : 0);
        int black = (color2[edge] == 1 ? 1 : 0);
        dfsRight(v2, 0, red, black, weight2[edge] % MOD);
    }

    static void getAns2(int u) {
        int edge = getCentroidEdge(u, 0);
        if (edge > 0) {
            vis[edge >> 1] = true;
            calc(edge);
            getAns2(to2[edge]);
            getAns2(to2[edge ^ 1]);
        }
    }

    // 所有路径的收益总乘积：一条边被 siz[v]*(n-siz[v]) 条路径经过，
    // 所以这条边对总乘积贡献 w^(siz[v]*(n-siz[v]))
    static void getAns1(int u, int fa) {
        siz[u] = 1;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            int v = to1[e];
            if (v != fa) {
                getAns1(v, u);
                siz[u] += siz[v];
                ans1 = ans1 * power(weight1[e], (ll) siz[v] * (n - siz[v])) % MOD;
            }
        }
    }

};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_Cobweb1;
    cin >> C::n;
    for (int i = 1, u, v, w, c; i < C::n; i++) {
        cin >> u >> v >> w >> c;
        C::addEdge1(u, v, w, c);
        C::addEdge1(v, u, w, c);
    }
    C::cntn = C::n;
    C::cnt2 = 1;
    C::ans1 = C::ans2 = 1;
    C::getAns1(1, 0);
    C::rebuild(1, 0);
    C::getAns2(1);
    ll ans = C::ans1 * C::power(C::ans2, C::MOD - 2) % C::MOD;
    cout << ans << '\n';
    return 0;
}
