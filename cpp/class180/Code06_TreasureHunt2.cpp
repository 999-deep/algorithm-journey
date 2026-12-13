// ============================================================
// 第 180 集 虚树的原理和相关题目 · Code06_TreasureHunt2
// 题目：寻宝游戏 · 作者提供的 C++ 版
//   每次翻转一个点的「刷宝」状态，求从任意点出发、拿完所有宝物再回到出发点的最小行走总路程。
//   n、m <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3320
// 原文件  ：src/class180/Code06_TreasureHunt2.java（原 java 文件里是整段被注释掉的 C++ 代码）
// 说明    ：这里把注释还原成可编译的 .cpp，与 Code06 的 java 翻译版逻辑一致。
//           保留作者的 std::sort + cmp 写法，输入输出用 cin / cout。
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_TreasureHunt2.cpp -o Code06_TreasureHunt2（递归 dfs，大链需 -Wl,--stack,268435456）
// 提交    ：ACM 模式，可直接提交。
// ============================================================
#include <bits/stdc++.h>

using namespace std;

const int MAXN = 100001;
const int MAXP = 20;
int n, m;

int head[MAXN];
int nxt[MAXN << 1];
int to[MAXN << 1];
int weight[MAXN << 1];
int cntg;

int dep[MAXN];
long long dist[MAXN];
int dfn[MAXN];
int seg[MAXN];
int stjump[MAXN][MAXP];
int cntd;

int arr[MAXN];
bool treasure[MAXN];
std::set<int> st;
std::set<int>::iterator it;

long long ans[MAXN];

void addEdge(int u, int v, int w) {
    nxt[++cntg] = head[u];
    to[cntg] = v;
    weight[cntg] = w;
    head[u] = cntg;
}

void dfs(int u, int fa, int w) {
    dep[u] = dep[fa] + 1;
    dfn[u] = ++cntd;
    seg[cntd] = u;
    dist[u] = dist[fa] + w;
    stjump[u][0] = fa;
    for (int p = 1; p < MAXP; p++) {
        stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
    }
    for (int e = head[u]; e; e = nxt[e]) {
        int v = to[e];
        if (v != fa) {
            dfs(v, u, weight[e]);
        }
    }
}

int getLca(int a, int b) {
    if (dep[a] < dep[b]) {
        swap(a, b);
    }
    for (int p = MAXP - 1; p >= 0; p--) {
        if (dep[stjump[a][p]] >= dep[b]) {
            a = stjump[a][p];
        }
    }
    if (a == b) {
        return a;
    }
    for (int p = MAXP - 1; p >= 0; p--) {
        if (stjump[a][p] != stjump[b][p]) {
            a = stjump[a][p];
            b = stjump[b][p];
        }
    }
    return stjump[a][0];
}

long long getDist(int x, int y) {
    return dist[x] + dist[y] - 2LL * dist[getLca(x, y)];
}

void compute() {
    long long curAns = 0;
    for (int i = 1; i <= m; i++) {
        int nodeId = arr[i];
        int dfnId = dfn[nodeId];
        if (!treasure[nodeId]) {
            treasure[nodeId] = true;
            st.insert(dfnId);
        } else {
            treasure[nodeId] = false;
            st.erase(dfnId);
        }
        if (st.size() <= 1) {
            curAns = 0;
        } else {
            int low = seg[(it = st.lower_bound(dfnId)) == st.begin() ? *--st.end() : *--it];
            int high = seg[(it = st.upper_bound(dfnId)) == st.end() ? *st.begin() : *it];
            long long delta = getDist(nodeId, low) + getDist(nodeId, high) - getDist(low, high);
            if (treasure[nodeId]) {
                curAns += delta;
            } else {
                curAns -= delta;
            }
        }
        ans[i] = curAns;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1, u, v, w; i < n; i++) {
        cin >> u >> v >> w;
        addEdge(u, v, w);
        addEdge(v, u, w);
    }
    dfs(1, 0, 0);
    for (int i = 1; i <= m; i++) {
        cin >> arr[i];
    }
    compute();
    for (int i = 1; i <= m; i++) {
        cout << ans[i] << '\n';
    }
    return 0;
}
