// ============================================================
// 第 188 集（左程云《算法通关》第 188 讲）· Code10_Postman1
// 题目：邮递员 · 洛谷 P3443 [CQOI2015] 邮递员
//   n 个点 m 条有向边（无重边、无自环），从 1 号点出发回到 1 号点，每条边走
//   恰好一次。给定 t 个序列，要求每个序列都是这条路径的连续子段。
//   存在就输出 TAK 并打印依次经过的点，否则输出 NIE。
//   2 <= n <= 5*10^4，1 <= m <= 2*10^5，0 <= t <= 10^4，序列节点总量 <= 2*10^6
// 题目链接：https://www.luogu.com.cn/problem/P3443
// 原文件  ：src/class188/Code10_Postman1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code10_Postman1.cpp -o Code10_1
// 说明    ：ACM 模式。核心是「先按序列把边串成链，再把链当成新图跑欧拉回路」，
//           链内部顺序被固定，最后 decompress 把链展开回原始点序列。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code10_Postman1 {

    // (a, b) 两个 int 压成一个 long long 当哈希 key，替代 java 的 HashMap<Long, Integer>
    struct PairMap {
        unordered_map<long long, int> map;

        static long long key(int a, int b) {
            return (((long long)a) << 32) | (b & 0xffffffffLL);
        }

        bool contains(int a, int b) {
            return map.find(key(a, b)) != map.end();
        }

        bool isEmpty() {
            return map.empty();
        }

        void put(int a, int b, int v) {
            map[key(a, b)] = v;
        }

        int get(int a, int b) {
            return map[key(a, b)];
        }

        void remove(int a, int b) {
            map.erase(key(a, b));
        }

        void clear() {
            map.clear();
        }
    };

    static constexpr int MAXN = 50005;
    static constexpr int MAXM = 200005;
    static constexpr int MAXC = 2000005;

    inline static int n, m, t;
    inline static int a[MAXM];
    inline static int b[MAXM];
    inline static int seq[MAXC];

    inline static PairMap pairEdge;

    inline static int headg[MAXN];
    inline static int nextg[MAXM];
    inline static int tog[MAXM];
    inline static int chainHead[MAXM];
    inline static int cntg;
    inline static int edgeCnt;

    inline static int cur[MAXN];
    inline static int inDeg[MAXN];
    inline static int outDeg[MAXN];

    inline static bool isHead[MAXM];
    inline static int etoe[MAXM];
    inline static bool vis[MAXM];

    inline static int path[MAXM];
    inline static int cntp;

    inline static int ans[MAXM];
    inline static int cnta;

    inline static int sta[MAXM][2];
    inline static int u, h;
    inline static int stacksize;

    static void push(int u, int c) {
        sta[stacksize][0] = u;
        sta[stacksize][1] = c;
        stacksize++;
    }

    static void pop() {
        stacksize--;
        u = sta[stacksize][0];
        h = sta[stacksize][1];
    }

    static void addEdge(int x, int y, int h) {
        nextg[++cntg] = headg[x];
        tog[cntg] = y;
        chainHead[cntg] = h;
        headg[x] = cntg;
    }

    // 把每个序列内部的边前后串起来：etoe[前一条边] = 后一条边
    static bool linkEdge() {
        for (int i = 1; i <= m; i++) {
            pairEdge.put(a[i], b[i], i);
            isHead[i] = true;
        }
        int siz = seq[1], l = 2, r = l + siz - 1;
        int a, b, ledge, redge;
        while (siz > 0) {
            ledge = 0;
            for (int i = l; i < r; i++) {
                a = seq[i];
                b = seq[i + 1];
                if (!pairEdge.contains(a, b)) {
                    return false;
                }
                redge = pairEdge.get(a, b);
                if (ledge != 0) {
                    if (etoe[ledge] != 0 && etoe[ledge] != redge) {
                        return false;
                    }
                    etoe[ledge] = redge;
                    isHead[redge] = false;
                }
                ledge = redge;
            }
            siz = seq[r + 1];
            l = r + 2;
            r = l + siz - 1;
        }
        return true;
    }

    // 顺着链走到链尾，顺便用 vis 判环（序列串成了闭环就无解）
    static int getLinkEnd(int edge) {
        while (etoe[edge] != 0) {
            if (vis[edge] == true) {
                return -1;
            }
            vis[edge] = true;
            edge = etoe[edge];
        }
        return edge;
    }

    // 把每条链压缩成一条新边：起点 = 链头起点，终点 = 链尾终点
    static bool compress() {
        for (int i = 1; i <= m; i++) {
            if (isHead[i]) {
                int x = a[i];
                int y = b[i];
                if (etoe[i] != 0) {
                    int end = getLinkEnd(i);
                    if (end == -1) {
                        return false;
                    }
                    y = b[end];
                }
                outDeg[x]++;
                inDeg[y]++;
                edgeCnt++;
                addEdge(x, y, i);
            }
        }
        for (int i = 1; i <= n; i++) {
            if (inDeg[i] != outDeg[i]) {
                return false;
            }
        }
        for (int i = 1; i <= n; i++) {
            cur[i] = headg[i];
        }
        return true;
    }

    // 递归版，u 表示当前节点，h 表示来到当前节点的链，链头是什么边的序号
    static void euler1(int u, int h) {
        for (int e = cur[u]; e > 0; e = cur[u]) {
            cur[u] = nextg[e];
            euler1(tog[e], chainHead[e]);
        }
        path[++cntp] = h;
    }

    // 迭代版：main 默认用这个
    static void euler2(int node, int chainh) {
        stacksize = 0;
        push(node, chainh);
        while (stacksize > 0) {
            pop();
            int e = cur[u];
            if (e > 0) {
                cur[u] = nextg[e];
                push(u, h);
                push(tog[e], chainHead[e]);
            } else {
                path[++cntp] = h;
            }
        }
    }

    static void decompress() {
        ans[++cnta] = 1;
        for (int i = cntp - 1; i >= 1; i--) {
            int e = path[i];
            while (e > 0) {
                ans[++cnta] = b[e];
                e = etoe[e];
            }
        }
    }

    static bool compute() {
        if (!linkEdge()) {
            return false;
        }
        if (!compress()) {
            return false;
        }
        // euler1(1, -1);
        euler2(1, -1);
        if (cntp != edgeCnt + 1) {
            return false;
        }
        decompress();
        return cnta == m + 1;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code10_Postman1;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::m; i++) {
        cin >> C::a[i] >> C::b[i];
    }
    cin >> C::t;
    for (int i = 1, siz, idx = 0; i <= C::t; i++) {
        cin >> siz;
        C::seq[++idx] = siz;
        for (int j = 1; j <= siz; j++) {
            cin >> C::seq[++idx];
        }
    }
    bool check = C::compute();
    if (!check) {
        cout << "NIE\n";
    } else {
        cout << "TAK\n";
        for (int i = 1; i <= C::cnta; i++) {
            cout << C::ans[i] << "\n";
        }
    }
    return 0;
}
#endif