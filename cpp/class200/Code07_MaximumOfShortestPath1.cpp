// ============================================================
// 第 200 集【挺难】仙人掌图和相关题目  ·  Code07_MaximumOfShortestPath1
// 题目：最短路最大值 · UOJ #87
//   带权仙人掌（可能有重边，无自环），q 次询问：给 k 个点，任选两点（可以同点），
//   求它们之间最短路距离的最大值。n、所有询问的 k 之和 <= 3*10^5。
// 题目链接：https://uoj.ac/problem/87
// 原文件  ：src/class200/Code07_MaximumOfShortestPath1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_MaximumOfShortestPath1.cpp -o Code07_1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           圆方树 + 树剖 LCA + 虚树 + 环上单调队列；排序用原 java 的手写快排。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code07_MaximumOfShortestPath1 {

    static const int MAXN = 600001;

    inline static int n, m, q, k, cntn;

    // 原图
    inline static int head1[MAXN];
    inline static int next1[MAXN << 1];
    inline static int to1[MAXN << 1];
    inline static int weight1[MAXN << 1];
    inline static int cnt1;

    // 圆方树
    inline static int head2[MAXN];
    inline static int next2[MAXN];
    inline static int to2[MAXN];
    inline static long long weight2[MAXN];
    inline static int cnt2;

    // 虚树
    inline static int head3[MAXN];
    inline static int next3[MAXN];
    inline static int to3[MAXN];
    inline static int cnt3;

    // dfn 数组，tarjan 和树剖都要使用（树剖会重新编号）
    inline static int dfn[MAXN];
    inline static int low[MAXN];
    inline static int cntd;
    inline static int sta[MAXN];
    inline static int stasiz;

    // 环的信息
    inline static long long fromWeight[MAXN];
    inline static long long cycleLen[MAXN];
    inline static long long cycleSum[MAXN];

    // 树链剖分
    inline static int fa[MAXN];
    inline static int dep[MAXN];
    inline static int siz[MAXN];
    inline static long long len[MAXN];
    inline static int son[MAXN];
    inline static int top[MAXN];

    // 批量节点
    inline static int arr[MAXN];
    inline static int tmp[MAXN];

    // dist[u] : 以 u 为头的虚树上，u 到任意点的最短路距离的最大值
    inline static long long dist[MAXN];
    inline static long long diameter;

    // 单调队列
    inline static int idx[MAXN];
    inline static long long pre[MAXN];
    inline static long long val[MAXN];
    inline static int que[MAXN];

    static void addEdge1(int u, int v, int w) {
        next1[++cnt1] = head1[u];
        to1[cnt1] = v;
        weight1[cnt1] = w;
        head1[u] = cnt1;
    }

    static void addEdge2(int u, int v, long long w) {
        next2[++cnt2] = head2[u];
        to2[cnt2] = v;
        weight2[cnt2] = w;
        head2[u] = cnt2;
    }

    static void addEdge3(int u, int v) {
        next3[++cnt3] = head3[u];
        to3[cnt3] = v;
        head3[u] = cnt3;
    }

    // 按 dfn 手写快排（原 java 就是这么写的，pivot 取下标，比较的是 dfn[nums[x]]）
    static void sortByDfn(int* nums, int l, int r) {
        if (l >= r) return;
        int i = l, j = r;
        int pivot = nums[(l + r) >> 1];
        while (i <= j) {
            while (dfn[nums[i]] < dfn[pivot]) i++;
            while (dfn[nums[j]] > dfn[pivot]) j--;
            if (i <= j) {
                int t = nums[i];
                nums[i] = nums[j];
                nums[j] = t;
                i++;
                j--;
            }
        }
        sortByDfn(nums, l, j);
        sortByDfn(nums, i, r);
    }

    static void sortByLen(int* nums, int l, int r) {
        if (l >= r) return;
        int i = l, j = r;
        int pivot = nums[(l + r) >> 1];
        while (i <= j) {
            while (cycleLen[nums[i]] < cycleLen[pivot]) i++;
            while (cycleLen[nums[j]] > cycleLen[pivot]) j--;
            if (i <= j) {
                int t = nums[i];
                nums[i] = nums[j];
                nums[j] = t;
                i++;
                j--;
            }
        }
        sortByLen(nums, l, j);
        sortByLen(nums, i, r);
    }

    static void cycleLink(int u, int v) {
        cntn++;
        cycleSum[cntn] = fromWeight[u];
        addEdge2(u, cntn, 0);
        int tmp = stasiz;
        int pop;
        do {
            pop = sta[tmp--];
            cycleLen[pop] = cycleSum[cntn];
            cycleSum[cntn] += fromWeight[pop];
        } while (pop != v);
        do {
            pop = sta[stasiz--];
            addEdge2(cntn, pop, min(cycleLen[pop], cycleSum[cntn] - cycleLen[pop]));
        } while (pop != v);
    }

    static void tarjan(int u, int preEdge) {
        dfn[u] = low[u] = ++cntd;
        sta[++stasiz] = u;
        for (int e = head1[u]; e > 0; e = next1[e]) {
            if ((e ^ 1) == preEdge) {
                continue;
            }
            int v = to1[e];
            long long w = weight1[e];
            if (dfn[v] == 0) {
                tarjan(v, e);
                fromWeight[v] = w;
                if (low[v] < dfn[u]) {
                    low[u] = min(low[u], low[v]);
                } else if (low[v] > dfn[u]) {
                    stasiz--;
                    addEdge2(u, v, w);
                } else {
                    cycleLink(u, v);
                }
            } else if (dfn[v] < dfn[u]) {
                fromWeight[v] = w;
                low[u] = min(low[u], dfn[v]);
            }
        }
    }

    static void dfs1(int u, int f, long long l) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        siz[u] = 1;
        len[u] = l;
        for (int e = head2[u], v; e > 0; e = next2[e]) {
            v = to2[e];
            if (v != f) {
                dfs1(v, u, len[u] + weight2[e]);
                siz[u] += siz[v];
                if (son[u] == 0 || siz[son[u]] < siz[v]) {
                    son[u] = v;
                }
            }
        }
    }

    static void dfs2(int u, int t) {
        top[u] = t;
        dfn[u] = ++cntd;
        if (son[u] != 0) {
            dfs2(son[u], t);
        }
        for (int e = head2[u]; e > 0; e = next2[e]) {
            int v = to2[e];
            if (v != fa[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
    }

    static int lca(int a, int b) {
        while (top[a] != top[b]) {
            if (dep[top[a]] <= dep[top[b]]) {
                b = fa[top[b]];
            } else {
                a = fa[top[a]];
            }
        }
        return dep[a] <= dep[b] ? a : b;
    }

    static int find(int x, int square) {
        int pre = 0;
        while (top[x] != top[square]) {
            pre = top[x];
            x = fa[pre];
        }
        return x == square ? pre : son[square];
    }

    // 虚树建立：关键点 + 相邻关键点的 LCA，按 dfn 排序去重，再相邻连边
    static int buildVirtualTree() {
        sortByDfn(arr, 1, k);
        int len = 0;
        for (int i = 1; i < k; i++) {
            tmp[++len] = arr[i];
            tmp[++len] = lca(arr[i], arr[i + 1]);
        }
        tmp[++len] = arr[k];
        sortByDfn(tmp, 1, len);
        int unique = 1;
        for (int i = 2; i <= len; i++) {
            if (tmp[unique] != tmp[i]) {
                tmp[++unique] = tmp[i];
            }
        }
        cnt3 = 0;
        for (int i = 1; i <= unique; i++) {
            head3[tmp[i]] = 0;
        }
        for (int i = 1; i < unique; i++) {
            addEdge3(lca(tmp[i], tmp[i + 1]), tmp[i + 1]);
        }
        return tmp[1];
    }

    // 方点 u 上，把挂在环上的这些圆点按 cycleLen 排序后断环成链跑单调队列
    static void computeOnCycle(int u, int siz) {
        sortByLen(idx, 1, siz);
        for (int i = 1; i <= siz; i++) {
            pre[i] = cycleLen[idx[i]];
            pre[i + siz] = pre[i] + cycleSum[u];
            val[i] = dist[idx[i]];
            val[i + siz] = val[i];
        }
        int l = 1;
        int r = 0;
        for (int i = 1; i <= siz * 2; i++) {
            // 别绕远路：沿环走的距离超过半圈就弹掉
            while (l <= r && (pre[i] - pre[que[l]]) * 2 > cycleSum[u]) {
                l++;
            }
            if (l <= r) {
                diameter = max(diameter, val[que[l]] - pre[que[l]] + val[i] + pre[i]);
            }
            while (l <= r && val[que[r]] - pre[que[r]] <= val[i] - pre[i]) {
                r--;
            }
            que[++r] = i;
        }
    }

    static void dpOnTree(int u) {
        dist[u] = 0;
        if (u <= n) {
            // 圆点：普通树形 dp，答案靠两条链拼
            for (int e = head3[u]; e > 0; e = next3[e]) {
                int v = to3[e];
                dpOnTree(v);
                diameter = max(diameter, dist[u] + dist[v] + len[v] - len[u]);
                dist[u] = max(dist[u], dist[v] + len[v] - len[u]);
            }
        } else {
            for (int e = head3[u]; e > 0; e = next3[e]) {
                int v = to3[e];
                dpOnTree(v);
            }
            // 注意：下面这个 for 不能和上面的 for 合并！
            // idx 是全局数组，u 是方点时会收集环上的节点；边递归边收集的话，
            // 已经写好的 idx[1..siz] 会被孩子的递归覆盖，收集到脏数据。
            // 所以先把所有孩子递归完，再统一收集环上节点。
            int siz = 0;
            for (int e = head3[u]; e > 0; e = next3[e]) {
                int v = to3[e];
                int f = find(v, u);
                dist[f] = dist[v] + len[v] - len[f];
                idx[++siz] = f;
                dist[u] = max(dist[u], dist[v] + len[v] - len[u]);
            }
            computeOnCycle(u, siz);
        }
    }

    static void solve() {
        cin >> n >> m;
        cntn = n;
        cnt1 = 1;
        for (int i = 1, u, v, w; i <= m; i++) {
            cin >> u >> v >> w;
            addEdge1(u, v, w);
            addEdge1(v, u, w);
        }
        tarjan(1, 0);
        cntd = 0;
        dfs1(1, 0, 0);
        dfs2(1, 1);
        cin >> q;
        for (int i = 1; i <= q; i++) {
            cin >> k;
            for (int j = 1; j <= k; j++) {
                cin >> arr[j];
            }
            diameter = 0;
            int tree = buildVirtualTree();
            dpOnTree(tree);
            cout << diameter << '\n';
        }
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code07_MaximumOfShortestPath1::solve();
    return 0;
}