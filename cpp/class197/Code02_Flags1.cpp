// ============================================================
// 第 197 集【挺难】2-SAT与优化建图的更多题目  ·  Code02_Flags1
// 题目：旗帜（AtCoder ARC069 D - Flags）
//    n 面旗，第 i 面可以立在 a[i] 或 b[i]（必须二选一）。
//    求「任意两面旗的最小距离」的最大值。
// 题目链接：https://www.luogu.com.cn/problem/AT_arc069_d
//          https://atcoder.jp/contests/arc069/tasks/arc069_d
// 原文件  ：src/class197/Code02_Flags1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Flags1.cpp -o Code02
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//          二分距离 d；变量 x[i]=true 表示第 i 面旗放 a[i]。
//          所有地点排序后，「距离 < d 的一对位置不能同时被选」=>
//          对每个位置 i，向它左边/右边距离 < d 的所有位置连边，
//          用「线段树优化建图」把 O(n^2) 条边压成 O(n log n)。
// 递归    ：tarjan 保留作者的递归写法，n=10^4 最深约 3×10^4 层（实测 29227 层）。
//          Linux 评测机默认栈 8MB，够用；Windows 本地默认栈只有 1MB，
//          满数据压测请加 -Wl,--stack,268435456，否则会 0xC00000FD（栈溢出）。
//          这里没有擅自改成迭代版，就是为了跟原代码对得上。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 所在的地点 pos、决定的编号 xid
struct Node {
    int pos, xid;
};

bool NodeCmp(const Node& a, const Node& b) {
    if (a.pos != b.pos) {
        return a.pos < b.pos;
    }
    return a.xid < b.xid;
}

// 保留原 Java 类名
struct Code02_Flags1 {

    static const int MAXN = 10001;
    static const int MAXT = 100001;
    static const int MAXE = 1000001;

    inline static int n, k;

    inline static int a[MAXN];
    inline static int b[MAXN];

    inline static Node arr[MAXN << 1];

    // 线段树优化建图：ls 左儿子、rs 右儿子，root 是树根
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int root;
    inline static int cntt;

    inline static int head[MAXT];
    inline static int nxt[MAXE];
    inline static int to[MAXE];
    inline static int cntg;

    inline static int dfn[MAXT];
    inline static int low[MAXT];
    inline static int cntd;

    inline static int sta[MAXT];
    inline static int top;

    inline static int belong[MAXT];
    inline static int sccCnt;

    // 第一个 pos >= num 的下标，找不到返回 k+1
    static int kth(int num) {
        int l = 1, r = k, mid, ans = k + 1;
        while (l <= r) {
            mid = (l + r) >> 1;
            if (arr[mid].pos >= num) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // 递归深度 = 线段树高度 O(log k)，安全
    static void tarjan(int u) {
        dfn[u] = low[u] = ++cntd;
        sta[++top] = u;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (dfn[v] == 0) {
                tarjan(v);
                low[u] = min(low[u], low[v]);
            } else {
                if (belong[v] == 0) {
                    low[u] = min(low[u], dfn[v]);
                }
            }
        }
        if (dfn[u] == low[u]) {
            sccCnt++;
            int pop;
            do {
                pop = sta[top--];
                belong[pop] = sccCnt;
            } while (pop != u);
        }
    }

    // i 与 i+n 是同一面旗的两个选择
    static int other(int i) {
        return i <= n ? i + n : i - n;
    }

    // 线段树每个节点代表一个位置区间，节点 i -> 左右儿子
    // 于是「点 x -> 区间」只需要 x -> O(log) 个树节点
    static int build(int l, int r) {
        int rt;
        if (l == r) {
            // 叶子是「某个位置被选中」这个决定的反面
            rt = other(arr[l].xid);
        } else {
            rt = ++cntt;
            int mid = (l + r) >> 1;
            ls[rt] = build(l, mid);
            rs[rt] = build(mid + 1, r);
            addEdge(rt, ls[rt]);
            addEdge(rt, rs[rt]);
        }
        return rt;
    }

    // 决定 xid 为真 => 区间 [jobl, jobr] 里的决定全部为假
    static void xToRange(int xid, int jobl, int jobr, int l, int r, int i) {
        if (jobl > jobr) {
            return;
        }
        if (jobl <= l && r <= jobr) {
            addEdge(xid, i);
        } else {
            int mid = (l + r) >> 1;
            if (jobl <= mid) {
                xToRange(xid, jobl, jobr, l, mid, ls[i]);
            }
            if (jobr > mid) {
                xToRange(xid, jobl, jobr, mid + 1, r, rs[i]);
            }
        }
    }

    static void buildGraph(int d) {
        cntt = k;
        root = build(1, k);
        for (int i = 1; i <= k; i++) {
            int pos = arr[i].pos;
            // 距离 < d 的左边界：pos - d + 1，右边界：pos + d - 1
            int l = kth(pos - d + 1);
            int r = kth(pos + d) - 1;
            int x = arr[i].xid;
            xToRange(x, l, i - 1, 1, k, root);
            xToRange(x, i + 1, r, 1, k, root);
        }
    }

    static void clear() {
        for (int i = 1; i <= cntt; i++) {
            head[i] = dfn[i] = belong[i] = 0;
        }
        cntt = cntg = cntd = top = sccCnt = 0;
    }

    static bool check(int d) {
        buildGraph(d);
        for (int i = 1; i <= n << 1; i++) {
            if (dfn[i] == 0) {
                tarjan(i);
            }
        }
        bool check = true;
        for (int i = 1; i <= n; i++) {
            if (belong[i] == belong[i + n]) {
                check = false;
                break;
            }
        }
        clear();
        return check;
    }

    static int compute() {
        for (int i = 1; i <= n; i++) {
            arr[i].pos = a[i];
            arr[i].xid = i;
            arr[i + n].pos = b[i];
            arr[i + n].xid = i + n;
        }
        k = n << 1;
        sort(arr + 1, arr + k + 1, NodeCmp);
        int l = 0, r = arr[k].pos, d, ans = 0;
        // 可行性关于 d 单调：能放下 d，就能放下更小的
        while (l <= r) {
            d = (l + r) >> 1;
            if (check(d)) {
                ans = d;
                l = d + 1;
            } else {
                r = d - 1;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_Flags1;
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::a[i] >> C::b[i];
    }
    int ans = C::compute();
    cout << ans << "\n";
    return 0;
}
#endif