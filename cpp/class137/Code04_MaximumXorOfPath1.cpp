// ============================================================
// 第 137 集【扩展】线性基-下  ·  Code04_MaximumXorOfPath1
// 题目：路径最大异或和（洛谷 P4151，递归版）
//   连通无向带权图，路径可重复走点和边，求 1 到 n 的边权异或和最大值
// 题目链接：https://www.luogu.com.cn/problem/P4151
// 原文件  ：src/class137/Code04_MaximumXorOfPath1.java
// 编译    ：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 Code04_MaximumXorOfPath1.cpp -o Code04
// 注意    ：n 可达 50000，dfs 递归深度最坏 50000 层，
//           Windows 下必须给大栈：-Wl,--stack,268435456
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 路径最大异或和(递归版)
// 一共有n个点，编号1~n，由m条无向边连接
// 每条边有权值，输入保证图是连通的，可能有环
// 找到1到n的一条路径，路径可以重复经过某些点或边
// 当一条边在路径中出现了多次时，异或的时候也要算多次
// 希望找到一条从1到n的路径，所有边权异或和尽量大，返回这个最大异或和
// 1 <= n <= 50000
// 1 <= m <= 100000
// 0 <= 边权 <= 10^18
// 测试链接 : https://www.luogu.com.cn/problem/P4151
// 提交以下的code，提交时请把类名改成"Main"
// C++这么写能通过，java会因为递归层数太多而爆栈
// java能通过的写法参考本节课Code04_MaximumXorOfPath2文件

// 说明：原 java 的 Kattio 只是把 StringTokenizer 包一层，C++ 的 cin >> 按空白切分，
// 功能完全等价（已关同步），因此不再移植 Kattio，读取逻辑一行没删。
// 原注释（Kattio 类上方，保留备查）：
// Kattio类IO效率很好，但还是不如StreamTokenizer
// 只有StreamTokenizer无法正确处理时，才考虑使用这个类
// 参考链接 : https://oi-wiki.org/lang/java-pro/

// 保留原 Java 类名
struct Code04_MaximumXorOfPath1 {

    static const int MAXN = 50001;

    static const int MAXM = 200002;

    static const int BIT = 60;

    // 链式前向星
    inline static int head[MAXN];

    inline static int next[MAXM];

    inline static int to[MAXM];

    inline static long long weight[MAXM];

    inline static int cnt;

    // 所有环的异或和构建的线性基
    inline static long long basis[BIT + 1];

    // 某个节点在dfs过程中是否被访问过
    inline static bool visited[MAXN];

    // 从头结点到当前节点的异或和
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

    static void dfs(int u, int f, long long p) {
        path[u] = p;
        visited[u] = true;
        for (int e = head[u]; e != 0; e = next[e]) {
            int v = to[e];
            if (v != f) {
                // 原 java 变量名是 xor，而 xor 在 C++ 里是 ^ 的替代记号（关键字），
                // 不能作标识符，这里改名 xr，语义完全一致。
                long long xr = p ^ weight[e];
                if (visited[v]) {
                    insert(xr ^ path[v]);
                } else {
                    dfs(v, u, xr);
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
    Code04_MaximumXorOfPath1::prepare(n);
    for (int i = 1; i <= m; i++) {
        int u, v;
        long long w;
        cin >> u >> v >> w;
        Code04_MaximumXorOfPath1::addEdge(u, v, w);
        Code04_MaximumXorOfPath1::addEdge(v, u, w);
    }
    Code04_MaximumXorOfPath1::dfs(1, 0, 0);
    cout << Code04_MaximumXorOfPath1::query(Code04_MaximumXorOfPath1::path[n]) << "\n";
    cout.flush();
    return 0;
}
#endif