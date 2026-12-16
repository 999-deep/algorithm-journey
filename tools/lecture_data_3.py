from lecture_lib import S

TOPICS = [
{
    "id": "zs-shortest-path",
    "title": "最短路：Dijkstra、Floyd、Bellman-Ford 与 Johnson",
    "essence": "最短路回答“从一点到另一点的最小代价”。非负边用 Dijkstra，小图多源用 Floyd，有负边用 Bellman-Ford，全源带负边用 Johnson。",
    "toc": True,
    "sections": [
        S("一、几个基本概念", p=[
            "图中的边有权值（长度/费用/时间），路径长度是路上边权之和。单源最短路：固定一个起点 s，求 s 到所有点的最短距离；全源最短路：求任意两点之间的最短距离。",
            "负边：边权可以为负。此时“绕一圈再回来”可能让路径越来越短（负环），最短路不存在（为 -∞）。所以有负环时算法要能报告或题目保证没有。",
            "松弛操作：如果 dist[u] 已知，且存在边 u→v 权 w，那么 dist[v] 可以尝试更新为 dist[u]+w；这就是所有最短路算法的核心动作。"
        ]),
        S("二、Dijkstra：非负边最常用", p=[
            "适用条件：所有边权非负。如果存在负边，Dijkstra 的贪心前提（已经确定的最短点不会再被更短路径更新）会失效。",
            "流程：起点 dist[s]=0，其余 INF；每次从优先队列取出当前距离最小的未确定点 u；如果取出的距离和 dist[u] 不一致说明是旧记录，跳过；否则枚举 u 的所有出边做松弛，把更短的新距离压入小根堆。",
            "为什么正确：边权非负时，当前距离最小的点不可能再通过其他未确定点绕路变得更短，因此它的 dist 已经最终确定。",
            "复杂度：O((n+m) log n)（堆优化），n,m 到 2×10^5 完全可过。"
        ], code=r"""#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll INF = 4e18;

struct Edge { int to; ll w; };
int n, m, s;
vector<Edge> g[100005];
ll dist[100005];

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m >> s;
    for (int i = 0; i < m; i++) {
        int u, v; ll w; cin >> u >> v >> w;
        g[u].push_back({v, w});
    }
    fill(dist, dist + n + 1, INF);
    priority_queue<pair<ll,int>, vector<pair<ll,int>>, greater<pair<ll,int>>> pq;
    dist[s] = 0; pq.push({0, s});
    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d != dist[u]) continue;       // 过期记录
        for (auto& e : g[u]) {
            if (dist[e.to] > d + e.w) {
                dist[e.to] = d + e.w;
                pq.push({dist[e.to], e.to});
            }
        }
    }
    for (int i = 1; i <= n; i++) {
        if (dist[i] == INF) cout << -1 << ' ';
        else cout << dist[i] << ' ';
    }
    return 0;
}"""),
        S("三、Floyd：三重循环求全源", p=[
            "适用：n≤500 左右的小图，边权可以为负（但不能有负环）。用邻接矩阵 dist[i][j] 存 i 到 j 的最短距离，初始 dist[i][i]=0，有边则取最小权。",
            "核心三重循环：枚举中转点 k，再枚举起点 i 和终点 j，如果 dist[i][k]+dist[k][j] < dist[i][j] 就更新。k 必须在最外层，表示“只允许经过 0..k 这些中转点”。",
            "复杂度 O(n³)。n=500 时 1.25×10^8 次，C++ 开 O2 能过；n=1000 就太慢。"
        ], code=r"""for (int k = 1; k <= n; k++)
    for (int i = 1; i <= n; i++)
        if (dist[i][k] < INF)
            for (int j = 1; j <= n; j++)
                if (dist[k][j] < INF && dist[i][j] > dist[i][k] + dist[k][j])
                    dist[i][j] = dist[i][k] + dist[k][j];""", warn="循环顺序不能把 k 写在里面，否则不是 Floyd；距离相加前判断 INF，防止溢出。"),
        S("四、Bellman-Ford 与负环", p=[
            "适用：有负边、n 较小（n≤几千，m≤几万）。做法：把所有边存起来，进行 n-1 轮松弛，每轮枚举所有边尝试更新。为什么 n-1 轮？一条不重复点的最短路径最多 n-1 条边。",
            "判负环：做完 n-1 轮后再枚举一遍所有边，如果还能松弛，说明存在从起点可达的负环。",
            "SPFA 是 Bellman-Ford 的队列优化版，随机图很快，但最坏 O(nm)，比赛遇到卡 SPFA 的数据会超时；没有特别理由优先用堆优化 Dijkstra，有负边且规模小再考虑 Bellman-Ford。"
        ], code=r"""struct Edge { int u, v; ll w; };
vector<Edge> edges;
fill(dist, dist + n + 1, INF);
dist[s] = 0;
for (int i = 1; i < n; i++) {
    bool changed = false;
    for (auto& e : edges) {
        if (dist[e.u] < INF && dist[e.v] > dist[e.u] + e.w) {
            dist[e.v] = dist[e.u] + e.w;
            changed = true;
        }
    }
    if (!changed) break; // 提前结束
}
// 再做一轮，如果还能松弛则存在负环"""),
        S("五、Johnson：全源最短路 + 负边", p=[
            "问题：n 到 500、m 到较大，且有负边，不能用 Floyd（太慢）也不能直接跑 n 次 Dijkstra（负边不行）。",
            "Johnson 思路：加一个虚拟源点 0，向所有点连一条权为 0 的边；用 Bellman-Ford/SPFA 求出从 0 到每个点的最短距离 h[v]（因为 0→v 权 0，h 不会无穷大；若有负环则报错）。",
            "重加权：把每条边 (u,v,w) 改成 w' = w + h[u] - h[v]。由 h[v] ≤ h[u]+w 可知 w' ≥ 0，于是可以用 Dijkstra！并且新图与原图的最短路径一一对应：原图中 s→v 的最短距离 = 新图中 s→v 的最短距离 - h[s] + h[v]。",
            "复杂度：Bellman-Ford 一次 O(nm) + n 次 Dijkstra O(n(m log n))，比 Floyd 的 O(n³) 在稀疏图上快很多。"
        ], code=r"""// 核心：SPFA 求势能 h，再重加权跑 n 次 Dijkstra
vector<ll> h(n + 1, 0); // 相当于虚拟源 0 向所有点连 0 边，初值都为 0
queue<int> q; vector<bool> inq(n + 1, true);
for (int i = 1; i <= n; i++) q.push(i);
while (!q.empty()) {
    int u = q.front(); q.pop(); inq[u] = false;
    for (auto& e : g[u]) {
        if (h[e.to] > h[u] + e.w) {
            h[e.to] = h[u] + e.w;
            if (!inq[e.to]) { q.push(e.to); inq[e.to] = true; }
        }
    }
}
// 重加权后的 Dijkstra：边权 w' = w + h[u] - h[v] >= 0
// 从 s 跑完 Dijkstra 得 d'[v]，原图距离 = d'[v] - h[s] + h[v]""", note="若 SPFA 过程中某个点入队次数超过 n，说明存在负环，全源最短路无定义（按题目要求输出）。"),
        S("六、算法选择表", table={"head": ["场景", "算法", "复杂度"], "rows": [
            ["单源、边权非负", "堆优化 Dijkstra", "O((n+m) log n)"],
            ["多源、小图 n≤500", "Floyd", "O(n³)"],
            ["单源、有负边、无负环", "Bellman-Ford/SPFA", "O(nm) / 平均快"],
            ["全源、有负边、稀疏", "Johnson", "O(nm + n m log n)"],
            ["只问两点是否连通/步数", "BFS", "O(n+m)"]
        ]})
    ],
    "problems": [
        ("单源最短路径（标准版）", "https://www.luogu.com.cn/problem/P4779", [
            "模板题：非负边，求起点到所有点的最短路，n,m 到 10^5/2×10^5。",
            "建模：堆优化 Dijkstra，dist 用 long long，INF 设 4e18 并注意不要溢出（判断 d > INF - w 或用 4e18 配合不超过 1e9 的路径和）。",
            "坑点：过期堆元素要 `if (d != dist[u]) continue;`；输出不可达按题目要求不输出。"
        ]),
        ("Johnson 全源最短路", "https://www.luogu.com.cn/problem/P5905", [
            "模板题：n≤3000, m≤6000，可能有负边，若存在负环输出 -1，否则输出特殊格式的距离表。",
            "步骤：虚拟源 SPFA 求 h 并判负环 → 重加权 → 每个点跑一次 Dijkstra → 还原距离。",
            "坑点：输出格式可能要求求和截断，仔细看题；负环检测 SPFA 计数可能因重边误判，可以改用 Bellman-Ford（n≤3000，m=6000，n*m=1.8e7 可接受）更稳。"
        ])
    ],
    "pitfalls": [
        "Dijkstra 用于负边图 → 结果错误 → 先确认所有边权非负，否则改 Johnson/Bellman-Ford。",
        "dist 初始化不是 INF 或溢出 → 结果变成荒谬大数 → 用 4e18 且相加前判断 INF。",
        "Floyd 循环顺序写错 → 把 k 写到内层 → k 必须在最外层。",
        "Bellman-Ford 忘了判负环 → 负环时无限松弛/结果不对 → 第 n 轮还能松弛就是负环。",
        "Johnson 还原距离忘加 h[s] 减 h[v] → 距离整体偏移 → 严格按 原距离 = d' - h[s] + h[v] 还原。"
    ],
    "selfcheck": [
        ("Dijkstra 为什么不能处理负边？", "贪心前提被破坏：一个距离已经确定的点可能通过负边被更短路径更新，队列取出的顺序不再保证最终性。"),
        ("n=500 的稠密图，Floyd 和 n 次 Dijkstra 哪个更合适？", "Floyd O(n³)=1.25×10^8 常数小、实现简单；稀疏时 n 次 Dijkstra 更好，稠密也可比较常数。"),
        ("Johnson 重加权后为什么边权非负？", "由 h[v] ≤ h[u]+w（最短距离三角不等式）移项得 w+h[u]-h[v] ≥ 0。"),
        ("Bellman-Ford 进行 n-1 轮的原因？", "不含重复点的简单路径最多 n-1 条边，逐轮至少确定一条边的最短路径。")
    ],
    "links": [("洛谷 P4779 单源最短路径", "https://www.luogu.com.cn/problem/P4779"), ("洛谷 P5905 Johnson 全源最短路", "https://www.luogu.com.cn/problem/P5905")]
},
{
    "id": "zs-hash",
    "title": "哈希：把“东西”变成能 O(1) 查的编号",
    "essence": "哈希把一个对象（数、字符串、坐标、二维点）映射成一个整数 key，用数组或哈希表做到 O(1) 插入、查询、判重；字符串哈希和前缀哈希还能 O(1) 判断子串相等。",
    "toc": True,
    "sections": [
        S("一、哈希的思想与两类用法", p=[
            "生活中的例子：图书馆用索书号把书放到固定架子；找书直接看编号，不用一本本翻。哈希就是给对象算一个“编号”。",
            "比赛里两类用法：",
            "1）计数/判重：统计每个数/字符串出现次数、判断是否出现过。值域小（如成绩 0..100）直接开桶数组；值域大就用 std::unordered_map 或 std::map。",
            "2）字符串哈希：把字符串看成一个 base 进制数，用 unsigned long long 自然溢出或取模，实现子串比较、回文判断、最长重复子串等。"
        ]),
        S("二、计数：数组、map、unordered_map 怎么选", p=[
            "值域明确且小（比如 a[i]≤10^6），直接开 int cnt[1000005]，O(1) 最快。",
            "值域大但元素不多、需要按 key 排序遍历，用 std::map（O(log n)）。",
            "只需要快速查/计数、不要求有序，用 std::unordered_map（平均 O(1)），但要注意哈希碰撞可能退化。",
            "如果 key 是 int，也可以直接用数组（离散化前先看值域是否允许）。"
        ], code=r"""// 统计每个数出现次数
unordered_map<long long, int> cnt;
for (int i = 0; i < n; i++) {
    long long x; cin >> x;
    cnt[x]++;
}
// 输出时注意 unordered_map 遍历顺序不确定

map<int, int> mp; // 有序，O(log n)
mp[x]++;"""),
        S("三、字符串哈希：把字符串变成数", p=[
            "设字符映射到数字（如 s[i]-'a'+1），选一个 base（常用 131、13331），把字符串 s 当作多项式：",
            "hash(s) = c0*base^(n-1) + c1*base^(n-2) + ... + c(n-1)。",
            "递推计算前缀哈希：pre[i] = pre[i-1]*base + c[i]。这样每个前缀的哈希 O(1) 算出；要取子串 [l,r] 的哈希，需要减去前面部分并乘上长度相关的幂：",
            "sub = pre[r] - pre[l-1]*powBase[r-l+1]。",
            "用 unsigned long long 存，溢出自动按 2^64 取模；这很方便，但存在被构造碰撞的风险；严格题可以双哈希（两个不同 base 或 mod）。"
        ], code=r"""typedef unsigned long long ull;
const int N = 100005, BASE = 131;
ull pre[N], pw[N];

void init() {
    pw[0] = 1;
    for (int i = 1; i < N; i++) pw[i] = pw[i-1] * BASE;
}
ull getHash(const string& s) {
    ull h = 0;
    for (char c : s) h = h * BASE + (unsigned char)c;
    return h;
}
// 预处理前缀哈希
pre[0] = 0;
for (int i = 1; i <= (int)s.size(); i++)
    pre[i] = pre[i-1] * BASE + (unsigned char)s[i-1];
// 子串 s[l..r]（1-index）的哈希
ull subHash(int l, int r) {
    return pre[r] - pre[l-1] * pw[r-l+1];
}"""),
        S("四、手推一次字符串哈希", p=[
            "s=\"abc\"，取 ASCII 值参与（a=97,b=98,c=99），BASE=131。",
            "pre[0]=0；pre[1]=0*131+97=97；pre[2]=97*131+98=12707+98=12805；pre[3]=12805*131+99=1677455+99=1677554。",
            "子串 \"bc\"（l=2,r=3）：pre[3]-pre[1]*pw[2] = 1677554 - 97*17161 = 1677554 - 1664617 = 12937；而直接算 hash(\"bc\")=98*131+99=12838+99=12937，一致。",
            "注意：若 l=1，pre[0] 是 0，公式同样成立。"
        ]),
        S("五、其他哈希技巧", ul=[
            "坐标打包：把二维点 (x,y) 映射成 x*(范围)+y 或 pair 哈希，注意 x,y 不能溢出，可用 struct 自己写 hash。",
            "异或前缀和：统计区间内出现奇数次的数，可以用前缀异或；但这和哈希不同，哈希用于精确 key 查找。",
            "离散化：把很大的数值域压缩到 1..k，本身就是“排序后去重再二分/哈希映射”，常用于桶计数或树状数组。"
        ], code=r"""// 二维点打包成 long long key（要求 0 <= y <= M）
long long key = 1LL * x * (M + 1) + y;""")
    ],
    "problems": [
        ("字符串哈希", "https://www.luogu.com.cn/problem/P3370", [
            "题意：给 n 个字符串，求不同的字符串个数。",
            "建模：读入每个字符串，计算哈希并插入 set<ull> 或排序去重；答案就是集合大小。",
            "坑点：单哈希在极端数据可能碰撞，但本题一般允许 ull 自然溢出；严谨可双哈希或直接用 set<string>（n 较小就够）。"
        ]),
        ("A-B 数对", "https://www.luogu.com.cn/problem/P1102", [
            "题意：给 n 个数和一个 C，求满足 A-B=C 的数对个数。",
            "建模：统计每个数的出现次数，遍历 B，答案加上 C+B 出现的次数；即答案 += cnt[B+C]。",
            "坑点：C 可能为 0，此时每个数对自身贡献，答案要用 long long；unordered_map 用 long long 存键和计数。"
        ])
    ],
    "pitfalls": [
        "字符串哈希子串公式少乘幂或下标错 → 取子串结果不对 → 用 \"abc\" 手推验证 l=2,r=3。",
        "unordered_map 被卡超时 → 单次查询 O(1) 但最坏 O(n) → 改用 map 或对 unordered_map 做 reserve/自定义哈希。",
        "计数忘记清空多组数据 → 上一组残留 → 每组重新定义或 clear。",
        "数组桶开太小 → 值域超过数组大小越界 → 看数据范围再决定数组大小或改 unordered_map。",
        "字符串字符没有映射到正数/统一处理 → 哈希弱/碰撞 → 用 `(unsigned char)c` 或 `c-'a'+1`。"
    ],
    "selfcheck": [
        ("值域 0..100 的计数题应该用什么？", "直接开 int cnt[101] 桶数组，O(1) 最快。"),
        ("子串哈希公式中为什么要减 pre[l-1]*pw[len]？", "前缀哈希把前面的字符也乘进了高位，减掉它再对齐全子串长度就得到子串本身的哈希。"),
        ("unordered_map 一定比 map 快吗？", "平均快，但最坏情况会退化成 O(n) 且常数大；对时间敏感或有攻击数据时可能用 map 更稳。"),
        ("如何把两个整数 (x,y) 作为哈希表 key？", "可以打包成 x*(M+1)+y（确保不溢出且范围已知），或自定义 pair 的哈希函数。")
    ],
    "links": [("洛谷 P3370 字符串哈希", "https://www.luogu.com.cn/problem/P3370"), ("洛谷 P1102 A-B 数对", "https://www.luogu.com.cn/problem/P1102")]
},
{
    "id": "zs-comb",
    "title": "排列组合与容斥：数清方案数，别忘了取模",
    "essence": "组合计数解决“有多少种选法/排法”。小范围用杨辉三角和阶乘逆元，大 n 小模数用 Lucas 定理，重复/限制条件用容斥去重。",
    "toc": True,
    "sections": [
        S("一、加法原理与乘法原理", p=[
            "做一件事有两类互斥方法，方法数分别是 a、b，总方法数 a+b（分类用加法）。",
            "做一件事分两步，第一步有 a 种，第二步有 b 种，总方法数 a×b（分步用乘法）。",
            "排列：从 n 个不同物品中选 k 个排成一列，顺序有关，数量 A(n,k)=n!/(n-k)!。",
            "组合：从 n 个不同物品中选 k 个组成一组，顺序无关，数量 C(n,k)=n!/(k!(n-k)!)；也记作 binom(n,k)。"
        ]),
        S("二、模运算下的组合数：阶乘 + 逆元", p=[
            "比赛结果常常对 1e9+7 或 998244353 取模。组合数含除法，不能直接对分子分母取模，需要把除法变成乘逆元：a / b mod MOD = a * b^(MOD-2) mod MOD（要求 MOD 是质数且 b 不是 MOD 的倍数）。",
            "预处理 fact[i]=i! mod MOD 和 invfact[i]=(i!)^-1 mod MOD；其中 invfact[N]=powmod(fact[N], MOD-2)，然后倒推 invfact[i-1]=invfact[i]*i。这样 C(n,k)  O(1) 查询。",
            "前提：n < MOD 且 MOD 是质数。n 大到超过 MOD 时，阶乘里会出现 MOD 因子变为 0，不能直接除，需要 Lucas 定理。"
        ], code=r"""const long long MOD = 1e9 + 7;
const int N = 200005;
long long fact[N], invfact[N];

long long modpow(long long a, long long b) {
    long long r = 1;
    while (b) {
        if (b & 1) r = r * a % MOD;
        a = a * a % MOD;
        b >>= 1;
    }
    return r;
}
void initComb(int n) {
    fact[0] = 1;
    for (int i = 1; i <= n; i++) fact[i] = fact[i-1] * i % MOD;
    invfact[n] = modpow(fact[n], MOD - 2);
    for (int i = n; i >= 1; i--) invfact[i-1] = invfact[i] * i % MOD;
}
long long C(int n, int k) {
    if (k < 0 || k > n) return 0;
    return fact[n] * invfact[k] % MOD * invfact[n-k] % MOD;
}"""),
        S("三、杨辉三角：小范围与不取模时的辅助", p=[
            "C(n,k) = C(n-1,k-1) + C(n-1,k)。这个递推不涉及除法，n≤2000 时可以直接打表，既能取模也能用于判断奇偶等性质。",
            "手推 n=4 行：1；1 1；1 2 1；1 3 3 1；1 4 6 4 1。第 4 行第 2 个数 C(4,2)=6。"
        ], code=r"""long long C[2005][2005];
for (int i = 0; i <= n; i++) {
    C[i][0] = C[i][i] = 1;
    for (int j = 1; j < i; j++)
        C[i][j] = (C[i-1][j-1] + C[i-1][j]) % MOD;
}"""),
        S("四、Lucas 定理：n 很大、模数很小", p=[
            "适用：p 是质数，n,k 可能到 10^18，但 p 较小（如 10007、1e5）。",
            "定理：把 n、k 写成 p 进制，C(n,k) mod p = 逐位 C(n_i, k_i) mod p 的乘积；只要某一位 k_i > n_i，结果就是 0。",
            "为什么？利用二项式定理在模 p 下的性质 (1+x)^p ≡ 1+x^p (mod p)，按 p 进制拆开即可。这里不展开严格证明，先记住：只要 p 是质数，逐位拆分后每位的 C(n_i,k_i) 都可以用 p 以内的阶乘表算。"
        ], code=r"""long long lucas(long long n, long long k, long long p) {
    if (k == 0) return 1;
    if (k % p > n % p) return 0;
    return lucas(n / p, k / p, p) * Csmall(n % p, k % p, p) % p;
}
// Csmall(n,k,p) 用 p 以内的阶乘/逆元，或杨辉三角 O(p^2) 预处理
// 注意 p 比较小时直接预处理 0..p-1 的阶乘；p 是质数才可用""", note="Lucas 只能在模数为质数时用。若模数是合数，需要中国剩余定理/扩展 Lucas，属于更进阶内容。"),
        S("五、容斥原理：去重", p=[
            "求“至少满足一个条件”的数量：|A∪B| = |A|+|B|-|A∩B|；三个集合：加单、减双、加三。",
            "常见用法：求 1..n 中不被 a 或 b 整除的数 = n - n/a - n/b + n/lcm(a,b)。",
            "有限制条件的排列/选数问题，可以先算无限制总数，减去不合法情况；不合法有多种重叠时用容斥。"
        ], code=r"""// 1..n 中不能被 a 也不能被 b 整除的数的个数
long long l = lcm(a, b);
long long ans = n - n / a - n / b + n / l;""")
    ],
    "problems": [
        ("组合数问题", "https://www.luogu.com.cn/problem/P2822", [
            "题意：多组询问，求有多少对 (i,j)（0≤j≤i≤n）满足 C(i,j) 是 k 的倍数。",
            "建模：n≤2000，直接用杨辉三角递推 C(i,j) mod k，并维护二维前缀和：sum[i][j] 表示矩阵前 i 行 j 列中满足条件的个数。每组询问 O(1)。",
            "坑点：C(0,0)=1 是否算待看题；j 只到 i，但前缀和补成方阵方便查询；k 可能是合数，递推取模不除以任何数，所以安全。"
        ]),
        ("卢卡斯定理", "https://www.luogu.com.cn/problem/P3807", [
            "模板题：给 n,m,p，求 C(n+m,m) mod p，p 为质数但不一定很大。",
            "建模：预处理 p 以内阶乘/逆元（p 最大约 1e5），套 lucas(n+m,m,p)。",
            "坑点：n,m 到 1e18 要用 long long；p 每次可能不同，按每组重新预处理；结果是 p 进制逐位乘，别漏 return 1 的基础情况。"
        ])
    ],
    "pitfalls": [
        "对组合数直接 fact[n]/fact[k]*... 取模 → 除法不能直接做 → 用逆元 invfact。",
        "n≥MOD 时仍用阶乘逆元表 → fact[n] 变 0 无法求逆 → 改用 Lucas 并确保 n 的逐位拆分。",
        "Lucas 中 k%p>n%p 仍继续算 → 结果非 0 → 这一位组合数本来就是 0，直接返回 0。",
        "容斥符号交替写错 → 重复计数没去 → 按“加奇数个、减偶数个”的集合大小规律检查。",
        "忘记取模或乘法溢出 → 用 long long 且每步取模。"
    ],
    "selfcheck": [
        ("C(5,2) 等于多少？用阶乘表达是？", "10；5!/(2!3!)。"),
        ("为什么组合数取模要用逆元？", "模运算下除法不封闭，需要乘以分母的模逆元（模为质数时 b^(p-2)）。"),
        ("Lucas 定理适用的前提是什么？", "模数 p 必须是质数；若是合数不能用简单 Lucas。"),
        ("从 1..n 中选 k 个数且不能同时选相邻两个，怎么想？", "常用插空法/转化：把选了 k 个看成在 n-k 个空里放，或转成组合数 C(n-k+1,k)（要求不选相邻）。")
    ],
    "links": [("洛谷 P2822 组合数问题", "https://www.luogu.com.cn/problem/P2822"), ("洛谷 P3807 卢卡斯定理", "https://www.luogu.com.cn/problem/P3807")]
},
{
    "id": "zs-prob-ev",
    "title": "概率与期望：平均情况下的答案，以及期望 DP",
    "essence": "期望是随机变量取值的加权平均。线性性让“和的期望 = 期望的和”总能成立；期望 DP 就是把“到目标的期望步数/分数”当状态倒推。",
    "toc": True,
    "sections": [
        S("一、概率与期望的基本语言", p=[
            "概率：某事件在全部等可能结果中占的比例。所有结果概率之和为 1；互斥事件概率可以相加。",
            "随机变量：结果对应的数（如掷骰子的点数 X）。期望 E[X] = Σ (取值 × 该取值概率)。它是长期重复实验的平均值，不是一定出现。",
            "例子：掷一个均匀六面骰子，E[X] = (1+2+3+4+5+6)/6 = 3.5。期望可以不是整数，也不一定是可能取到的值。"
        ]),
        S("二、期望的线性性：最省力的工具", p=[
            "对任意两个随机变量 X,Y（不要求独立），都有 E[X+Y] = E[X] + E[Y]；更一般地 E[Σ Xi] = Σ E[Xi]。",
            "用法：把不好直接算的随机变量拆成若干个指示变量之和。比如“n 个人中生日相同对数的期望”= 每对人是否同生日（概率 1/365）之和 = C(n,2)/365。",
            "推论：E[aX+b] = aE[X]+b；独立时 E[XY]=E[X]E[Y]（注意不独立不能直接乘）。"
        ]),
        S("三、期望 DP 的基本方程", p=[
            "设 E[s] 表示从状态 s 出发到达目标的期望代价（步数/花费）。若这一步必然执行且下一步随随机事件到达状态 t，则：",
            "E[s] = 1 + Σ P(s→t) · E[t]（到达终点的 E=0）。",
            "如果转移有自环（例如掷骰子没掷到 6 就停在原地），把 E[s] 本身也放进右边：E = 1 + (5/6)E + (1/6)*0，解得 E=6。这一步就是“解一次方程”。",
            "计算顺序：如果状态转移是从编号小的走到编号大的（DAG），就倒着从大编号往小编号算；如果有环，要么移项解方程（高斯消元），要么用高斯-约当/迭代。"
        ], code=r"""// 例子：从位置 1 出发，每次掷 1..6 均匀骰子前进对应格数，超过 n 停在 n，
// 求到达 n 的期望掷骰次数。
double E[N];
E[n] = 0;
for (int i = n - 1; i >= 1; i--) {
    double s = 0;
    for (int d = 1; d <= 6; d++)
        s += E[min(n, i + d)];
    E[i] = 1.0 + s / 6.0;
}
cout << fixed << setprecision(6) << E[1] << '\n';""", note="这个 DP 中 i 只能去更大的位置，是 DAG，直接倒序；如果还有“后退”转移，就需要列方程。"),
        S("四、手算两个小例子", p=[
            "例 1（几何分布）：每次独立尝试成功概率为 p，求首次成功所需次数的期望。设 E 为答案：E = 1 + (1-p)E（失败后重新开始，期望还是 E），解得 E = 1/p。例如中奖率 1/50，平均要抽 50 次。",
            "例 2（上面的骰子，n=3）：E[3]=0；E[2] = 1 + (1/6)(6*E[3]) = 1；E[1] = 1 + (1/6)(E[2] + 5*E[3]) = 1 + 1/6 = 7/6。",
            "手算能帮你确认递推里“1”代表本步代价、“分母 6”是概率归一化，检查边界 E[n]=0 有没有漏。"
        ]),
        S("五、概率 DP：算概率而不是期望", p=[
            "有时题目要求“恰好达到某状态的概率”。递推是 dp[state] += dp[prev] * P(prev→state)，从初始状态正向推或按阶段推。",
            "例：n 次投篮每次命中率 p，命中至少 k 次的概率 → dp[i][j] 前 i 次命中 j 次，转移乘 p 或 (1-p)。",
            "常见综合：换教室这类题把“当前在第 i 节课、换不换、在哪里”做成状态，同时存概率和期望成本，转移时把“前一状态发生的概率 × 当前决策成功的概率”乘进去。重点：状态里必须包含影响下一步转移的所有信息。"
        ], code=r"""// 投篮 n 次，每次命中率 p，求恰好命中 k 次的概率
double dp[N][N] = {};
dp[0][0] = 1;
for (int i = 0; i < n; i++) {
    for (int j = 0; j <= i; j++) {
        dp[i+1][j]     += dp[i][j] * (1 - p); // 第 i+1 次不中
        dp[i+1][j+1]   += dp[i][j] * p;       // 第 i+1 次命中
    }
}"""),
        S("六、随机树类题的期望思路", p=[
            "“随机树”常见设定：按某种随机过程生成一棵树，求某个量（深度、路径长、点对距离）的期望。直接枚举所有树不可能，通常用期望线性性：",
            "把总期望拆成每个点/每条边被计入的概率或期望贡献之和；例如总路径长度期望 = Σ_{点对} P(该点对路径经过某边) 等。先找“单个随机变量的期望”，再求和。",
            "如果题目要求模意义下的期望（分数取模），把概率写成 a/b mod MOD = a * inv(b) mod MOD，所有加法乘法都在模下算；实数输出题则注意 double 精度和输出位数。"
        ])
    ],
    "problems": [
        ("换教室", "https://www.luogu.com.cn/problem/P1850", [
            "题意：n 节课，每节课有原教室和可申请的交换教室；最多申请 m 次，申请成功概率 p[i]；教室间距离给定，求走完所有课的最小期望耗程。",
            "状态：dp[i][j][0/1] 表示前 i 节课、用了 j 次申请、第 i 节是否申请时的最小期望；同时要维护“第 i 节实际在哪个教室”的概率分布（未申请：一定在原教室；申请：p[i] 在新教室，1-p[i] 在原教室）。",
            "转移：枚举上一节 i-1 申请/不申请和当前 i 申请/不申请，四种情况，把各自实际位置组合的概率乘上距离相加；因为只依赖前一节课，滚动 i。",
            "坑点：申请次数上限 m 可能大于 n；先 Floyd 预处理教室两两距离；转移是 min 取期望最小，不是对每种随机结果单独取 min。"
        ]),
        ("随机树期望题（蓝桥/国赛风格）", "", [
            "常见问法：给定随机生成规则（例如每次等概率选一个已有节点作为父节点，或随机删边），求树的深度/总路径长/某点编号期望。",
            "第一步：写出一个具体的小 n 手动枚举所有可能树，观察每个量是否可以拆成指示变量之和。",
            "第二步：把“总期望”拆成 Σ 单事件期望，分别用概率（如“点 i 是点 j 的祖先”的概率）算出来再求和，避免直接对所有树做 DP。",
            "若要求分数取模，每一项概率用逆元表示；若不要求取模，输出小数并确认精度位数。"
        ])
    ],
    "pitfalls": [
        "求“至少一次成功”的期望时，直接用 p 乘次数 → 概念错 → 设 E 列方程 E=1+(1-p)E 或用线性性。",
        "DP 转移里概率没归一化 → 概率和不为 1 → 检查所有可能下一步的概率是否加起来等于 1。",
        "有自环时直接倒序 DP → 读到自己还没算的值 → 移项解出 E 或改用解方程/迭代。",
        "独立事件乘积错用在不独立事件上 → E[XY] ≠ E[X]E[Y] → 只有独立（或条件独立）才能拆乘积。",
        "模意义下分数直接相除 → 要用逆元，且确认模数是质数。"
    ],
    "selfcheck": [
        ("掷均匀骰子的期望点数是多少？是可能结果吗？", "3.5，不是骰子点数之一；期望是长期平均。"),
        ("E[X+Y]=E[X]+E[Y] 需要 X,Y 独立吗？", "不需要，线性性对任意随机变量成立。"),
        ("每次成功率 1/10，首次成功所需次数期望是多少？", "10 次（几何分布期望 1/p）。"),
        ("为什么期望 DP 遇到自环要解方程？", "因为 E[s] 同时出现在方程两边，直接赋值会循环依赖；移项后可解出 E[s]。")
    ],
    "links": [("洛谷 P1850 换教室", "https://www.luogu.com.cn/problem/P1850")]
},
{
    "id": "zs-mat",
    "title": "矩阵与快速幂：把递推加速到 O(log n)",
    "essence": "把线性递推写成矩阵乘向量，反复用快速幂算矩阵的 n 次方，就能在 log n 次乘法内求出第 n 项；矩阵求逆则用高斯-约当消元。",
    "toc": True,
    "sections": [
        S("一、矩阵乘法在算什么", p=[
            "矩阵是一个数表。两个矩阵 A（n×m）和 B（m×p）相乘得 C（n×p），其中 C[i][j] = Σ_k A[i][k]*B[k][j]。",
            "可以理解为：A 的第 i 行与 B 的第 j 列做点积。矩阵乘法不满足交换律，但满足结合律：A(BC)=(AB)C，这让我们能用快速幂。",
            "单位矩阵 I 是主对角线为 1、其余为 0 的矩阵，A*I=A。快速幂初始结果就设为 I。"
        ], code=r"""struct Mat {
    int n, m;
    long long a[4][4];
    Mat(int n=0, int m=0): n(n), m(m) { memset(a, 0, sizeof(a)); }
    Mat operator*(const Mat& b) const {
        Mat c(n, b.m);
        for (int i = 0; i < n; i++)
            for (int k = 0; k < m; k++) if (a[i][k])
                for (int j = 0; j < b.m; j++)
                    c.a[i][j] = (c.a[i][j] + a[i][k] * b.a[k][j]) % MOD;
        return c;
    }
};"""),
        S("二、矩阵快速幂求斐波那契", p=[
            "斐波那契 f(1)=f(2)=1，f(n)=f(n-1)+f(n-2)。把相邻两项写成向量 [f(n), f(n-1)]^T：",
            "[f(n+1), f(n)]^T = [[1,1],[1,0]] * [f(n), f(n-1)]^T。",
            "因此 [f(n), f(n-1)]^T = M^(n-2) * [f(2), f(1)]^T（n≥2）。只需求 2×2 矩阵的幂，成本 O(log n)。",
            "手推 n=5：M^3 * [1,1]^T；M^2=[[2,1],[1,1]]，M^3=[[3,2],[2,1]]，乘 [1,1] 得 [5,3]，所以 f(5)=5，与递推一致。"
        ], code=r"""Mat mpow(Mat a, long long e) {
    Mat r(a.n, a.n);
    for (int i = 0; i < a.n; i++) r.a[i][i] = 1; // 单位矩阵
    while (e) {
        if (e & 1) r = r * a;
        a = a * a;
        e >>= 1;
    }
    return r;
}"""),
        S("三、更一般的线性递推", p=[
            "若 f(n) = c1 f(n-1) + c2 f(n-2) + ... + ck f(n-k)，状态向量取 [f(n), f(n-1), ..., f(n-k+1)]^T，转移矩阵第一行是系数 c1..ck，下面每行是移位（第二行首列为 1，其余 0，等等）。",
            "带常数项的递推（如 f(n)=a f(n-1)+b），可在向量里多加一个恒为 1 的维。",
            "优化：矩阵最大 k+1 维，k 一般 ≤ 100；复杂度 O(k³ log n)，k=100、log n≈60 时约 6×10^7，注意常数和取模。"
        ], code=r"""// k 阶线性递推的转移矩阵骨架（k=3）
// [f(n)  ]   [c1 c2 c3] [f(n-1)]
// [f(n-1)] = [1  0  0 ] [f(n-2)]
// [f(n-2)]   [0  1  0 ] [f(n-3)]"""),
        S("四、矩阵求逆：高斯-约当消元", p=[
            "方阵 A 的逆矩阵 A^-1 满足 A*A^-1=I。只有在模质数 p 下且 det(A) mod p ≠ 0 时才有逆。",
            "做法：把 A 和 I 并排放成增广矩阵 [A | I]；对每一列做主元消元：找一个该列非零的行作为主元（找不到则不可逆），交换到当前行；把主元行乘主元的逆元，使主元变 1；用这一行消去其他所有行的该列（加减消元）。消完左边变成 I，右边就是 A^-1。",
            "复杂度 O(n³)，n≤400 时约 6.4×10^7 次，注意取模和 long long。"
        ], code=r"""// 求 n*n 矩阵 A 在模 MOD（质数）下的逆，返回 false 表示不可逆
bool inverse(vector<vector<ll>> a, vector<vector<ll>>& inv) {
    int n = a.size();
    inv.assign(n, vector<ll>(n, 0));
    for (int i = 0; i < n; i++) inv[i][i] = 1;
    for (int col = 0; col < n; col++) {
        int piv = -1;
        for (int i = col; i < n; i++)
            if (a[i][col] != 0) { piv = i; break; }
        if (piv == -1) return false;
        swap(a[piv], a[col]); swap(inv[piv], inv[col]);
        ll iv = modpow(a[col][col], MOD - 2);
        for (int j = 0; j < n; j++) {
            a[col][j] = a[col][j] * iv % MOD;
            inv[col][j] = inv[col][j] * iv % MOD;
        }
        for (int i = 0; i < n; i++) {
            if (i == col || a[i][col] == 0) continue;
            ll f = a[i][col];
            for (int j = 0; j < n; j++) {
                a[i][j] = (a[i][j] - f * a[col][j] % MOD + MOD) % MOD;
                inv[i][j] = (inv[i][j] - f * inv[col][j] % MOD + MOD) % MOD;
            }
        }
    }
    return true;
}"""),
        S("五、什么时候想到矩阵", ul=[
            "递推式只涉及加法、乘常数，且 n 到 10^9/10^18：往矩阵快速幂想。",
            "状态转移是固定的线性变换，即使有多个状态（如 DP 状态压缩后）也可写成矩阵。",
            "状态少、转移固定且要算第 n 步时；矩阵大小 2~50 最合适，太大时 O(k³ log n) 会超时。"
        ])
    ],
    "problems": [
        ("矩阵快速幂", "https://www.luogu.com.cn/problem/P3390", [
            "模板题：给 n×n 矩阵 A 和指数 k（k≤10^18），求 A^k mod 1e9+7。",
            "建模：直接套 mpow；乘法三重循环，若某元素为 0 可以跳过（优化常数）。",
            "坑点：初始化结果为单位矩阵，不是全 1 或全 0；矩阵乘法顺序不能反；long long 防溢出。"
        ]),
        ("矩阵求逆", "https://www.luogu.com.cn/problem/P4783", [
            "模板题：给 n×n 矩阵，求它在 mod 1e9+7 下的逆，不存在输出“No Solution”。",
            "建模：上面 inverse 函数；注意每一行都要对增广矩阵的两半同时乘逆元；消元时用 `(a[i][j] - f*a[col][j]%MOD + MOD) % MOD` 防止负数。",
            "坑点：主元为 0 必须换行；若整列找不到非零行，报告无解；复杂度 O(n³)，n≤400 可过。"
        ])
    ],
    "pitfalls": [
        "快速幂初值写成零矩阵 → 乘出来全是 0 → 初值必须是单位矩阵。",
        "矩阵乘法顺序写反 → 结果不对 → 若求 A^k 都一样，但组合矩阵时严格按 (AB)C 的顺序。",
        "k=0 的情况没处理 → 应返回单位矩阵。",
        "读入矩阵时行列写反 → 求逆时主元列找不到 → 读入后打印检查。",
        "取模时减法变负数 → `%` 在 C++ 里负数仍负 → 加 MOD 再模。"
    ],
    "selfcheck": [
        ("为什么矩阵快速幂可以把 O(n) 递推降到 O(log n)？", "把递推写成矩阵幂，快速幂每次把指数折半，进行 O(log n) 次矩阵乘法。"),
        ("快速幂的初始结果矩阵是什么？", "单位矩阵（对角为 1，其余 0）。"),
        ("矩阵求逆的复杂度是多少？适用于多大 n？", "O(n³)；n≤400 左右较合适，更大要结合题目特殊结构。"),
        ("模意义下方程 ax≡1 怎么求 a 的逆元？", "当模 p 为质数且 a≠0 时 a^-1 ≡ a^(p-2) mod p。")
    ],
    "links": [("洛谷 P3390 矩阵快速幂", "https://www.luogu.com.cn/problem/P3390"), ("洛谷 P4783 矩阵求逆", "https://www.luogu.com.cn/problem/P4783")]
},
{
    "id": "zs-convex",
    "title": "凸包与旋转卡壳：把散点围成最小凸多边形",
    "essence": "凸包是包住所有点的最小凸多边形。用排序 + 叉积维护上下凸壳 O(n log n) 求出；国赛常再在凸包上做旋转卡壳求直径，或把圆角矩形转成凸包。",
    "toc": True,
    "sections": [
        S("一、向量、叉积与转向", p=[
            "点 P(x,y) 和向量都可以用两个数表示。向量叉积 cross(a,b) = a.x*b.y - a.y*b.x。",
            "判断折线 P→A→B 的转向：cross(A-P, B-A) > 0 表示 B 在 PA 的左侧（左转/逆时针）；< 0 表示右转；= 0 三点共线。",
            "凸包要求边界一直左转（或一直右转，方向统一即可），一旦右转就要把中间点弹出。"
        ], code=r"""struct Pt {
    double x, y;
    Pt operator-(const Pt& o) const { return {x - o.x, y - o.y}; }
};
double cross(Pt a, Pt b) { return a.x * b.y - a.y * b.x; }
double cross(Pt p, Pt a, Pt b) { return cross(a - p, b - p); }
double dist(Pt a, Pt b) { return hypot(a.x - b.x, a.y - b.y); }"""),
        S("二、Andrew 算法：排序后做两次扫描", p=[
            "1）把所有点按 x 优先、y 次之排序，并去掉完全相同的点。",
            "2）从左到右扫描，维护下凸壳：当栈里最后两点与新点构成右转或共线（cross ≤ 0）时，弹出栈顶，直到左转；再把新点入栈。",
            "3）从右到左再扫一遍，维护上凸壳；注意第二遍不要重复使用整条下凸壳，最后把首尾重复的点去掉。",
            "结果按逆时针（或顺时针，取决于判断符号）排列。用 `<= 0` 会去掉共线中间点（只保留端点），用 `< 0` 会保留共线上的点，按题目要求选。",
            "边界：所有点共线时，凸包只有两个端点；只有一个点时返回它本身。"
        ], code=r"""vector<Pt> convexHull(vector<Pt> p) {
    sort(p.begin(), p.end(), [](Pt a, Pt b) {
        return a.x != b.x ? a.x < b.x : a.y < b.y;
    });
    p.erase(unique(p.begin(), p.end(), [](Pt a, Pt b) {
        return fabs(a.x - b.x) < 1e-9 && fabs(a.y - b.y) < 1e-9;
    }), p.end());
    int n = p.size();
    if (n <= 1) return p;
    vector<Pt> h(2 * n);
    int k = 0;
    for (int i = 0; i < n; i++) {
        while (k >= 2 && cross(h[k-2], h[k-1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    int lower = k;
    for (int i = n - 2; i >= 0; i--) {
        while (k > lower && cross(h[k-2], h[k-1], p[i]) <= 0) k--;
        h[k++] = p[i];
    }
    h.resize(k - 1);
    return h;
}"""),
        S("三、手推一次凸包", p=[
            "点：(0,0),(2,0),(2,2),(0,2),(1,1)。排序后 (0,0),(0,2),(1,1),(2,0),(2,2)（按 x 再 y）。",
            "下凸壳：入 (0,0),(0,2)，来 (1,1)：cross((0,0),(0,2),(1,1)) = (0,2)×(1,1) = 0*1-2*1=-2 ≤0，弹出 (0,2)；栈 (0,0),(1,1)。来 (2,0)：cross((0,0),(1,1),(2,0)) = 1*0-1*2=-2 ≤0，弹出 (1,1)；栈 (0,0),(2,0)。来 (2,2)：左转，栈 (0,0),(2,0),(2,2)。",
            "上凸壳从右往左扫，最终得到正方形四个顶点；中心点 (1,1) 被自动剔除。",
            "周长按相邻点距离累加；面积可用鞋带公式：area = |Σ (x_i*y_{i+1} - x_{i+1}*y_i)| / 2。"
        ], code=r"""double polygonArea(const vector<Pt>& h) {
    double s = 0;
    int n = h.size();
    for (int i = 0; i < n; i++) {
        int j = (i + 1) % n;
        s += h[i].x * h[j].y - h[j].x * h[i].y;
    }
    return fabs(s) / 2.0;
}
double polygonPerimeter(const vector<Pt>& h) {
    double s = 0;
    int n = h.size();
    for (int i = 0; i < n; i++)
        s += dist(h[i], h[(i+1) % n]);
    return s;
}"""),
        S("四、旋转卡壳：凸包直径（最远点对）", p=[
            "朴素两两枚举 O(h²)，h 到 2×10^5 会超时。凸包上离边 AB 最远的点，随着 A→B 移动，这个最远点也单调移动，可以用双指针 O(h)。",
            "做法：对凸包每条边 i→(i+1)%h，移动指针 j，直到三角形 i,i+1,j 的面积不再增大；然后用 i,j 和 i+1,j 的距离更新直径。循环 j 只向前走，总移动 O(h)。",
            "注意：当面积相等（平行边）时，两个位置都可能最远，可以同时取当前 j 和 j+1 更新答案，避免漏掉平行边端点。"
        ], code=r"""double diameter(const vector<Pt>& p) {
    int n = p.size();
    if (n <= 1) return 0;
    if (n == 2) return dist(p[0], p[1]);
    double ans = 0;
    int j = 1;
    for (int i = 0; i < n; i++) {
        int ni = (i + 1) % n;
        while (fabs(cross(p[i], p[ni], p[(j+1) % n])) >
               fabs(cross(p[i], p[ni], p[j])))
            j = (j + 1) % n;
        ans = max(ans, max(dist(p[i], p[j]), dist(p[ni], p[j])));
        ans = max(ans, max(dist(p[i], p[(j+1) % n]), dist(p[ni], p[(j+1) % n])));
    }
    return ans;
}"""),
        S("五、圆角矩形与信用卡凸包", p=[
            "信用卡题：给出若干全等圆角矩形的中心、旋转角度，求包住所有矩形的凸包周长。",
            "关键转换：每个圆角矩形 = 一个中心在矩形中心、方向按角度的长方形，加上半径 r 的圆角。把所有长方形的顶点求凸包，再把凸包向外扩 r 得到的图形，其周长 = 凸包周长 + 2πr（每个转角合起来正好一个圆周）。",
            "所以只需：按角度旋转标准长方形四个角点、平移到中心，收集所有点求凸包周长，最后加 2πr。不要试图直接求圆弧交点，那样又麻烦又容易精度错。"
        ])
    ],
    "problems": [
        ("二维凸包", "https://www.luogu.com.cn/problem/P2742", [
            "模板题：给 n 个点，求凸包周长。",
            "建模：Andrew 求凸包后累加相邻距离，包括首尾闭合。",
            "坑点：重复点要去重；所有点共线时只剩两点，周长是两点距离；保留 2 位小数用 printf(\"%.2f\")。"
        ]),
        ("Beauty Contest", "https://www.luogu.com.cn/problem/P1452", [
            "题意：给 n 个点求最远点对距离的平方。",
            "建模：先求凸包，再旋转卡壳求直径；凸包内点不可能成为最远点对的端点，所以只需在凸包上找。",
            "坑点：n 可能很小（1/2 个点）要特判；j 指针循环要取模；答案平方可能超过 int，用 long long（如果坐标整数）或 double。"
        ]),
        ("信用卡凸包", "https://www.luogu.com.cn/problem/P3829", [
            "题意：给 n 个圆角矩形中心、角度、长宽和圆角半径，求包围所有矩形的凸包周长。",
            "建模：把每个矩形按角度旋转其“直边部分”的 4 个角点（相对中心偏移按半长、半宽），收集后求凸包周长，加 2πr。",
            "坑点：旋转公式 x'=x cosθ - y sinθ, y'=x sinθ + y cosθ；角度按弧度；最后加 2πr 别漏；π 用 acos(-1.0)。"
        ])
    ],
    "pitfalls": [
        "叉积符号写反，凸包方向反了或点数不对 → 用正方形 4 点手推验证。",
        "重复点没去重 → 排序后出现零长度边 → 先 unique 去重。",
        "所有点共线/只有 1 个点 → 凸包大小为 1 或 2，后续旋转卡壳要特判。",
        "旋转卡壳指针 j 没有循环取模或死循环 → j=(j+1)%n，面积比较用 fabs。",
        "信用卡题忘记加 2πr 或少加弧长 → 记住扩张凸包周长增加 2πr。"
    ],
    "selfcheck": [
        ("三点叉积 cross(P,A,B) > 0 表示什么？", "从 P 看 A 到 B 是左转（逆时针），在凸包下凸壳维护时保留。"),
        ("为什么凸包直径端点一定在凸包顶点上？", "内部点到任意点的距离不会超过其方向上的凸包边界点。"),
        ("圆角矩形外包凸包周长为什么是凸包周长 + 2πr？", "凸包每条边向外平移 r，角处补上半径 r 的圆弧，所有外角之和为 2π，圆弧总长 2πr。"),
        ("凸包共有 n 个点，旋转卡壳复杂度是多少？", "O(n)，因为对每条边 j 指针单调前进，总共最多转两圈。")
    ],
    "links": [("洛谷 P2742 二维凸包", "https://www.luogu.com.cn/problem/P2742"), ("洛谷 P1452 Beauty Contest", "https://www.luogu.com.cn/problem/P1452"), ("洛谷 P3829 信用卡凸包", "https://www.luogu.com.cn/problem/P3829")]
}
]