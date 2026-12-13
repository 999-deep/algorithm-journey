// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  Code07_HideSeek1
// 题目：捉迷藏（洛谷 P2056）
//   n 个点的树，所有点一开始都是黑色。
//   m 次操作：C x 翻转 x 的颜色；G 问「最远的两个黑点」的距离。
//   如果黑点不足 2 个，输出「黑点数 - 1」。
//   1 <= n <= 10^5，1 <= m <= 2*10^5。
// 题目链接：https://www.luogu.com.cn/problem/P2056
// 原文件  ：src/class185/Code07_HideSeek1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_HideSeek1.cpp -o Code07_HideSeek1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           重链剖分求 LCA 拿距离，点分树上用「可删堆」维护三级最大值：
//           每个重心 u 一个 sonMax[u]（每个儿子子树取最远黑点距离，自己黑则加 0），
//           全局 maxDist 收每个 u 的最大两个，答案就是 maxDist 的最大值。
//           注意原版名字是反的：on(x) 表示把 x 变黑、off(x) 表示把 x 变白。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code07_HideSeek1 {

    // 支持删除的最大堆（两堆懒删除）
    struct Set {
        priority_queue<int> addHeap;
        priority_queue<int> delHeap;

        void clean() {
            while (!delHeap.empty() && !addHeap.empty() && delHeap.top() == addHeap.top()) {
                addHeap.pop();
                delHeap.pop();
            }
        }

        int popHead() {
            int ans = addHeap.top();
            addHeap.pop();
            clean();
            return ans;
        }

        int size() {
            return (int) addHeap.size() - (int) delHeap.size();
        }

        void add(int v) {
            addHeap.push(v);
        }

        void del(int v) {
            delHeap.push(v);
            clean();
        }

        int first() {
            return addHeap.top();
        }

        int second() {
            int a = popHead();
            int b = first();
            add(a);
            return b;
        }
    };

    static const int MAXN = 100001;
    inline static int n, m;
    inline static bool black[MAXN];

    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int cntg;

    inline static int fa[MAXN];
    inline static int dep[MAXN];
    inline static int siz[MAXN];
    inline static int son[MAXN];
    inline static int top_[MAXN];

    inline static bool vis[MAXN];
    inline static int centfa[MAXN];

    // distFa[u] : u 的连通区里，每个黑点到上级重心的距离，组成的集合
    // sonMax[u] : u 的每个儿子连通区里，都选一个最远的黑点，到 u 的最大距离，组成的集合
    //             如果 u 自己是黑点，那么 0 要加入集合
    // maxDist   : 每个重心在连通区里，选两个最远黑点的最大距离，作为自己的答案，放入全局集合
    inline static Set distFa[MAXN];
    inline static Set sonMax[MAXN];
    inline static Set maxDist;

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stack_[MAXN][4];
    inline static int u_, f_, t_, e_;
    inline static int stacksize;

    static void push(int u, int f, int t, int e) {
        stack_[stacksize][0] = u;
        stack_[stacksize][1] = f;
        stack_[stacksize][2] = t;
        stack_[stacksize][3] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u_ = stack_[stacksize][0];
        f_ = stack_[stacksize][1];
        t_ = stack_[stacksize][2];
        e_ = stack_[stacksize][3];
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 重链剖分收集信息递归版，java 会爆栈，C++ 不会
    static void dfs1(int u, int f) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        siz[u] = 1;
        for (int e = head[u], v; e > 0; e = nxt[e]) {
            v = to[e];
            if (v != f) {
                dfs1(v, u);
            }
        }
        for (int ei = head[u], v; ei > 0; ei = nxt[ei]) {
            v = to[ei];
            if (v != f) {
                siz[u] += siz[v];
                if (son[u] == 0 || siz[son[u]] < siz[v]) {
                    son[u] = v;
                }
            }
        }
    }

    // 根据重儿子剖分的递归版，java 会爆栈，C++ 不会
    static void dfs2(int u, int t) {
        top_[u] = t;
        if (son[u] == 0) {
            return;
        }
        dfs2(son[u], t);
        for (int e = head[u], v; e > 0; e = nxt[e]) {
            v = to[e];
            if (v != fa[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
    }

    // dfs1 改成迭代版
    static void dfs3(int cur, int father) {
        stacksize = 0;
        push(cur, father, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e_ == -1) {
                fa[u_] = f_;
                dep[u_] = dep[f_] + 1;
                siz[u_] = 1;
                e_ = head[u_];
            } else {
                e_ = nxt[e_];
            }
            if (e_ != 0) {
                push(u_, f_, 0, e_);
                int v = to[e_];
                if (v != f_) {
                    push(v, u_, 0, -1);
                }
            } else {
                for (int ei = head[u_]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != f_) {
                        siz[u_] += siz[v];
                        if (son[u_] == 0 || siz[son[u_]] < siz[v]) {
                            son[u_] = v;
                        }
                    }
                }
            }
        }
    }

    // dfs2 改成迭代版
    static void dfs4(int cur, int tag) {
        stacksize = 0;
        push(cur, 0, tag, -1);
        while (stacksize > 0) {
            pop();
            if (e_ == -1) {
                top_[u_] = t_;
                if (son[u_] == 0) {
                    continue;
                }
                push(u_, 0, t_, -2);
                push(son[u_], 0, t_, -1);
                continue;
            } else if (e_ == -2) {
                e_ = head[u_];
            } else {
                e_ = nxt[e_];
            }
            if (e_ != 0) {
                push(u_, 0, t_, e_);
                int v = to[e_];
                if (v != fa[u_] && v != son[u_]) {
                    push(v, 0, v, -1);
                }
            }
        }
    }

    // getSize1 的迭代版
    static void getSize2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e_ == -1) {
                siz[u_] = 1;
                e_ = head[u_];
            } else {
                e_ = nxt[e_];
            }
            if (e_ != 0) {
                push(u_, f_, 0, e_);
                int v = to[e_];
                if (v != f_ && !vis[v]) {
                    push(v, u_, 0, -1);
                }
            } else {
                for (int ei = head[u_]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != f_ && !vis[v]) {
                        siz[u_] += siz[v];
                    }
                }
            }
        }
    }

    static int getLca(int a, int b) {
        while (top_[a] != top_[b]) {
            if (dep[top_[a]] <= dep[top_[b]]) {
                b = fa[top_[b]];
            } else {
                a = fa[top_[a]];
            }
        }
        return dep[a] <= dep[b] ? a : b;
    }

    static int getDist(int x, int y) {
        return dep[x] + dep[y] - (dep[getLca(x, y)] << 1);
    }

    static int getCentroid(int u, int fa) {
        getSize2(u, fa);
        int half = siz[u] >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
                if (v != fa && !vis[v] && siz[v] > half) {
                    fa = u;
                    u = v;
                    find = false;
                    break;
                }
            }
        }
        return u;
    }

    static void centroidTree(int u, int fa) {
        centfa[u] = fa;
        vis[u] = true;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                centroidTree(getCentroid(v, u), u);
            }
        }
    }

    static void addAns(int x) {
        if (sonMax[x].size() >= 2) {
            maxDist.add(sonMax[x].first() + sonMax[x].second());
        }
    }

    static void delAns(int x) {
        if (sonMax[x].size() >= 2) {
            maxDist.del(sonMax[x].first() + sonMax[x].second());
        }
    }

    // 注意：on(x) 是把 x 变成白色（从黑点集合里删掉），off(x) 是变回黑色
    static void on(int x) {
        delAns(x);
        sonMax[x].del(0);
        addAns(x);
        for (int u = x, fa = centfa[u]; fa > 0; u = fa, fa = centfa[u]) {
            delAns(fa);
            sonMax[fa].del(distFa[u].first());
            distFa[u].del(getDist(x, fa));
            if (distFa[u].size() > 0) {
                sonMax[fa].add(distFa[u].first());
            }
            addAns(fa);
        }
    }

    static void off(int x) {
        delAns(x);
        sonMax[x].add(0);
        addAns(x);
        for (int u = x, fa = centfa[u]; fa > 0; u = fa, fa = centfa[u]) {
            delAns(fa);
            if (distFa[u].size() > 0) {
                sonMax[fa].del(distFa[u].first());
            }
            distFa[u].add(getDist(x, fa));
            sonMax[fa].add(distFa[u].first());
            addAns(fa);
        }
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            black[i] = true;
        }
        for (int i = 1; i <= n; i++) {
            for (int u = i, fa = centfa[u]; fa > 0; u = fa, fa = centfa[u]) {
                distFa[u].add(getDist(i, fa));
            }
        }
        for (int i = 1; i <= n; i++) {
            sonMax[i].add(0);
            if (centfa[i] > 0) {
                sonMax[centfa[i]].add(distFa[i].first());
            }
        }
        for (int i = 1; i <= n; i++) {
            addAns(i);
        }
    }

    // 读写工具类
    struct FastReader {
        static const int BUFFER_SIZE = 1 << 16;
        char buffer[BUFFER_SIZE];
        int ptr = 0, len = 0;

        int readByte() {
            if (ptr >= len) {
                len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
                ptr = 0;
                if (len <= 0) {
                    return -1;
                }
            }
            return (unsigned char) buffer[ptr++];
        }

        int nextInt() {
            int c;
            do {
                c = readByte();
            } while (c != -1 && c <= ' ');
            bool neg = false;
            if (c == '-') {
                neg = true;
                c = readByte();
            }
            int val = 0;
            while (c != -1 && c > ' ') {
                val = val * 10 + (c - '0');
                c = readByte();
            }
            return neg ? -val : val;
        }

        char nextChar() {
            int c;
            do {
                c = readByte();
                if (c == -1) {
                    return 0;
                }
            } while (c <= ' ');
            char ans = 0;
            while (c != -1 && c > ' ') {
                ans = (char) c;
                c = readByte();
            }
            return ans;
        }
    };
};

#ifndef NO_MAIN
int main() {
    using C = Code07_HideSeek1;
    C::FastReader in;
    C::n = in.nextInt();
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    // dfs1(1, 0); dfs2(1, 1);
    C::dfs3(1, 0);
    C::dfs4(1, 1);
    C::centroidTree(C::getCentroid(1, 0), 0);
    C::prepare();
    C::m = in.nextInt();
    int blackCnt = C::n;
    for (int i = 1, x; i <= C::m; i++) {
        char op = in.nextChar();
        if (op == 'C') {
            x = in.nextInt();
            C::black[x] = !C::black[x];
            if (C::black[x]) {
                C::off(x);
                blackCnt++;
            } else {
                C::on(x);
                blackCnt--;
            }
        } else {
            if (blackCnt <= 1) {
                printf("%d\n", blackCnt - 1);
            } else {
                printf("%d\n", C::maxDist.first());
            }
        }
    }
    return 0;
}
#endif
