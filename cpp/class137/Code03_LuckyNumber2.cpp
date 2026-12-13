// ============================================================
// 第 137 集【扩展】线性基-下  ·  Code03_LuckyNumber2
// 题目：幸运数字（洛谷 P3292，迭代版）
//   与 Code03_LuckyNumber1 完全同一道题、同一套线性基 + 树上倍增，
//   唯一区别是把 dfs 改成手动栈迭代，避免 n=2*10^4 的深链爆栈
// 题目链接：https://www.luogu.com.cn/problem/P3292
// 原文件  ：src/class137/Code03_LuckyNumber2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_LuckyNumber2.cpp -o Code03v2
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 幸运数字(迭代版)
// 一共有n个点，编号1~n，由n-1条无向边连成一棵树，每个点上有数字
// 一共有q条查询，每次返回a到b的路径上，可以随意选择数字，能得到的最大异或和
// 1 <= n <= 2 * 10^4
// 1 <= q <= 2 * 10^5
// 0 <= 点上的数字 <= 2^60
// 测试链接 : https://www.luogu.com.cn/problem/P3292
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 说明：原 java 的 Kattio 只是把 StringTokenizer 包一层，C++ 的 cin >> 按空白切分，
// 功能完全等价（已关同步），因此不再移植 Kattio，读取逻辑一行没删。
// 原注释（Kattio 类上方，保留备查）：
// Kattio类IO效率很好，但还是不如StreamTokenizer
// 只有StreamTokenizer无法正确处理时，才考虑使用这个类
// 参考链接 : https://oi-wiki.org/lang/java-pro/

// 保留原 Java 类名
struct Code03_LuckyNumber2 {

    static const int MAXN = 20002;

    static const int LIMIT = 16;

    static const int BIT = 60;

    inline static long long arr[MAXN];

    inline static int head[MAXN];

    inline static int next[MAXN << 1];

    inline static int to[MAXN << 1];

    inline static int cnt;

    inline static int deep[MAXN];

    inline static int stjump[MAXN][LIMIT];

    inline static int power;

    inline static long long bases[MAXN][BIT + 1];

    inline static int levels[MAXN][BIT + 1];

    static void prepare(int n) {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        power = log2(n);
    }

    static int log2(int n) {
        int ans = 0;
        while ((1 << ans) <= (n >> 1)) {
            ans++;
        }
        return ans;
    }

    static void addEdge(int u, int v) {
        next[cnt] = head[u];
        to[cnt] = v;
        head[u] = cnt++;
    }

    // dfs迭代版
    // 不懂去看讲解118，递归改迭代的部分
    inline static int ufe[MAXN][3];

    inline static int stackSize, u, f, e;

    static void push(int u, int f, int e) {
        ufe[stackSize][0] = u;
        ufe[stackSize][1] = f;
        ufe[stackSize][2] = e;
        stackSize++;
    }

    static void pop() {
        --stackSize;
        u = ufe[stackSize][0];
        f = ufe[stackSize][1];
        e = ufe[stackSize][2];
    }

    static void dfs(int root) {
        stackSize = 0;
        push(root, 0, -1);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                deep[u] = deep[f] + 1;
                stjump[u][0] = f;
                for (int p = 1; p <= power; p++) {
                    stjump[u][p] = stjump[stjump[u][p - 1]][p - 1];
                }
                for (int i = 0; i <= BIT; i++) {
                    bases[u][i] = bases[f][i];
                    levels[u][i] = levels[f][i];
                }
                insertReplace(arr[u], deep[u], bases[u], levels[u]);
                e = head[u];
            } else {
                e = next[e];
            }
            if (e != 0) {
                push(u, f, e);
                if (to[e] != f) {
                    push(to[e], u, -1);
                }
            }
        }
    }

    static bool insertReplace(long long curv, int curl, long long* basis, int* level) {
        for (int i = BIT; i >= 0; i--) {
            if ((curv >> i) == 1) {
                if (basis[i] == 0) {
                    basis[i] = curv;
                    level[i] = curl;
                    return true;
                }
                if (curl > level[i]) {
                    long long tmp1 = curv;
                    curv = basis[i];
                    basis[i] = tmp1;
                    int tmp2 = level[i];
                    level[i] = curl;
                    curl = tmp2;
                }
                curv ^= basis[i];
            }
        }
        return false;
    }

    static int lca(int x, int y) {
        if (deep[x] < deep[y]) {
            int tmp = x;
            x = y;
            y = tmp;
        }
        for (int p = power; p >= 0; p--) {
            if (deep[stjump[x][p]] >= deep[y]) {
                x = stjump[x][p];
            }
        }
        if (x == y) {
            return x;
        }
        for (int p = power; p >= 0; p--) {
            if (stjump[x][p] != stjump[y][p]) {
                x = stjump[x][p];
                y = stjump[y][p];
            }
        }
        return stjump[x][0];
    }

    inline static long long basis[BIT + 1];

    static long long query(int x, int y) {
        int lca = Code03_LuckyNumber2::lca(x, y);
        long long* basisx = bases[x];
        int* levelx = levels[x];
        long long* basisy = bases[y];
        int* levely = levels[y];
        fill(basis, basis + BIT + 1, 0);
        for (int i = BIT; i >= 0; i--) {
            long long num = basisx[i];
            if (levelx[i] >= deep[lca] && num != 0) {
                basis[i] = num;
            }
        }
        for (int i = BIT; i >= 0; i--) {
            long long num = basisy[i];
            if (levely[i] >= deep[lca] && num != 0) {
                for (int j = i; j >= 0; j--) {
                    if ((num >> j) == 1) {
                        if (basis[j] == 0) {
                            basis[j] = num;
                            break;
                        }
                        num ^= basis[j];
                    }
                }
            }
        }
        long long ans = 0;
        for (int i = BIT; i >= 0; i--) {
            ans = max(ans, ans ^ basis[i]);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, q;
    cin >> n >> q;
    Code03_LuckyNumber2::prepare(n);
    for (int i = 1; i <= n; i++) {
        cin >> Code03_LuckyNumber2::arr[i];
    }
    for (int i = 1, u, v; i < n; i++) {
        cin >> u >> v;
        Code03_LuckyNumber2::addEdge(u, v);
        Code03_LuckyNumber2::addEdge(v, u);
    }
    Code03_LuckyNumber2::dfs(1);
    for (int i = 1, x, y; i <= q; i++) {
        cin >> x >> y;
        cout << Code03_LuckyNumber2::query(x, y) << "\n";
    }
    cout.flush();
    return 0;
}
#endif