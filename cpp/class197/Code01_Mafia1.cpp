// ============================================================
// 第 197 集【挺难】2-SAT与优化建图的更多题目  ·  Code01_Mafia1
// 题目：黑手党（CF587D Duff in Mafia）
//    n 个点、m 条无向边，每条边有色 c 和破坏时间 t。
//    选若干边当「摧毁边」、剩下的当「幸存边」，要求：
//      1) 任意两条摧毁边不能共端点（摧毁边是匹配）
//      2) 任意两条同色的幸存边不能共端点
//    摧毁耗时 = max(摧毁边的 t)，要求最小化，输出任一最优方案。
// 题目链接：https://www.luogu.com.cn/problem/CF587D
//          https://codeforces.com/problemset/problem/587/D
// 原文件  ：src/class197/Code01_Mafia1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_Mafia1.cpp -o Code01
// 说明    ：ACM 模式，提交时把结构体名改成 Main。
//          2-SAT 变量 x[i]=true 表示第 i 条边被摧毁；
//          二分答案 limit，只让 t<=limit 的边当摧毁边，再做 2-SAT 判定。
//          Java 的 int[][] arr 这里用 struct Node（作者 C++ 版就是这么写的），
//          字段名保留原注释里的 eid / nid / color。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 边的序号、所属节点、边的颜色
struct Node {
    int eid, nid, color;
};

// 按 节点 升序、同节点按 颜色 升序
bool NodeCmp(const Node& a, const Node& b) {
    if (a.nid != b.nid) {
        return a.nid < b.nid;
    }
    return a.color < b.color;
}

// 保留原 Java 类名
struct Code01_Mafia1 {

    static const int MAXM = 50001;
    static const int MAXT = 500001;
    static const int MAXE = 1000001;

    inline static int n, m, k, maxt, cntt;

    // 边拆成两个端点，arr[2i-1]、arr[2i] 是同一条边的两个「节点-颜色」记录
    inline static Node arr[MAXM << 1];

    // 边的破坏时间
    inline static int destroyTime[MAXM];

    // 2-SAT 建图，链式前向星
    inline static int head[MAXT];
    inline static int nxt[MAXE];
    inline static int to[MAXE];
    inline static int cntg;

    inline static int group[MAXM];
    inline static int gsiz;

    inline static int dfn[MAXT];
    inline static int low[MAXT];
    inline static int cntd;

    inline static int sta[MAXT];
    inline static int top;

    inline static int belong[MAXT];
    inline static int sccCnt;

    inline static int ansTime;
    inline static int ansSize;
    inline static int ansArr[MAXM];

    static void addEdge(int u, int v) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        head[u] = cntg;
    }

    // tarjan 递归深度 = 一条链上的点数，最坏 O(点数)（点数最多约 4m）。
    // 判题机栈够用；本地 Windows 测试请用较小的 m。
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

    // i 与 i+m 是同一个变量的两个取值
    static int other(int i) {
        return i <= m ? i + m : i - m;
    }

    // 前后缀优化建图
    // 一组点里「至多选一个」：x -> 其它所有点取反，用前后缀链把 O(siz^2) 条边压成 O(siz) 条
    static void groupLink() {
        if (gsiz > 1) {
            cntt++;
            addEdge(cntt, other(group[1]));
            for (int i = 2; i <= gsiz; i++) {
                cntt++;
                addEdge(cntt, other(group[i]));
                addEdge(group[i], cntt - 1);
                addEdge(cntt, cntt - 1);
            }
            cntt++;
            addEdge(cntt, other(group[gsiz]));
            for (int i = gsiz - 1; i >= 1; i--) {
                cntt++;
                addEdge(cntt, other(group[i]));
                addEdge(group[i], cntt - 1);
                addEdge(cntt, cntt - 1);
            }
        }
    }

    static void buildGraph(int limit) {
        cntt = m << 1;
        // 时间超过 limit 的边不能选为摧毁边：x[i] -> !x[i]
        for (int i = 1; i <= m; i++) {
            if (destroyTime[i] > limit) {
                addEdge(i, i + m);
            }
        }
        // 同一个点上连着的所有边：摧毁边两两不相邻 => 选了一条，同点的其它边都不能选
        for (int l = 1, r = 1; l <= k; l = ++r) {
            int curx = arr[l].nid;
            while (r + 1 <= k && curx == arr[r + 1].nid) {
                r++;
            }
            gsiz = 0;
            for (int i = l; i <= r; i++) {
                group[++gsiz] = arr[i].eid;
            }
            groupLink();
        }
        // 同一个点上同色的所有边：幸存边两两不相邻 => 同色里最多留一条幸存 => 最多一条不被摧毁
        for (int l = 1, r = 1; l <= k; l = ++r) {
            int curx = arr[l].nid;
            int curc = arr[l].color;
            while (r + 1 <= k && curx == arr[r + 1].nid && curc == arr[r + 1].color) {
                r++;
            }
            gsiz = 0;
            for (int i = l; i <= r; i++) {
                group[++gsiz] = other(arr[i].eid);
            }
            groupLink();
        }
    }

    static void clear() {
        for (int i = 1; i <= cntt; i++) {
            head[i] = dfn[i] = belong[i] = 0;
        }
        cntt = cntg = cntd = top = sccCnt = 0;
    }

    static bool getAns(int limit) {
        buildGraph(limit);
        for (int i = 1; i <= m << 1; i++) {
            if (dfn[i] == 0) {
                tarjan(i);
            }
        }
        bool check = true;
        for (int i = 1; i <= m; i++) {
            if (belong[i] == belong[i + m]) {
                check = false;
                break;
            }
        }
        if (check) {
            // belong 小的取 true（tarjan 是逆拓扑序，所以小的在拓扑序后面）
            ansTime = ansSize = 0;
            for (int i = 1; i <= m; i++) {
                if (belong[i] < belong[i + m]) {
                    ansTime = max(ansTime, destroyTime[i]);
                    ansArr[++ansSize] = i;
                }
            }
        }
        clear();
        return check;
    }

    // 二分答案：limit 越大越容易满足（可行单调）
    static bool compute() {
        sort(arr + 1, arr + k + 1, NodeCmp);
        int l = 1, r = maxt, mid;
        bool hasAns = false;
        while (l <= r) {
            mid = (l + r) >> 1;
            if (getAns(mid)) {
                hasAns = true;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return hasAns;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_Mafia1;
    cin >> C::n >> C::m;
    C::maxt = 0;
    for (int i = 1, x, y, c, t; i <= C::m; i++) {
        cin >> x >> y >> c >> t;
        C::arr[++C::k].eid = i;
        C::arr[C::k].nid = x;
        C::arr[C::k].color = c;
        C::arr[++C::k].eid = i;
        C::arr[C::k].nid = y;
        C::arr[C::k].color = c;
        C::destroyTime[i] = t;
        C::maxt = max(C::maxt, t);
    }
    bool check = C::compute();
    if (check) {
        cout << "Yes" << '\n';
        cout << C::ansTime << " " << C::ansSize << '\n';
        for (int i = 1; i <= C::ansSize; i++) {
            cout << C::ansArr[i] << " ";
        }
        cout << '\n';
    } else {
        cout << "No" << '\n';
    }
    return 0;
}
#endif