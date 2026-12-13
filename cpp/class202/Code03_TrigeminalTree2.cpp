// ============================================================
// 第 202 集【挺难】动态树LCT · Code03_TrigeminalTree2
// 题目：三叉神经树 · 洛谷 P4332 [SHOI2014]
// 题目链接：https://www.luogu.com.cn/problem/P4332
// 原文件  ：src/class202/Code03_TrigeminalTree2.java
//            （该文件里是作者注释掉的 C++ 版本，此处整理成合法 cpp）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TrigeminalTree2.cpp -o Code03b
// 说明    ：与 Code03_TrigeminalTree1.cpp 逻辑完全一样，只是全局数组 + 自由函数
//            的写法，作者原版。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 500001;
const int MAXT = MAXN * 3;
int n, q;

int parent[MAXT];

int que[MAXT];
int degree[MAXN];

int fa[MAXN];
int ls[MAXN];
int rs[MAXN];

int cnt[MAXN];
int sig[MAXT];

int stop1[MAXN];
int stop2[MAXN];

bool tag[MAXN];
int sta[MAXN];

int ans;

void up(int x) {
    stop1[x] = stop1[rs[x]];
    if (stop1[x] == 0 && cnt[x] != 1) {
        stop1[x] = x;
    }
    if (stop1[x] == 0) {
        stop1[x] = stop1[ls[x]];
    }
    stop2[x] = stop2[rs[x]];
    if (stop2[x] == 0 && cnt[x] != 2) {
        stop2[x] = x;
    }
    if (stop2[x] == 0) {
        stop2[x] = stop2[ls[x]];
    }
}

void effect(int x) {
    if (x != 0) {
        cnt[x] ^= 3;
        swap(stop1[x], stop2[x]);
        tag[x] = !tag[x];
    }
}

bool isroot(int x) {
    return ls[fa[x]] != x && rs[fa[x]] != x;
}

int lr(int x) {
    return ls[fa[x]] == x ? 0 : 1;
}

void down(int x) {
    if (tag[x]) {
        effect(ls[x]);
        effect(rs[x]);
        tag[x] = false;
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
    // 局部 siz 是栈顶指针，与全局数组不冲突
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

void change(int x) {
    sig[x] ^= 1;
    int delta = sig[x] == 1 ? 1 : -1;
    x = parent[x];
    access(x);
    splay(x);
    int stop = delta == 1 ? stop1[x] : stop2[x];
    if (stop != 0) {
        splay(stop);
        effect(rs[stop]);
        cnt[stop] += delta;
        up(stop);
    } else {
        effect(x);
        ans ^= 1;
    }
}

int get01(int x) {
    if (x <= n) {
        return cnt[x] <= 1 ? 0 : 1;
    } else {
        return sig[x];
    }
}

void topo() {
    for (int i = 1; i <= n; i++) {
        degree[i] = 3;
    }
    int l = 1, r = 0;
    for (int i = n + 1; i <= 3 * n + 1; i++) {
        que[++r] = i;
    }
    while (l <= r) {
        int x = que[l++];
        if (x <= n) {
            up(x);
        }
        int p = parent[x];
        if (p != 0) {
            cnt[p] += get01(x);
            if (--degree[p] == 0) {
                que[++r] = p;
            }
        }
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1, x; i <= n; i++) {
        for (int j = 1; j <= 3; j++) {
            cin >> x;
            parent[x] = i;
            if (x <= n) {
                fa[x] = i;
            }
        }
    }
    for (int i = n + 1; i <= 3 * n + 1; i++) {
        cin >> sig[i];
    }
    topo();
    ans = get01(1);
    cin >> q;
    for (int i = 1, x; i <= q; i++) {
        cin >> x;
        change(x);
        cout << ans << "\n";
    }
    return 0;
}
#endif