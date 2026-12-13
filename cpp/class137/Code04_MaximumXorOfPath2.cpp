// ============================================================
// 第 137 集【扩展】线性基-下  ·  Code04_MaximumXorOfPath2
// 题目：路径最大异或和（洛谷 P4151，迭代版）
//   与 Code04_MaximumXorOfPath1 同题同算法，只把 dfs 改成手动栈迭代，
//   避免 n=50000 的深链把 java 栈压爆
// 题目链接：https://www.luogu.com.cn/problem/P4151
// 原文件  ：src/class137/Code04_MaximumXorOfPath2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MaximumXorOfPath2.cpp -o Code04v2
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 路径最大异或和(迭代版)
// 一共有n个点，编号1~n，由m条无向边连接
// 每条边有权值，输入保证图是连通的，可能有环
// 找到1到n的一条路径，路径可以重复经过某些点或边
// 当一条边在路径中出现了多次时，异或的时候也要算多次
// 希望找到一条从1到n的路径，所有边权异或和尽量大，返回这个最大异或和
// 1 <= n <= 50000
// 1 <= m <= 100000
// 0 <= 边权 <= 10^18
// 测试链接 : https://www.luogu.com.cn/problem/P4151
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 说明：原 java 的 Kattio 只是把 StringTokenizer 包一层，C++ 的 cin >> 按空白切分，
// 功能完全等价（已关同步），因此不再移植 Kattio，读取逻辑一行没删。
// 原注释（Kattio 类上方，保留备查）：
// Kattio类IO效率很好，但还是不如StreamTokenizer
// 只有StreamTokenizer无法正确处理时，才考虑使用这个类
// 参考链接 : https://oi-wiki.org/lang/java-pro/

// 保留原 Java 类名
struct Code04_MaximumXorOfPath2 {

    static const int MAXN = 50001;

    static const int MAXM = 200002;

    static const int BIT = 60;

    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static long long weight[MAXM];

    inline static int cnt;

    inline static long long basis[BIT + 1];

    inline static bool visited[MAXN];

    inline static long long path[MAXN];

    static void prepare(int n) {
        cnt = 1;
        fill(head + 1, head + n + 1, 0);
        fill(basis, basis + BIT + 1, 0);
    }

    static void addEdge(int u, int v, long long w) {
        next[cnt] = head[u];
        to[cnt] = v;
        weight[cnt] = w;
        head[u] = cnt++;
    }

    static bool insert(long long num) {
        for (int i = BIT; i >= 0; i--) {
            if ((num >> i) == 1) {
                if (basis[i] == 0) {
                    basis[i] = num;
                    return true;
                }
                num ^= basis[i];
            }
        }
        return false;
    }

    // dfs迭代版
    // 不懂去看讲解118，递归改迭代的部分
    inline static int ufe[MAXN][3];

    inline static long long pstack[MAXN];

    inline static int u, f, e;

    inline static long long p;

    inline static int stackSize;

    static void push(int u, int f, int e, long long p) {
        ufe[stackSize][0] = u;
        ufe[stackSize][1] = f;
        ufe[stackSize][2] = e;
        pstack[stackSize] = p;
        stackSize++;
    }

    static void pop() {
        --stackSize;
        u = ufe[stackSize][0];
        f = ufe[stackSize][1];
        e = ufe[stackSize][2];
        p = pstack[stackSize];
    }

    static void dfs(int root) {
        stackSize = 0;
        push(root, 0, -1, 0);
        while (stackSize > 0) {
            pop();
            if (e == -1) {
                path[u] = p;
                visited[u] = true;
                e = head[u];
            } else {
                e = next[e];
            }
            if (e != 0) {
                push(u, f, e, p);
                int v = to[e];
                // 原 java 变量名是 xor，xor 在 C++ 里是 ^ 的替代记号，不能作标识符，
                // 这里改名 xr，语义完全一致。
                long long xr = p ^ weight[e];
                if (visited[v]) {
                    insert(xr ^ path[v]);
                } else {
                    push(v, u, -1, xr);
                }
            }
        }
    }

    static long long query(long long init) {
        for (int i = BIT; i >= 0; i--) {
            init = max(init, init ^ basis[i]);
        }
        return init;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    cin >> n >> m;
    Code04_MaximumXorOfPath2::prepare(n);
    for (int i = 1; i <= m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        Code04_MaximumXorOfPath2::addEdge(u, v, w);
        Code04_MaximumXorOfPath2::addEdge(v, u, w);
    }
    Code04_MaximumXorOfPath2::dfs(1);
    cout << Code04_MaximumXorOfPath2::query(Code04_MaximumXorOfPath2::path[n]) << "\n";
    cout.flush();
    return 0;
}
#endif