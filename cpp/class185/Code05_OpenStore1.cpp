// ============================================================
// 第 185 集【挺难】点分树和动态点分治  ·  Code05_OpenStore1
// 题目：开店（洛谷 P3241，强制在线）
//   n 个点的带权树，第 i 个点有年龄 age[i]。
//   m 次询问 u l r：问所有「年龄在 [l, r]」的点到 u 的距离之和。
//   输入的 l、r 是加密的：l = (lastAns + l) % A，r = (lastAns + r) % A，
//   算完若 l > r 就交换。1 <= n <= 1.5e5，1 <= m <= 2e5，0 <= 年龄 < A。
// 题目链接：https://www.luogu.com.cn/problem/P3241
// 原文件  ：src/class185/Code05_OpenStore1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_OpenStore1.cpp -o Code05_OpenStore1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           两层数组共 4M 个 int/long long，静态内存约 96MB，别开小。
//           为避开 std::sort 的名字冲突，排序/查询改叫 sortList / queryList。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 这题不用线段树，用「按年龄排序 + 前缀和」：
//   对每个重心 u，把它的重心子树里所有点收集成两张表：
//     cur 表：age（年龄）与「到 u 的距离」，按 age 排序后对距离做前缀和
//     fa  表：age 与「到 centfa[u] 的距离」，同样排序 + 前缀和
//   但这两张表是所有重心共用的两个大数组，每个重心占 [curl[u], curr[u]] 这一段
// 于是「年龄落在 [l,r] 的点数 / 距离和」= 两分找到下标区间 + 前缀和相减，
// 一次 O(log n)。再沿重心树容斥 O(log n) 层，总 O(log²n)。
struct Code05_OpenStore1 {

    static const int MAXN = 200001;
    static const int MAXK = 4000001;

    inline static int n, m, A;
    inline static int age[MAXN];

    // 链式前向星
    inline static int head[MAXN];
    inline static int nxt[MAXN << 1];
    inline static int to[MAXN << 1];
    inline static int weight[MAXN << 1];
    inline static int cntg;

    // 重链剖分
    inline static int fa[MAXN];
    inline static int dep[MAXN];
    inline static int siz[MAXN];
    inline static int son[MAXN];
    inline static int top[MAXN];
    inline static int dist[MAXN];

    // 点分治
    inline static bool vis[MAXN];
    inline static int centfa[MAXN];

    // cur 列表（年龄，到当前重心距离）
    inline static int curl[MAXN];
    inline static int curr[MAXN];
    inline static int curAge[MAXK];
    inline static long long curSum[MAXK];
    inline static int cntc;

    // fa 列表（年龄，到上级重心距离）
    inline static int fal[MAXN];
    inline static int far[MAXN];
    inline static int faAge[MAXK];
    inline static long long faSum[MAXK];
    inline static int cntf;

    // 讲解118，递归函数改成迭代所需要的栈
    inline static int stack[MAXN][5];
    inline static int u, f, a, b, e;
    inline static int stacksize;

    static void push(int u, int f, int a, int b, int e) {
        stack[stacksize][0] = u;
        stack[stacksize][1] = f;
        stack[stacksize][2] = a;
        stack[stacksize][3] = b;
        stack[stacksize][4] = e;
        stacksize++;
    }

    static void pop() {
        --stacksize;
        u = stack[stacksize][0];
        f = stack[stacksize][1];
        a = stack[stacksize][2];
        b = stack[stacksize][3];
        e = stack[stacksize][4];
    }

    static void addEdge(int u, int v, int w) {
        nxt[++cntg] = head[u];
        to[cntg] = v;
        weight[cntg] = w;
        head[u] = cntg;
    }

    // 重链剖分收集信息递归版，java 会爆栈，C++ 不会
    static void dfs1(int u, int f, int dis) {
        fa[u] = f;
        dep[u] = dep[f] + 1;
        dist[u] = dis;
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            if (v != f) {
                dfs1(v, u, dis + w);
            }
        }
        for (int ei = head[u], v; ei > 0; ei = nxt[ei]) {
            v = to[ei];
            if (v != f) {
                siz[u] += siz[v];
                if (son[u] == 0 || siz[son[u]] < siz[v]) {
                    son[u] = v;
                }
            }
        }
    }

    static void dfs2(int u, int t) {
        top[u] = t;
        if (son[u] == 0) {
            return;
        }
        dfs2(son[u], t);
        for (int e = head[u], v; e > 0; e = nxt[e]) {
            v = to[e];
            if (v != fa[u] && v != son[u]) {
                dfs2(v, v);
            }
        }
    }

    // dfs1 改成迭代版
    static void dfs3(int cur, int father, int distance) {
        stacksize = 0;
        push(cur, father, distance, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                fa[u] = f;
                dep[u] = dep[f] + 1;
                dist[u] = a;
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, a, 0, e);
                int v = to[e];
                int w = weight[e];
                if (v != f) {
                    push(v, u, a + w, 0, -1);
                }
            } else {
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != f) {
                        siz[u] += siz[v];
                        if (son[u] == 0 || siz[son[u]] < siz[v]) {
                            son[u] = v;
                        }
                    }
                }
            }
        }
    }

    // dfs2 改成迭代版
    static void dfs4(int cur, int tag) {
        stacksize = 0;
        push(cur, 0, 0, tag, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                top[u] = b;
                if (son[u] == 0) {
                    continue;
                }
                push(u, 0, 0, b, -2);
                push(son[u], 0, 0, b, -1);
                continue;
            } else if (e == -2) {
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, 0, 0, b, e);
                int v = to[e];
                if (v != fa[u] && v != son[u]) {
                    push(v, 0, 0, v, -1);
                }
            }
        }
    }

    static int getLca(int a, int b) {
        while (top[a] != top[b]) {
            if (dep[top[a]] <= dep[top[b]]) {
                b = fa[top[b]];
            } else {
                a = fa[top[a]];
            }
        }
        return dep[a] <= dep[b] ? a : b;
    }

    static int getDist(int x, int y) {
        return dist[x] + dist[y] - (dist[getLca(x, y)] << 1);
    }

    // 找重心需要计算子树大小的递归版，java 会爆栈，C++ 不会
    static void getSize1(int u, int fa) {
        siz[u] = 1;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (v != fa && !vis[v]) {
                getSize1(v, u);
                siz[u] += siz[v];
            }
        }
    }

    // getSize1 的迭代版
    static void getSize2(int cur, int fa) {
        stacksize = 0;
        push(cur, fa, 0, 0, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                siz[u] = 1;
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, 0, 0, e);
                int v = to[e];
                if (v != f && !vis[v]) {
                    push(v, u, 0, 0, -1);
                }
            } else {
                for (int ei = head[u]; ei > 0; ei = nxt[ei]) {
                    int v = to[ei];
                    if (v != f && !vis[v]) {
                        siz[u] += siz[v];
                    }
                }
            }
        }
    }

    static int getCentroid(int u, int fa) {
        // getSize1(u, fa);
        getSize2(u, fa);
        int half = siz[u] >> 1;
        bool find = false;
        while (!find) {
            find = true;
            for (int e = head[u]; e > 0; e = nxt[e]) {
                int v = to[e];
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

    // 递归版，java 会爆栈，C++ 可以通过
    // 来到了一片连通区，当前重心是 rt，上级重心是 centfa[rt]
    // 生成两个列表，距离到当前重心的列表，距离到上级重心的列表
    static void getList1(int u, int fa, int sum, int rt) {
        curAge[++cntc] = age[u];
        curSum[cntc] = sum;
        if (centfa[rt] > 0) {
            faAge[++cntf] = age[u];
            faSum[cntf] = getDist(u, centfa[rt]);
        }
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            int w = weight[e];
            if (v != fa && !vis[v]) {
                getList1(v, u, sum + w, rt);
            }
        }
    }

    // getList1 的迭代版
    static void getList2(int cur, int father, int psum, int cen) {
        stacksize = 0;
        push(cur, father, psum, cen, -1);
        while (stacksize > 0) {
            pop();
            if (e == -1) {
                curAge[++cntc] = age[u];
                curSum[cntc] = a;
                if (centfa[b] > 0) {
                    faAge[++cntf] = age[u];
                    faSum[cntf] = getDist(u, centfa[b]);
                }
                e = head[u];
            } else {
                e = nxt[e];
            }
            if (e != 0) {
                push(u, f, a, b, e);
                int v = to[e];
                int w = weight[e];
                if (v != f && !vis[v]) {
                    push(v, u, a + w, b, -1);
                }
            }
        }
    }

    static void centroidTree(int u, int fa) {
        centfa[u] = fa;
        vis[u] = true;
        curl[u] = cntc + 1;
        fal[u] = cntf + 1;
        // getList1(u, 0, 0, u);
        getList2(u, 0, 0, u);
        curr[u] = cntc;
        far[u] = cntf;
        for (int e = head[u]; e > 0; e = nxt[e]) {
            int v = to[e];
            if (!vis[v]) {
                centroidTree(getCentroid(v, u), u);
            }
        }
    }

    // 查询 x 在有序数组 arr 中的排名（第一个 >= x 的位置）
    static int kth(int arr[], int l, int r, int x) {
        int ans = r + 1;
        while (l <= r) {
            int mid = (l + r) >> 1;
            if (arr[mid] >= x) {
                ans = mid;
                r = mid - 1;
            } else {
                l = mid + 1;
            }
        }
        return ans;
    }

    // 每个对象两个属性 (age, sum)，所有对象根据年龄排序
    // java 自带的排序慢，作者手撸了双指针快排；C++ 这里仍按原码手写快排
    static void sortList(int arr[], long long sum[], int l, int r) {
        if (l >= r) {
            return;
        }
        int i = l, j = r, pivot = arr[(l + r) >> 1], tmp1;
        long long tmp2;
        while (i <= j) {
            while (arr[i] < pivot) i++;
            while (arr[j] > pivot) j--;
            if (i <= j) {
                tmp1 = arr[i];
                arr[i] = arr[j];
                arr[j] = tmp1;
                tmp2 = sum[i];
                sum[i] = sum[j];
                sum[j] = tmp2;
                i++;
                j--;
            }
        }
        sortList(arr, sum, l, j);
        sortList(arr, sum, i, r);
    }

    inline static long long nodeCnt, pathSum;

    // 下标范围 [l, r] 代表当前节点的列表，找到年龄范围 [agel, ager] 的人
    // 查到的人数设置给 nodeCnt，查到的距离总和设置给 pathSum
    static void queryList(int arr[], long long sum[], int l, int r, int agel, int ager) {
        nodeCnt = pathSum = 0;
        if (l <= r) {
            int a = kth(arr, l, r, agel);
            int b = kth(arr, l, r, ager + 1) - 1;
            if (a <= b) {
                nodeCnt = b - a + 1;
                pathSum = sum[b] - (a == l ? 0 : sum[a - 1]);
            }
        }
    }

    static long long compute(int x, int agel, int ager) {
        queryList(curAge, curSum, curl[x], curr[x], agel, ager);
        long long ans = pathSum;
        long long cnt1, sum1, cnt2, sum2;
        for (int cur = x, fa = centfa[cur]; fa > 0; cur = fa, fa = centfa[cur]) {
            queryList(curAge, curSum, curl[fa], curr[fa], agel, ager);
            cnt1 = nodeCnt;
            sum1 = pathSum;
            queryList(faAge, faSum, fal[cur], far[cur], agel, ager);
            cnt2 = nodeCnt;
            sum2 = pathSum;
            ans += sum1;
            ans -= sum2;
            ans += (cnt1 - cnt2) * getDist(x, fa);
        }
        return ans;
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
    using C = Code05_OpenStore1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    C::A = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::age[i] = in.nextInt();
    }
    for (int i = 1, u, v, w; i < C::n; i++) {
        u = in.nextInt();
        v = in.nextInt();
        w = in.nextInt();
        C::addEdge(u, v, w);
        C::addEdge(v, u, w);
    }
    // C::dfs1(1, 0, 0);
    // C::dfs2(1, 1);
    C::dfs3(1, 0, 0);
    C::dfs4(1, 1);
    C::centroidTree(C::getCentroid(1, 0), 0);
    for (int i = 1; i <= C::n; i++) {
        C::sortList(C::curAge, C::curSum, C::curl[i], C::curr[i]);
        for (int j = C::curl[i] + 1; j <= C::curr[i]; j++) {
            C::curSum[j] += C::curSum[j - 1];
        }
        C::sortList(C::faAge, C::faSum, C::fal[i], C::far[i]);
        for (int j = C::fal[i] + 1; j <= C::far[i]; j++) {
            C::faSum[j] += C::faSum[j - 1];
        }
    }
    long long lastAns = 0;
    for (int i = 1, u, l, r; i <= C::m; i++) {
        u = in.nextInt();
        l = in.nextInt();
        r = in.nextInt();
        l = (int) ((lastAns + l) % C::A);
        r = (int) ((lastAns + r) % C::A);
        if (l > r) {
            int tmp = l;
            l = r;
            r = tmp;
        }
        lastAns = C::compute(u, l, r);
        printf("%lld\n", lastAns);
    }
    return 0;
}
#endif
