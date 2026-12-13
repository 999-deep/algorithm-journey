// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  Code06_ChengDu1
// 题目：成都七中（洛谷 P5311）
//   n 个点的树，每个点有颜色 color[i]。
//   m 次询问 l r x：只保留编号在 [l, r] 里的点，问 x 所在连通块里有几种颜色。
//   1 <= n、m <= 10^5。
// 题目链接：https://www.luogu.com.cn/problem/P5311
// 原文件  ：src/class185/Code06_ChengDu1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_ChengDu1.cpp -o Code06_ChengDu1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           主流程用迭代 dfs2/getSize2（原 java 的选择，避免爆栈）。
//           为避开 std::sort 的名字冲突，三数组手写快排改叫 sortList。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 这题不用点分树（没有修改），是「点分治 + 每层统一处理问题」：
// 对每个重心 u，把它管辖的连通块里所有点收集起来，记 (nl, nr, color)：
//   nl/nr = 这个点到 u 的路径上，编号的最小值 / 最大值
// 一个询问 (l, r, x) 能在这里被回答，当且仅当 l <= nl 且 nr <= r，
// 也就是「整条 x-u 路径都在 [l,r] 内」。
// 把点和问题都按「右端点」排序，扫的时候用树状数组维护每种颜色的
// 最左可行位置（同色只留最靠右的那个 nl），最后统计 >= l 的颜色数，
// 取所有层里的最大值就是答案。
struct Code06_ChengDu1 {

    static const int MAXN = 100001;
    inline static int n, m;
    inline static int color[MAXN];

    // 建树
    inline static int headg[MAXN];
    inline static int nxtg[MAXN << 1];
    inline static int tog[MAXN << 1];
    inline static int cntg;

    // 每个节点的问题列表
    inline static int headq[MAXN];
    inline static int nxtq[MAXN];
    inline static int ql[MAXN];
    inline static int qr[MAXN];
    inline static int qid[MAXN];
    inline static int cntq;

    // 点分治
    inline static bool vis[MAXN];
    inline static int siz[MAXN];

    // 每来到一个重心，收集节点列表：nodel/noder 是解锁条件，ncolor 是颜色
    inline static int nodel[MAXN];
    inline static int noder[MAXN];
    inline static int ncolor[MAXN];
    inline static int cntNode;

    // 每来到一个重心，收集问题列表，只收集值得讨论的问题
    inline static int quesl[MAXN];
    inline static int quesr[MAXN];
    inline static int quesid[MAXN];
    inline static int cntQues;

    // pos[v] = 颜色 v 目前最靠右的左边界；tree 是树状数组；ans 是答案
    inline static int pos[MAXN];
    inline static int tree[MAXN];
    inline static int ans[MAXN];

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stack[MAXN][5];
    inline static int u, f, nl, nr, e;
    inline static int stacksize;

    static void push(int u, int f, int nl, int nr, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = f;
        stack[stacksize][2] = nl;
        stack[stacksize][3] = nr;
        stack[stacksize][4] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stack[stacksize][0];
        f = stack[stacksize][1];
        nl = stack[stacksize][2];
        nr = stack[stacksize][3];
        e = stack[stacksize][4];
    }

    static void addEdge(int u, int v) {
        nxtg[++cntg] = headg[u];
        tog[cntg] = v;
        headg[u] = cntg;
    }

    static void addQuery(int u, int l, int r, int id) {
        nxtq[++cntq] = headq[u];
        ql[cntq] = l;
        qr[cntq] = r;
        qid[cntq] = id;
        headq[u] = cntq;
    }

    static int lowbit(int i) {
        return i & -i;
    }

    static void add(int i, int v) {
        if (i <= 0) {
            return;
        }
        while (i <= n) {
            tree[i] += v;
            i += lowbit(i);
        }
    }

    static int sum(int i) {
        int ret = 0;
        while (i > 0) {
            ret += tree[i];
            i -= lowbit(i);
        }
        return ret;
    }

    static int query(int l, int r) {
        return sum(r) - sum(l - 1);
    }

    // 找重心需要计算子树大小的递归版，java 会爆栈，C++ 不会
    static void getSize1(int u, int fa) {
        siz[u] = 1;
        for (int e = headg[u]; e > 0; e = nxtg[e]) {
            int v = tog[e];
            if (v != fa && !vis[v]) {
                getSize1(v, u);
                siz[u] += siz[v];
            }
        }
    }

    // getSize1 的迭代版
    static void getSize2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, 0, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = headg[u];
            } else {
                e = nxtg[e];
            }
            if (e != 0) {
                push(u, f, 0, 0, e);
                int v = tog[e];
                if (v != f && !vis[v]) {
                    push(v, u, 0, 0, -1);
                }
            } else {
                for (int ei = headg[u]; ei > 0; ei = nxtg[ei]) {
                    int v = tog[ei];
                    if (v != f && !vis[v]) {
                        siz[u] += siz[v];
                    }
                }
            }
        }
    }

    static int getCentroid(int u, int fa) {
        // getSize1(u, fa);
        getSize2(u, fa);
        int half = siz[u] >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = headg[u]; e > 0; e = nxtg[e]) {
                int v = tog[e];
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

    static void dfs1(int u, int fa, int nl, int nr) {
        nodel[++cntNode] = nl;
        noder[cntNode] = nr;
        ncolor[cntNode] = color[u];
        for (int ei = headq[u]; ei > 0; ei = nxtq[ei]) {
            if (ql[ei] <= nl && nr <= qr[ei]) {
                quesl[++cntQues] = ql[ei];
                quesr[cntQues] = qr[ei];
                quesid[cntQues] = qid[ei];
            }
        }
        for (int e = headg[u]; e > 0; e = nxtg[e]) {
            int v = tog[e];
            if (v != fa && !vis[v]) {
                dfs1(v, u, min(v, nl), max(v, nr));
            }
        }
    }

    // dfs1 的迭代版
    static void dfs2(int cur, int fa, int nodeMin, int nodeMax) {
        stacksize = 0;
        push(cur, fa, nodeMin, nodeMax, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                nodel[++cntNode] = nl;
                noder[cntNode] = nr;
                ncolor[cntNode] = color[u];
                for (int ei = headq[u]; ei > 0; ei = nxtq[ei]) {
                    if (ql[ei] <= nl && nr <= qr[ei]) {
                        quesl[++cntQues] = ql[ei];
                        quesr[cntQues] = qr[ei];
                        quesid[cntQues] = qid[ei];
                    }
                }
                e = headg[u];
            } else {
                e = nxtg[e];
            }
            if (e != 0) {
                push(u, f, nl, nr, e);
                int v = tog[e];
                if (v != f && !vis[v]) {
                    push(v, u, min(v, nl), max(v, nr), -1);
                }
            }
        }
    }

    // 三个数组按 ar 排序的手写快排
    static void sortList(int al[], int ar[], int ai[], int l, int r) {
        if (l >= r) {
            return;
        }
        int i = l, j = r, pivot = ar[(l + r) >> 1], tmp;
        while (i <= j) {
            while (ar[i] < pivot) i++;
            while (ar[j] > pivot) j--;
            if (i <= j) {
                tmp = al[i];
                al[i] = al[j];
                al[j] = tmp;
                tmp = ar[i];
                ar[i] = ar[j];
                ar[j] = tmp;
                tmp = ai[i];
                ai[i] = ai[j];
                ai[j] = tmp;
                i++;
                j--;
            }
        }
        sortList(al, ar, ai, l, j);
        sortList(al, ar, ai, i, r);
    }

    static void calc(int u) {
        cntNode = 0;
        cntQues = 0;
        // dfs1(u, 0, u, u);
        dfs2(u, 0, u, u);
        sortList(nodel, noder, ncolor, 1, cntNode);
        sortList(quesl, quesr, quesid, 1, cntQues);
        for (int i = 1, j = 1; i <= cntQues; i++) {
            while (j <= cntNode && noder[j] <= quesr[i]) {
                if (nodel[j] > pos[ncolor[j]]) {
                    add(pos[ncolor[j]], -1);
                    pos[ncolor[j]] = nodel[j];
                    add(pos[ncolor[j]], 1);
                }
                j++;
            }
            ans[quesid[i]] = max(ans[quesid[i]], query(quesl[i], n));
        }
        for (int i = 1; i <= cntNode; i++) {
            add(pos[ncolor[i]], -1);
            pos[ncolor[i]] = 0;
        }
    }

    static void solve(int u) {
        vis[u] = true;
        calc(u);
        for (int e = headg[u]; e > 0; e = nxtg[e]) {
            int v = tog[e];
            if (!vis[v]) {
                solve(getCentroid(v, u));
            }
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
    };
};

#ifndef NO_MAIN
int main() {
    using C = Code06_ChengDu1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::color[i] = in.nextInt();
    }
    for (int i = 1, u, v; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        C::addEdge(u, v);
        C::addEdge(v, u);
    }
    for (int i = 1, l, r, x; i <= C::m; i++) {
        l = in.nextInt();
        r = in.nextInt();
        x = in.nextInt();
        C::addQuery(x, l, r, i);
    }
    C::solve(C::getCentroid(1, 0));
    for (int i = 1; i <= C::m; i++) {
        printf("%d\n", C::ans[i]);
    }
    return 0;
}
#endif
