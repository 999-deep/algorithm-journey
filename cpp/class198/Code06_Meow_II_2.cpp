// ============================================================
// 第 198 集【挺难】树状数组 / 主席树 / cdq 分治优化建图
// 小题：Code06_Meow_II_2 —— 喵了个喵 II · 主席树优化建图 + 2-SAT
// 链接    ：https://www.luogu.com.cn/problem/P9139
// 原文件  ：src/class198/Code06_Meow_II_cpp_2.java
//           （同目录 Code06_Meow_II_java_2.java 为同逻辑 Java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Meow_II_2.cpp -o Code06_2.exe
// 说明    ：ACM；第一行 v，第二行 4v 个数；可行输出 Yes + 一列 0/1，否则输出 No。
// 要点    ：同 P9139，按右端点排序后逐段建可持久化线段树，区间连边 O(log n)。
// ============================================================
//
// ------------------ original problem statement (from source) ------------------
// 喵了个喵 II，主席树优化建图，C++版
// 给定一个长度为4n的数组arr，1~n每种数字都出现4次
// 从左到右把每个数字划分进序列0或序列1，要求划分出的两个序列完全相等
// 如果能做到，先打印"Yes"，然后从左到右打印每个位置划分进了什么序列
// 如果不能做到，打印"No"
// 1 <= n <= 5 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P9139
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
// --------------------------------------------------------------------------
#include <bits/stdc++.h>
using namespace std;

struct Node {
    int v, i;
};

bool NodeCmp(Node a, Node b) {
    if (a.v != b.v) {
        return a.v < b.v;
    }
    return a.i < b.i;
}

struct Group {
    int l, r, x;
};

bool GroupCmp(Group a, Group b) {
    return a.r < b.r;
}

const int MAXV = 50001;
const int MAXN = 200001;
const int MAXT = 10000001;
const int MAXE = 50000001;
int v, n, cntt;

Node vi[MAXN];
Group group[MAXN];
int cntp;

int head[MAXT];
int nxt[MAXE];
int to[MAXE];
int cntg;

int dfn[MAXT];
int low[MAXT];
int cntd;

int sta[MAXT];
int top;

int belong[MAXT];
int sccCnt;

int rootOut[MAXN];
int rootIn[MAXN];
int ls[MAXT];
int rs[MAXT];

int ans[MAXN];

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

[[maybe_unused]] void tarjan1(int u) {
    dfn[u] = low[u] = ++cntd;
    sta[++top] = u;
    for (int e = head[u]; e > 0; e = nxt[e]) {
        int v = to[e];
        if (dfn[v] == 0) {
            tarjan1(v);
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

// 迭代版 tarjan：和原 java 的 tarjan2 完全一致（就是讲解 118 的「递归改迭代」技巧）。
// 递归版在本机 g++ 默认栈下，点数到 2e4 量级就会 STACK_OVERFLOW，
// 而原 java 的 check() 调的本来就是 tarjan2，所以这里也调迭代版，递归版改名 tarjan1 留作对照。
int u, status, e;
int stacksize;
int stacku[MAXT];
int stacks[MAXT];
int stacke[MAXT];

void push(int u, int status, int e) {
    stacku[stacksize] = u;
    stacks[stacksize] = status;
    stacke[stacksize] = e;
    stacksize++;
}

void pop() {
    stacksize--;
    u = stacku[stacksize];
    status = stacks[stacksize];
    e = stacke[stacksize];
}

void tarjan2(int node) {
    stacksize = 0;
    push(node, -1, -1);
    int v;
    while (stacksize > 0) {
        pop();
        if (status == -1) {
            dfn[u] = low[u] = ++cntd;
            sta[++top] = u;
            e = head[u];
        } else {
            v = to[e];
            if (status == 0) {
                low[u] = min(low[u], low[v]);
            }
            if (status == 1 && belong[v] == 0) {
                low[u] = min(low[u], dfn[v]);
            }
            e = nxt[e];
        }
        if (e != 0) {
            v = to[e];
            if (dfn[v] == 0) {
                push(u, 0, e);
                push(v, -1, -1);
            } else {
                push(u, 1, e);
            }
        } else {
            if (dfn[u] == low[u]) {
                sccCnt++;
                int p;
                do {
                    p = sta[top--];
                    belong[p] = sccCnt;
                } while (p != u);
            }
        }
    }
}

int buildOut(int l, int r) {
    int rt = ++cntt;
    if (l < r) {
        int mid = (l + r) >> 1;
        ls[rt] = buildOut(l, mid);
        rs[rt] = buildOut(mid + 1, r);
        addEdge(ls[rt], rt);
        addEdge(rs[rt], rt);
    }
    return rt;
}

int buildIn(int l, int r) {
    int rt = ++cntt;
    if (l < r) {
        int mid = (l + r) >> 1;
        ls[rt] = buildIn(l, mid);
        rs[rt] = buildIn(mid + 1, r);
        addEdge(rt, ls[rt]);
        addEdge(rt, rs[rt]);
    }
    return rt;
}

int addOut(int jobi, int jobx, int l, int r, int i) {
    int rt = ++cntt;
    ls[rt] = ls[i];
    rs[rt] = rs[i];
    addEdge(i, rt);
    if (l == r) {
        addEdge(jobx, rt);
    } else {
        int mid = (l + r) >> 1;
        if (jobi <= mid) {
            ls[rt] = addOut(jobi, jobx, l, mid, ls[rt]);
            addEdge(ls[rt], rt);
        } else {
            rs[rt] = addOut(jobi, jobx, mid + 1, r, rs[rt]);
            addEdge(rs[rt], rt);
        }
    }
    return rt;
}

int addIn(int jobi, int jobx, int l, int r, int i) {
    int rt = ++cntt;
    ls[rt] = ls[i];
    rs[rt] = rs[i];
    addEdge(rt, i);
    if (l == r) {
        addEdge(rt, jobx);
    } else {
        int mid = (l + r) >> 1;
        if (jobi <= mid) {
            ls[rt] = addIn(jobi, jobx, l, mid, ls[rt]);
            addEdge(rt, ls[rt]);
        } else {
            rs[rt] = addIn(jobi, jobx, mid + 1, r, rs[rt]);
            addEdge(rt, rs[rt]);
        }
    }
    return rt;
}

void xToRange(int jobx, int jobl, int jobr, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        addEdge(jobx, i);
    } else {
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            xToRange(jobx, jobl, jobr, l, mid, ls[i]);
        }
        if (jobr > mid) {
            xToRange(jobx, jobl, jobr, mid + 1, r, rs[i]);
        }
    }
}

void rangeToX(int jobl, int jobr, int jobx, int l, int r, int i) {
    if (jobl <= l && r <= jobr) {
        addEdge(i, jobx);
    } else {
        int mid = (l + r) >> 1;
        if (jobl <= mid) {
            rangeToX(jobl, jobr, jobx, l, mid, ls[i]);
        }
        if (jobr > mid) {
            rangeToX(jobl, jobr, jobx, mid + 1, r, rs[i]);
        }
    }
}

int other(int x) {
    return x <= v ? x + v : x - v;
}

void buildGraph() {
    sort(group + 1, group + cntp + 1, GroupCmp);
    cntt = v << 1;
    rootOut[0] = buildOut(1, n);
    rootIn[0] = buildIn(1, n);
    for (int i = 1; i <= cntp; i++) {
        int l = group[i].l;
        int r = group[i].r;
        int x = group[i].x;
        xToRange(x, l, r, 1, n, rootIn[i - 1]);
        rangeToX(l, r, other(x), 1, n, rootOut[i - 1]);
        rootIn[i] = addIn(l, other(x), 1, n, rootIn[i - 1]);
        rootOut[i] = addOut(l, x, 1, n, rootOut[i - 1]);
    }
}

bool compute() {
    sort(vi + 1, vi + n + 1, NodeCmp);
    for (int i = 1; i <= n; i += 4) {
        int x = vi[i].v;
        int a = vi[i].i;
        int b = vi[i + 1].i;
        int c = vi[i + 2].i;
        int d = vi[i + 3].i;
        group[++cntp] = { a, c, x };
        group[++cntp] = { b, d, x };
        group[++cntp] = { a, b, x + v };
        group[++cntp] = { c, d, x + v };
    }
    buildGraph();
    for (int i = 1; i <= (v << 1); i++) {
        if (dfn[i] == 0) {
            tarjan2(i);
        }
    }
    bool check = true;
    for (int i = 1; i <= v; i++) {
        if (belong[i] == belong[i + v]) {
            check = false;
            break;
        }
    }
    if (check) {
        for (int i = 1; i <= n; i += 4) {
            int x = vi[i].v;
            int a = vi[i].i;
            int b = vi[i + 1].i;
            int c = vi[i + 2].i;
            int d = vi[i + 3].i;
            if (belong[x] < belong[x + v]) {
                ans[a] = 0;
                ans[b] = 0;
                ans[c] = 1;
                ans[d] = 1;
            } else {
                ans[a] = 0;
                ans[b] = 1;
                ans[c] = 0;
                ans[d] = 1;
            }
        }
    }
    return check;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> v;
    n = v << 2;
    for (int i = 1; i <= n; i++) {
        cin >> vi[i].v;
        vi[i].i = i;
    }
    bool check = compute();
    if (check) {
        cout << "Yes" << "\n";
        for (int i = 1; i <= n; i++) {
            cout << ans[i];
        }
    } else {
        cout << "No" << "\n";
    }
    return 0;
}
