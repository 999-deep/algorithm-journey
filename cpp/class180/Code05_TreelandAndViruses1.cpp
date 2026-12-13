// ============================================================
// 第 180 集 虚树的原理和相关题目 · Code05_TreelandAndViruses1
// 题目：树上病毒传播（CF1320E）· 双向连边的虚树 + 多源 dijkstra
//   k 种病毒各有初始城市 start[i] 和速度 speed[i]，按轮次轮流扩散；
//   病毒 i 在自己的回合里，能从已感染的 x 扩散到 y 当且仅当路径边数 <= speed[i]
//   且路径上除 x 外都没被感染。给 m 个关键城市，打印各自被第几种病毒感染。
//   1 <= n、q、所有查询病毒总数、所有查询关键城市总数 <= 2*10^5
// 题目链接：https://www.luogu.com.cn/problem/CF1320E
//           https://codeforces.com/problemset/problem/1320/E
// 原文件  ：src/class180/Code05_TreelandAndViruses1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_TreelandAndViruses1.cpp -o Code05_TreelandAndViruses1
//           链状数据要加 "-Wl,--stack,268435456"（dfs 是递归的）
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           与 java 版逐行一致。两个关键差异点：
//           1. 虚树的边要连双向（感染既可能往下也可能往上）；
//           2. java 的 PriorityQueue + Comparator 换成 priority_queue + NodeCmp，
//              比较规则仍是先比 time 小的、再比 virus 小的。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 树上病毒传播
// 一共有n个城市，有n-1条无向边，所有城市组成一棵树，一共有q条查询，每条查询数据如下
// 首先给定k种病毒，每种病毒有初次感染的城市start[i]，还有传播速度speed[i]
// 然后给定m个关键城市，打印每个城市被第几号病毒感染，病毒传播的规则如下
// 病毒的传播按轮次进行，每一轮病毒1先传播，然后是病毒2 .. 直到病毒k，下一轮又从病毒1开始
// 如果第i种病毒已经感染了城市x，当自己传播时，想要感染城市y的条件如下
// 城市x到城市y的路径包含的边数<=speed[i]，城市x到城市y的路径上，除了x所有城市都未被感染
// 一旦城市被某种病毒感染就永久保持，不会再被其他病毒感染，传播一直持续，直到所有城市都被感染
// 1 <= n、q、所有查询病毒总数、所有查询关键城市总数 <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/CF1320E
// 测试链接 : https://codeforces.com/problemset/problem/1320/E

// 保留原 java 类名
struct Code05_TreelandAndViruses1 {

    struct Node {
        int id, dist, time, virus;

        Node() {}

        Node(int id_, int dist_, int time_, int virus_) {
            id = id_;
            dist = dist_;
            time = time_;
            virus = virus_;
        }
    };

    // java 的 NodeCmp：time 小的优先，time 相同 virus 小的优先
    // priority_queue 默认大顶堆，所以这里return true表示优先级更低
    struct NodeCmp {
        bool operator()(const Node& o1, const Node& o2) const {
            if (o1.time != o2.time) {
                return o1.time > o2.time;
            }
            return o1.virus > o2.virus;
        }
    };

    static const int MAXN = 200001;

    static const int MAXP = 20;

    inline static int n, q, k, m;

    inline static int headg[MAXN];
    inline static int nextg[MAXN << 1];
    inline static int tog[MAXN << 1];
    inline static int cntg;

    inline static int headv[MAXN];
    inline static int nextv[MAXN << 1];
    inline static int tov[MAXN << 1];
    inline static int cntv;

    inline static int dep[MAXN];
    inline static int dfn[MAXN];
    inline static int stjump[MAXN][MAXP];
    inline static int cntd;

    inline static int start[MAXN];
    inline static int speed[MAXN];
    inline static int query[MAXN];

    inline static int arr[MAXN << 1];
    inline static int tmp[MAXN << 2];
    inline static int len;

    inline static priority_queue<Node, vector<Node>, NodeCmp> heap;
    inline static bool vis[MAXN];
    inline static int minTime[MAXN];
    inline static int findVirus[MAXN];

    static void addEdgeG(int u, int v) {
        nextg[++cntg] = headg[u];
        tog[cntg] = v;
        headg[u] = cntg;
    }

    static void addEdgeV(int u, int v) {
        nextv[++cntv] = headv[u];
        tov[cntv] = v;
        headv[u] = cntv;
    }

    static void sortByDfn(int nums[], int l, int r) {
        if (l >= r) return;
        int i = l, j = r;
        int pivot = nums[(l + r) >> 1];
        while (i <= j) {
            while (dfn[nums[i]] < dfn[pivot]) i++;
            while (dfn[nums[j]] > dfn[pivot]) j--;
            if (i <= j) {
                int t = nums[i]; nums[i] = nums[j]; nums[j] = t;
                i++; j--;
            }
        }
        sortByDfn(nums, l, j);
        sortByDfn(nums, i, r);
    }

    static void dfs(int u, int fa) {
        dep[u] = dep[fa] + 1;
        dfn[u] = ++cntd;
        stjump[u][0] = fa;
        for (int p = 1; p < MAXP; p++) {
            stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
        }
        for (int e = headg[u]; e > 0; e = nextg[e]) {
            if (tog[e] != fa) {
                dfs(tog[e], u);
            }
        }
    }

    static int getLca(int a, int b) {
        if (dep[a] < dep[b]) {
            int t = a; a = b; b = t;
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

    static int buildVirtualTree() {
        int tot = 0;
        for (int i = 1; i <= k; i++) {
            arr[++tot] = start[i];
        }
        for (int i = 1; i <= m; i++) {
            arr[++tot] = query[i];
        }
        sortByDfn(arr, 1, tot);
        len = 0;
        for (int i = 1; i < tot; i++) {
            tmp[++len] = arr[i];
            tmp[++len] = getLca(arr[i], arr[i + 1]);
        }
        tmp[++len] = arr[tot];
        sortByDfn(tmp, 1, len);
        int unique = 1;
        for (int i = 2; i <= len; i++) {
            if (tmp[unique] != tmp[i]) {
                tmp[++unique] = tmp[i];
            }
        }
        cntv = 0;
        for (int i = 1; i <= unique; i++) {
            headv[tmp[i]] = 0;
        }
        for (int i = 1; i < unique; i++) {
            // 虚树的边不是单向的，是双向的
            // 因为病毒感染既可以向上也可以向下
            int lca = getLca(tmp[i], tmp[i + 1]);
            addEdgeV(lca, tmp[i + 1]);
            addEdgeV(tmp[i + 1], lca);
        }
        len = unique;
        return tmp[1];
    }

    static void dijkstra() {
        for (int i = 1; i <= len; i++) {
            int u = tmp[i];
            minTime[u] = n + 1;
            findVirus[u] = k + 1;
            vis[u] = false;
        }
        for (int i = 1; i <= k; i++) {
            int s = start[i];
            minTime[s] = 0;
            findVirus[s] = i;
            heap.push(Node(s, 0, 0, i));
        }
        while (!heap.empty()) {
            Node cur = heap.top();
            heap.pop();
            int u = cur.id;
            int udist = cur.dist;
            int uvirus = cur.virus;
            if (!vis[u]) {
                vis[u] = true;
                for (int e = headv[u]; e > 0; e = nextv[e]) {
                    int v = tov[e];
                    if (!vis[v]) {
                        int vdist = udist + abs(dep[u] - dep[v]);
                        int vtime = (vdist + speed[uvirus] - 1) / speed[uvirus];
                        if (vtime < minTime[v] || (vtime == minTime[v] && uvirus < findVirus[v])) {
                            minTime[v] = vtime;
                            findVirus[v] = uvirus;
                            heap.push(Node(v, vdist, vtime, uvirus));
                        }
                    }
                }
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
    using C = Code05_TreelandAndViruses1;
    C::FastReader in;
    C::n = in.nextInt();
    for (int i = 1; i < C::n; i++) {
        int x = in.nextInt();
        int y = in.nextInt();
        C::addEdgeG(x, y);
        C::addEdgeG(y, x);
    }
    C::dfs(1, 0);
    C::q = in.nextInt();
    for (int t = 1; t <= C::q; t++) {
        C::k = in.nextInt();
        C::m = in.nextInt();
        for (int i = 1; i <= C::k; i++) {
            C::start[i] = in.nextInt();
            C::speed[i] = in.nextInt();
        }
        for (int i = 1; i <= C::m; i++) {
            C::query[i] = in.nextInt();
        }
        C::buildVirtualTree();
        C::dijkstra();
        for (int i = 1; i <= C::m; i++) {
            printf("%d ", C::findVirus[C::query[i]]);
        }
        printf("\n");
    }
    return 0;
}
#endif
