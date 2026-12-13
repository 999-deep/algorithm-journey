// ============================================================
// 第 198 集【挺难】树状数组 / 主席树 / cdq 分治优化建图
// 小题：Code05_Partition_Multiset_1 —— 划分可重集 · 树状数组优化建图 + 2-SAT
// 链接    ：https://www.luogu.com.cn/problem/P7477
// 原文件  ：src/class198/Code05_Partition_Multiset_cpp_1.java
//           （同目录 Code05_Partition_Multiset_java_1.java 为同逻辑 Java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Partition_Multiset_1.cpp -o Code05_1.exe
// 说明    ：ACM；第一行 n m，第二行 n 个数，接下来 m 行 x y；输出最小 k，无解输出 -1。
// 要点    ：外层对 k 二分，内层 2-SAT + 树状数组辅助点，把「前缀全体」连边压成 O(log n)。
// ============================================================
//
// ------------------ original problem statement (from source) ------------------
// 划分可重集，树状数组优化建图，C++版
// 给定长度为n的数组arr，从左到右把每个数划分进可重集a、b
// 每个数至少要进入a或b中的一个
// arr[i]能进集合a的条件为，i左侧任何 <= arr[i] - k的数字，都没进集合a
// arr[i]能进集合b的条件为，i左侧任何 >= arr[i] + k的数字，都没进集合b
// 然后有m组关系，每组 x y，保证 x < y，表示两个位置的数不能进入同一个集合
// 如果不存在合法划分，打印-1，如果存在方案，打印能划分成功的最小k值
// n、m <= 2 * 10^4
// arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P7477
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

const int MAXN = 20001;
const int MAXM = 20001;
const int MAXT = 1000001;
const int MAXE = 2000001;
int n, m, cntt;
int v[MAXN];
int x[MAXM];
int y[MAXM];

int rak[MAXN];
Node arr[MAXN];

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

int outTree1[MAXN];
int inTree1[MAXN];
int outTree2[MAXN];
int inTree2[MAXN];

int small(int num) {
    int l = 1, r = n, mid, ans = 0;
    while (l <= r) {
        mid = (l + r) >> 1;
        if (arr[mid].v <= num) {
            ans = mid;
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return ans;
}

int big(int num) {
    int l = 1, r = n, mid, ans = n + 1;
    while (l <= r) {
        mid = (l + r) >> 1;
        if (arr[mid].v >= num) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return n - ans + 1;
}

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

int lowbit(int i) {
    return i & -i;
}

void addOut(int outTree[], int i, int x) {
    while (i <= n) {
        int preo = outTree[i];
        int curo = ++cntt;
        if (preo > 0) {
            addEdge(preo, curo);
        }
        addEdge(x, curo);
        outTree[i] = curo;
        i += lowbit(i);
    }
}

void addIn(int inTree[], int i, int x) {
    while (i <= n) {
        int prei = inTree[i];
        int curi = ++cntt;
        if (prei > 0) {
            addEdge(curi, prei);
        }
        addEdge(curi, x);
        inTree[i] = curi;
        i += lowbit(i);
    }
}

void rangeToX(int outTree[], int i, int x) {
    while (i > 0) {
        if (outTree[i] > 0) {
            addEdge(outTree[i], x);
        }
        i -= lowbit(i);
    }
}

void xToRange(int inTree[], int x, int i) {
    while (i > 0) {
        if (inTree[i] > 0) {
            addEdge(x, inTree[i]);
        }
        i -= lowbit(i);
    }
}

void add(int x, int otherx, int si, int bi) {
    addOut(outTree1, si, x);
    addIn(inTree1, si, otherx);
    addOut(outTree2, bi, otherx);
    addIn(inTree2, bi, x);
}

void link(int x, int otherx, int lowCnt, int highCnt) {
    xToRange(inTree1, x, lowCnt);
    rangeToX(outTree1, lowCnt, otherx);
    xToRange(inTree2, otherx, highCnt);
    rangeToX(outTree2, highCnt, x);
}

int other(int x) {
    return x <= n ? x + n : x - n;
}

void buildGraph(int k) {
    cntt = n << 1;
    for (int i = 1; i <= m; i++) {
        addEdge(x[i], other(y[i]));
        addEdge(y[i], other(x[i]));
        addEdge(other(x[i]), y[i]);
        addEdge(other(y[i]), x[i]);
    }
    for (int i = 1; i <= n; i++) {
        link(i, other(i), small(v[i] - k), big(v[i] + k));
        add(i, other(i), rak[i], n - rak[i] + 1);
    }
}

void clear() {
    for (int i = 1; i <= cntt; i++) {
        head[i] = dfn[i] = belong[i] = 0;
    }
    for (int i = 1; i <= n; i++) {
        inTree1[i] = outTree1[i] = inTree2[i] = outTree2[i] = 0;
    }
    cntt = cntg = cntd = top = sccCnt = 0;
}

bool check(int k) {
    buildGraph(k);
    for (int i = 1; i <= (n << 1); i++) {
        if (dfn[i] == 0) {
            tarjan2(i);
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
        arr[i] = {v[i], i};
    }
    sort(arr + 1, arr + n + 1, NodeCmp);
    for (int i = 1; i <= n; i++) {
        rak[arr[i].i] = i;
    }
    int l = 0, r = arr[n].v, mid, ans = -1;
    while (l <= r) {
        mid = (l + r) >> 1;
        if (check(mid)) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> v[i];
    }
    for (int i = 1; i <= m; i++) {
        cin >> x[i] >> y[i];
    }
    int ans = compute();
    cout << ans << "\n";
    return 0;
}
