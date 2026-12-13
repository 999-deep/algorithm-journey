// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  Code06_ChengDu2
// 题目：成都七中（洛谷 P5311）
// 说明：同一道题的「C++ 直译版」——全局数组 + Node / Ques 结构体 + cin/cout，
//       排序直接用 std::sort，和 Code06_ChengDu1（struct 封装 + FastReader +
//       三数组手写快排）对照着看。
// 题目链接：https://www.luogu.com.cn/problem/P5311
// 原文件  ：src/class185/Code06_ChengDu2.java（原作者的 C++ 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_ChengDu2.cpp -o Code06_ChengDu2
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 点：nodel/noder 是到重心路径上编号的最小/最大值，ncolor 是颜色
struct Node {
    int l, r, color;
};

// 问题：l r 是查询区间，qid 是原问题编号
struct Ques {
    int l, r, qid;
};

bool NodeCmp(Node x, Node y) {
    return x.r < y.r;
}

bool QuesCmp(Ques x, Ques y) {
    return x.r < y.r;
}

const int MAXN = 100001;
int n, m;
int color[MAXN];

// 建树
int headg[MAXN];
int nxtg[MAXN << 1];
int tog[MAXN << 1];
int cntg;

// 每个节点的问题列表
int headq[MAXN];
int nxtq[MAXN];
int ql[MAXN];
int qr[MAXN];
int qid[MAXN];
int cntq;

// 点分治
bool vis[MAXN];
int siz[MAXN];

// 每来到一个重心，收集节点列表
Node arrNode[MAXN];
int cntNode;

// 每来到一个重心，收集问题列表
Ques arrQues[MAXN];
int cntQues;

// pos[v] = 颜色 v 目前最靠右的左边界
int pos[MAXN];
int tree[MAXN];
int ans[MAXN];

// 讲解118，递归函数改成迭代所需要的栈
int stack_[MAXN][5];
int u_, f_, nl_, nr_, e_;
int stacksize;

void push(int u, int f, int nl, int nr, int e) {
    stack_[stacksize][0] = u;
    stack_[stacksize][1] = f;
    stack_[stacksize][2] = nl;
    stack_[stacksize][3] = nr;
    stack_[stacksize][4] = e;
    stacksize++;
}

void pop() {
    --stacksize;
    u_ = stack_[stacksize][0];
    f_ = stack_[stacksize][1];
    nl_ = stack_[stacksize][2];
    nr_ = stack_[stacksize][3];
    e_ = stack_[stacksize][4];
}

void addEdge(int u, int v) {
    nxtg[++cntg] = headg[u];
    tog[cntg] = v;
    headg[u] = cntg;
}

void addQuery(int u, int l, int r, int id) {
    nxtq[++cntq] = headq[u];
    ql[cntq] = l;
    qr[cntq] = r;
    qid[cntq] = id;
    headq[u] = cntq;
}

int lowbit(int i) {
    return i & -i;
}

void add(int i, int v) {
    if (i <= 0) {
        return;
    }
    while (i <= n) {
        tree[i] += v;
        i += lowbit(i);
    }
}

int sum(int i) {
    int ret = 0;
    while (i > 0) {
        ret += tree[i];
        i -= lowbit(i);
    }
    return ret;
}

int query(int l, int r) {
    return sum(r) - sum(l - 1);
}

// getSize1 的迭代版
void getSize2(int cur, int fa) {
    stacksize = 0;
    push(cur, fa, 0, 0, -1);
    while (stacksize > 0) {
        pop();
        if (e_ == -1) {
            siz[u_] = 1;
            e_ = headg[u_];
        } else {
            e_ = nxtg[e_];
        }
        if (e_ != 0) {
            push(u_, f_, 0, 0, e_);
            int v = tog[e_];
            if (v != f_ && !vis[v]) {
                push(v, u_, 0, 0, -1);
            }
        } else {
            for (int ei = headg[u_]; ei > 0; ei = nxtg[ei]) {
                int v = tog[ei];
                if (v != f_ && !vis[v]) {
                    siz[u_] += siz[v];
                }
            }
        }
    }
}

int getCentroid(int u, int fa) {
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

// dfs1 的迭代版
void dfs2(int cur, int fa, int nodeMin, int nodeMax) {
    stacksize = 0;
    push(cur, fa, nodeMin, nodeMax, -1);
    while (stacksize > 0) {
        pop();
        if (e_ == -1) {
            arrNode[++cntNode] = { nl_, nr_, color[u_] };
            for (int ei = headq[u_]; ei > 0; ei = nxtq[ei]) {
                if (ql[ei] <= nl_ && nr_ <= qr[ei]) {
                    arrQues[++cntQues] = { ql[ei], qr[ei], qid[ei] };
                }
            }
            e_ = headg[u_];
        } else {
            e_ = nxtg[e_];
        }
        if (e_ != 0) {
            push(u_, f_, nl_, nr_, e_);
            int v = tog[e_];
            if (v != f_ && !vis[v]) {
                push(v, u_, min(v, nl_), max(v, nr_), -1);
            }
        }
    }
}

void calc(int u) {
    cntNode = 0;
    cntQues = 0;
    dfs2(u, 0, u, u);
    sort(arrNode + 1, arrNode + cntNode + 1, NodeCmp);
    sort(arrQues + 1, arrQues + cntQues + 1, QuesCmp);
    for (int i = 1, j = 1; i <= cntQues; i++) {
        while (j <= cntNode && arrNode[j].r <= arrQues[i].r) {
            if (arrNode[j].l > pos[arrNode[j].color]) {
                add(pos[arrNode[j].color], -1);
                pos[arrNode[j].color] = arrNode[j].l;
                add(pos[arrNode[j].color], 1);
            }
            j++;
        }
        ans[arrQues[i].qid] = max(ans[arrQues[i].qid], query(arrQues[i].l, n));
    }
    for (int i = 1; i <= cntNode; i++) {
        add(pos[arrNode[i].color], -1);
        pos[arrNode[i].color] = 0;
    }
}

void solve(int u) {
    vis[u] = true;
    calc(u);
    for (int e = headg[u]; e > 0; e = nxtg[e]) {
        int v = tog[e];
        if (!vis[v]) {
            solve(getCentroid(v, u));
        }
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> color[i];
    }
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        addEdge(u, v);
        addEdge(v, u);
    }
    for (int i = 1, l, r, x; i <= m; i++) {
        cin >> l >> r >> x;
        addQuery(x, l, r, i);
    }
    solve(getCentroid(1, 0));
    for (int i = 1; i <= m; i++) {
        cout << ans[i] << '\n';
    }
    return 0;
}
