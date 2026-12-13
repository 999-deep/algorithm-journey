// ============================================================
// 第 197 集【挺难】2-SAT与优化建图的更多题目  ·  Code02_Flags2
// 题目：旗帜（AtCoder ARC069 D - Flags）
//   与 Code02_Flags1 同一道题、同一套逻辑。
//   原文件里这段 C++ 被整段注释掉了，这里整理成可直接编译的合法 cpp。
// 题目链接：https://www.luogu.com.cn/problem/AT_arc069_d
//          https://atcoder.jp/contests/arc069/tasks/arc069_d
// 原文件  ：src/class197/Code02_Flags2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Flags2.cpp -o Code02b
// 递归    ：tarjan 是递归版，n=10^4 时最深处约 3×10^4 层（实测 29227 层）。
//          实测：同一份 n=10^4 数据，Flags1 能跑，Flags2 在 Windows 默认 1MB 栈下
//          会 0xC00000FD（STATUS_STACK_OVERFLOW）——只是栈帧略大，算法完全一样。
//          Linux 评测机栈 8MB，够用；本地满数据压测请加 -Wl,--stack,268435456，
//          加上之后两者答案一致（本例都输出 24706）。
//          按"别擅自改迭代"的要求，这里保留递归原样，只把这个坑写在注释里。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

struct Node {
    int pos, xid;
};

bool NodeCmp(Node a, Node b) {
    if (a.pos != b.pos) {
        return a.pos < b.pos;
    }
    return a.xid < b.xid;
}

const int MAXN = 10001;
const int MAXT = 100001;
const int MAXE = 1000001;
int n, k;
int a[MAXN];
int b[MAXN];

Node arr[MAXN << 1];

int ls[MAXT];
int rs[MAXT];
int root;
int cntt;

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

int kth(int num) {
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

void addEdge(int u, int v) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    head[u] = cntg;
}

void tarjan(int u) {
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

int other(int i) {
    return i <= n ? i + n : i - n;
}

int build(int l, int r) {
    int rt;
    if (l == r) {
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

void xToRange(int xid, int jobl, int jobr, int l, int r, int i) {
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

void buildGraph(int d) {
    cntt = k;
    root = build(1, k);
    for (int i = 1; i <= k; i++) {
        int pos = arr[i].pos;
        int l = kth(pos - d + 1);
        int r = kth(pos + d) - 1;
        int x = arr[i].xid;
        xToRange(x, l, i - 1, 1, k, root);
        xToRange(x, i + 1, r, 1, k, root);
    }
}

void clear() {
    for (int i = 1; i <= cntt; i++) {
        head[i] = dfn[i] = belong[i] = 0;
    }
    cntt = cntg = cntd = top = sccCnt = 0;
}

bool check(int d) {
    buildGraph(d);
    for (int i = 1; i <= (n << 1); i++) {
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

int compute() {
    for (int i = 1; i <= n; i++) {
        arr[i].pos = a[i];
        arr[i].xid = i;
        arr[i + n].pos = b[i];
        arr[i + n].xid = i + n;
    }
    k = n << 1;
    sort(arr + 1, arr + k + 1, NodeCmp);
    int l = 0, r = arr[k].pos, d, ans = 0;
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> a[i] >> b[i];
    }
    int ans = compute();
    cout << ans << "\n";
    return 0;
}