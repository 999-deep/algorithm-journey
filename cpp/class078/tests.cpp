// ============================================================
// 第 078 集【必备】树型dp-上  ·  tests.cpp
// 用 #define NO_MAIN 屏蔽各题 main，include 本集全部 cpp，
// 做「小数据暴力对拍 + 大数据边界检查」。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 运行：.\tests.exe   期望输出 all pass
// ============================================================
#define NO_MAIN
#include "Code01_LargestBstSubtree.cpp"
#include "Code01_LargestBstSubtreeNowcoder.cpp"
#include "Code02_MaximumSumBst.cpp"
#include "Code03_DiameterOfBinaryTree.cpp"
#include "Code04_DistributeCoins.cpp"
#include "Code05_Dancing.cpp"
#include "Code06_BinaryTreeCameras.cpp"
#include "Code07_PathSumIII.cpp"

#include <random>

static std::mt19937 rng(78078u);
static int failures = 0;

static void check(bool ok, const std::string& msg) {
    if (!ok) {
        failures++;
        std::cout << "FAIL: " << msg << "\n";
    }
}

// ---------------- 通用建树 / 遍历工具 ----------------

template <class Node>
Node* newNode(int v) {
    Node* p = new Node();
    p->val = v;
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

// 随机二叉树，节点数不超过 budget
template <class Node>
Node* genTree(int& rest, int lo, int hi) {
    if (rest <= 0) return nullptr;
    if ((int)(rng() % 100) < 30) return nullptr;
    Node* x = newNode<Node>(lo + (int)(rng() % (hi - lo + 1)));
    rest--;
    x->left = genTree<Node>(rest, lo, hi);
    x->right = genTree<Node>(rest, lo, hi);
    return x;
}

// 用有序数组随机切分出「一定是 BST」的树
template <class Node>
Node* genBst(const std::vector<int>& v, int l, int r) {
    if (l > r) return nullptr;
    int m = l + (int)(rng() % (r - l + 1));
    Node* x = newNode<Node>(v[m]);
    x->left = genBst<Node>(v, l, m - 1);
    x->right = genBst<Node>(v, m + 1, r);
    return x;
}

template <class Node>
void collect(Node* x, std::vector<Node*>& out) {
    if (!x) return;
    out.push_back(x);
    collect<Node>(x->left, out);
    collect<Node>(x->right, out);
}

template <class Node>
int sizeOf(Node* x) {
    return x ? 1 + sizeOf<Node>(x->left) + sizeOf<Node>(x->right) : 0;
}

template <class Node>
void inorder(Node* x, std::vector<int>& v) {
    if (!x) return;
    inorder<Node>(x->left, v);
    v.push_back(x->val);
    inorder<Node>(x->right, v);
}

// 子树是否为严格 BST：中序严格递增（有重复值也不算 BST）
template <class Node>
bool isBstTree(Node* x) {
    std::vector<int> v;
    inorder<Node>(x, v);
    for (size_t i = 1; i < v.size(); i++) {
        if (!(v[i - 1] < v[i])) return false;
    }
    return true;
}

template <class Node>
long long sumOf(Node* x) {
    return x ? (long long)x->val + sumOf<Node>(x->left) + sumOf<Node>(x->right) : 0;
}

// 把树转成「节点数组 + 父亲下标 + 邻接表」，方便暴力
template <class Node>
void treeToArrays(Node* root, std::vector<Node*>& nodes, std::vector<int>& par, std::vector<std::vector<int>>& adj) {
    nodes.clear();
    par.clear();
    adj.clear();
    if (!root) return;
    std::vector<std::pair<Node*, int>> st;
    st.push_back({root, -1});
    while (!st.empty()) {
        Node* u = st.back().first;
        int p = st.back().second;
        st.pop_back();
        int idx = (int)nodes.size();
        nodes.push_back(u);
        par.push_back(p);
        adj.push_back({});
        if (p != -1) {
            adj[p].push_back(idx);
            adj[idx].push_back(p);
        }
        if (u->right) st.push_back({u->right, idx});
        if (u->left) st.push_back({u->left, idx});
    }
}

// 生成 1..n（或 n..1）的一条单链，rightChain 决定挂右还是挂左
template <class Node>
Node* buildChain(int n, bool rightChain, bool increasing) {
    if (n <= 0) return nullptr;
    std::vector<Node*> v((size_t)n);
    for (int i = 0; i < n; i++) v[(size_t)i] = newNode<Node>(increasing ? i + 1 : n - i);
    for (int i = 0; i + 1 < n; i++) {
        if (rightChain) v[(size_t)i]->right = v[(size_t)(i + 1)];
        else v[(size_t)i]->left = v[(size_t)(i + 1)];
    }
    return v[0];
}

// 满二叉树，levels 层，所有节点值都是 value
template <class Node>
Node* perfect(Node* x, int level, int levels, int value) {
    if (level >= levels) return nullptr;
    if (!x) x = newNode<Node>(value);
    x->left = perfect<Node>(nullptr, level + 1, levels, value);
    x->right = perfect<Node>(nullptr, level + 1, levels, value);
    return x;
}

template <class Node>
Node* buildPerfectTree(int levels, int value) {
    return perfect<Node>(nullptr, 0, levels, value);
}

// ---------------- 各题暴力 ----------------

template <class Node>
int bruteLargestBst(Node* root) {
    std::vector<Node*> nodes;
    collect<Node>(root, nodes);
    int best = 0;
    for (Node* x : nodes) {
        if (isBstTree<Node>(x)) best = std::max(best, sizeOf<Node>(x));
    }
    return best;
}

template <class Node>
long long bruteMaxSumBst(Node* root) {
    std::vector<Node*> nodes;
    collect<Node>(root, nodes);
    long long best = 0;
    for (Node* x : nodes) {
        if (isBstTree<Node>(x)) best = std::max(best, sumOf<Node>(x));
    }
    return best;
}

template <class Node>
int bruteDiameter(Node* root) {
    std::vector<Node*> nodes;
    collect<Node>(root, nodes);
    if (nodes.size() < 2) return 0;
    std::unordered_map<Node*, Node*> par;
    std::unordered_map<Node*, int> dep;
    // 迭代 DFS 求父亲和深度
    std::vector<Node*> st{root};
    par[root] = nullptr;
    dep[root] = 0;
    while (!st.empty()) {
        Node* u = st.back();
        st.pop_back();
        if (u->left) { par[u->left] = u; dep[u->left] = dep[u] + 1; st.push_back(u->left); }
        if (u->right) { par[u->right] = u; dep[u->right] = dep[u] + 1; st.push_back(u->right); }
    }
    int best = 0;
    for (size_t i = 0; i < nodes.size(); i++) {
        for (size_t j = i + 1; j < nodes.size(); j++) {
            Node* a = nodes[i];
            Node* b = nodes[j];
            int da = dep[a], db = dep[b], dist = 0;
            while (da > db) { a = par[a]; da--; dist++; }
            while (db > da) { b = par[b]; db--; dist++; }
            while (a != b) { a = par[a]; b = par[b]; dist += 2; }
            best = std::max(best, dist);
        }
    }
    return best;
}

// 分配硬币：BFS 枚举所有硬币分布（节点数 <= 5 时状态很少）
static int bruteDistribute(int n, const std::vector<std::pair<int, int>>& edges, std::vector<int> coins) {
    std::vector<int> goal((size_t)n, 1);
    if (coins == goal) return 0;
    std::map<std::vector<int>, int> dist;
    std::queue<std::vector<int>> q;
    dist[coins] = 0;
    q.push(coins);
    while (!q.empty()) {
        std::vector<int> cur = q.front();
        q.pop();
        int d = dist[cur];
        for (const auto& e : edges) {
            for (int dir = 0; dir < 2; dir++) {
                int from = dir ? e.second : e.first;
                int to = dir ? e.first : e.second;
                if (cur[(size_t)from] == 0) continue;
                std::vector<int> nx = cur;
                nx[(size_t)from]--;
                nx[(size_t)to]++;
                if (!dist.count(nx)) {
                    dist[nx] = d + 1;
                    if (nx == goal) return d + 1;
                    q.push(nx);
                }
            }
        }
    }
    return -1;
}

// 分配硬币的中等规模独立实现：迭代后序，sum|cnt-sum| 到父亲的边
static long long iterativeDistribute(int n, const std::vector<std::vector<int>>& adj,
                                     const std::vector<int>& val, int root) {
    std::vector<int> par((size_t)n, -1), order;
    std::vector<int> st{root};
    par[(size_t)root] = root;
    while (!st.empty()) {
        int u = st.back();
        st.pop_back();
        order.push_back(u);
        for (int v : adj[(size_t)u]) {
            if (par[(size_t)v] == -1) {
                par[(size_t)v] = u;
                st.push_back(v);
            }
        }
    }
    std::vector<long long> cnt((size_t)n, 1), sum((size_t)n);
    for (int i = 0; i < n; i++) sum[(size_t)i] = val[(size_t)i];
    long long moves = 0;
    for (int i = (int)order.size() - 1; i > 0; i--) {
        int u = order[(size_t)i];
        moves += std::llabs(cnt[(size_t)u] - sum[(size_t)u]);
        cnt[(size_t)par[(size_t)u]] += cnt[(size_t)u];
        sum[(size_t)par[(size_t)u]] += sum[(size_t)u];
    }
    return moves;
}

// 舞会：枚举子集
static int bruteDancing(int n, const std::vector<int>& val, const std::vector<int>& par) {
    int best = 0;
    for (int mask = 0; mask < (1 << n); mask++) {
        bool ok = true;
        int s = 0;
        for (int i = 0; i < n && ok; i++) {
            if ((mask >> i) & 1) {
                s += val[(size_t)i];
                if (par[(size_t)i] != -1 && ((mask >> par[(size_t)i]) & 1)) ok = false;
            }
        }
        if (ok) best = std::max(best, s);
    }
    return best;
}

// 监控：枚举摄像头集合
static int bruteCameras(int n, const std::vector<int>& par, const std::vector<std::vector<int>>& adj) {
    int best = n + 1;
    for (int mask = 0; mask < (1 << n); mask++) {
        int c = __builtin_popcount((unsigned)mask);
        if (c >= best) continue;
        bool ok = true;
        for (int u = 0; u < n && ok; u++) {
            bool covered = ((mask >> u) & 1) != 0;
            if (!covered && par[(size_t)u] != -1 && ((mask >> par[(size_t)u]) & 1)) covered = true;
            if (!covered) {
                for (int v : adj[(size_t)u]) {
                    if (par[(size_t)v] == u && ((mask >> v) & 1)) { covered = true; break; }
                    if (par[(size_t)u] == v && ((mask >> v) & 1)) { covered = true; break; }
                }
            }
            if (!covered) ok = false;
        }
        if (ok) best = c;
    }
    return best;
}

// 监控：与贪心完全独立的 3 状态树形 DP
struct CamDP {
    long long d0; // 该点放相机
    long long d1; // 该点不放，被某个孩子覆盖
    long long d2; // 该点尚未被覆盖，等父亲覆盖
};

static const long long CAM_INF = (long long)1e15;

template <class Node>
CamDP camDp(Node* x) {
    if (!x) return CamDP{0, CAM_INF, 0};
    CamDP c[2];
    int m = 0;
    if (x->left) c[m++] = camDp<Node>(x->left);
    if (x->right) c[m++] = camDp<Node>(x->right);
    long long sumAll = 0;    // 孩子三种状态都允许（x 有相机，能覆盖 d2 的孩子）
    long long sumMin01 = 0;  // 孩子必须自己覆盖自己（x 没相机，不能指望 x 覆盖）
    for (int i = 0; i < m; i++) {
        sumAll += std::min(c[i].d0, std::min(c[i].d1, c[i].d2));
        sumMin01 += std::min(c[i].d0, c[i].d1);
    }
    long long d0 = 1 + sumAll;
    long long d2 = sumMin01;
    long long d1 = CAM_INF;
    for (int i = 0; i < m; i++) {
        long long cur = c[i].d0 + (sumMin01 - std::min(c[i].d0, c[i].d1));
        d1 = std::min(d1, cur);
    }
    return CamDP{d0, d1, d2};
}

template <class Node>
long long dpCameras(Node* root) {
    CamDP r = camDp<Node>(root);
    return std::min(r.d0, r.d1);
}

// 路径和 III：枚举每个起点向下走
template <class Node>
void countFrom(Node* x, long long acc, int target, int& cnt) {
    if (!x) return;
    acc += x->val;
    if (acc == target) cnt++;
    countFrom<Node>(x->left, acc, target, cnt);
    countFrom<Node>(x->right, acc, target, cnt);
}

template <class Node>
int brutePathSum(Node* root, int target) {
    std::vector<Node*> nodes;
    collect<Node>(root, nodes);
    int cnt = 0;
    for (Node* x : nodes) countFrom<Node>(x, 0, target, cnt);
    return cnt;
}

// ---------------- 各题测试 ----------------

static void testCode01() {
    using C = Code01_LargestBstSubtree;
    using N = C::TreeNode;

    check(C::largestBSTSubtree(nullptr) == 0, "Code01 empty");
    check(C::largestBSTSubtree(newNode<N>(7)) == 1, "Code01 single");

    for (int it = 0; it < 400; it++) {
        int rest = 1 + (int)(rng() % 22);
        N* t = genTree<N>(rest, -8, 8);
        int a = C::largestBSTSubtree(t);
        int b = bruteLargestBst<N>(t);
        check(a == b, "Code01 random #" + std::to_string(it) + " got " + std::to_string(a) +
                          " want " + std::to_string(b));
    }
    // 整棵都是 BST 的情况
    for (int it = 0; it < 120; it++) {
        int n = 1 + (int)(rng() % 18);
        std::vector<int> v;
        for (int i = 0; i < n; i++) v.push_back(i * 3);
        N* t = genBst<N>(v, 0, n - 1);
        check(C::largestBSTSubtree(t) == n, "Code01 bst shaped #" + std::to_string(it));
    }
    // 大边界：10000 个点的升序右斜链，整棵树是 BST
    N* chain = buildChain<N>(10000, true, true);
    check(C::largestBSTSubtree(chain) == 10000, "Code01 chain 10000");
    N* lchain = buildChain<N>(10000, false, false);
    check(C::largestBSTSubtree(lchain) == 10000, "Code01 left chain 10000");
    // 值全部相同的大链：任意两点都不能构成 BST，答案只能是 1
    N* same = buildChain<N>(5000, true, true);
    {
        std::vector<N*> nodes;
        collect<N>(same, nodes);
        for (N* x : nodes) x->val = 9;
    }
    check(C::largestBSTSubtree(same) == 1, "Code01 all equal chain");

    // 牛客版同一个算法
    using C2 = Code01_LargestBstSubtreeNowcoder;
    using N2 = C2::TreeNode;
    check(C2::largestBSTSubtree(nullptr) == 0, "Code01Nowcoder empty");
    N2* big2 = buildChain<N2>(10000, true, true);
    check(C2::largestBSTSubtree(big2) == 10000, "Code01Nowcoder chain 10000");
    for (int it = 0; it < 200; it++) {
        int rest = 1 + (int)(rng() % 20);
        N2* t = genTree<N2>(rest, -6, 6);
        check(C2::largestBSTSubtree(t) == bruteLargestBst<N2>(t), "Code01Nowcoder random #" + std::to_string(it));
    }
}

static void testCode02() {
    using C = Code02_MaximumSumBst;
    using N = C::TreeNode;

    check(C::maxSumBST(nullptr) == 0, "Code02 empty");
    // 单个负值节点：空树键值和为 0，比 -5 大，所以答案是 0（与原 Java 一致）
    check(C::maxSumBST(newNode<N>(-5)) == 0, "Code02 single negative");

    for (int it = 0; it < 400; it++) {
        int rest = 1 + (int)(rng() % 22);
        N* t = genTree<N>(rest, -10, 10);
        long long a = C::maxSumBST(t);
        long long b = bruteMaxSumBst<N>(t);
        check(a == b, "Code02 random #" + std::to_string(it) + " got " + std::to_string(a) +
                          " want " + std::to_string(b));
    }
    for (int it = 0; it < 120; it++) {
        int n = 1 + (int)(rng() % 18);
        std::vector<int> v;
        for (int i = 0; i < n; i++) v.push_back(-50 + i * 5);
        N* t = genBst<N>(v, 0, n - 1);
        long long want = 0;
        std::vector<N*> nodes;
        collect<N>(t, nodes);
        for (N* x : nodes) want = std::max(want, sumOf<N>(x)); // 整棵树就是 BST
        check((long long)C::maxSumBST(t) == want, "Code02 bst shaped #" + std::to_string(it));
    }
    // 大边界：10000 个点、值 1..10000 的右斜链，整棵树是 BST
    N* chain = buildChain<N>(10000, true, true);
    check((long long)C::maxSumBST(chain) == 10000LL * 10001 / 2, "Code02 chain 10000");
    // 满二叉树全为 1：没有 >1 个点的 BST 子树，答案 1
    N* full = buildPerfectTree<N>(14, 1);
    check(C::maxSumBST(full) == 1, "Code02 perfect all ones");
}

static void testCode03() {
    using C = Code03_DiameterOfBinaryTree;
    using N = C::TreeNode;

    check(C::diameterOfBinaryTree(nullptr) == 0, "Code03 empty");
    check(C::diameterOfBinaryTree(newNode<N>(1)) == 0, "Code03 single");

    for (int it = 0; it < 400; it++) {
        int rest = 1 + (int)(rng() % 24);
        N* t = genTree<N>(rest, 1, 9);
        int a = C::diameterOfBinaryTree(t);
        int b = bruteDiameter<N>(t);
        check(a == b, "Code03 random #" + std::to_string(it) + " got " + std::to_string(a) +
                          " want " + std::to_string(b));
    }
    // 大边界
    check(C::diameterOfBinaryTree(buildChain<N>(10000, true, true)) == 9999, "Code03 chain 10000");
    check(C::diameterOfBinaryTree(buildPerfectTree<N>(12, 1)) == 22, "Code03 perfect depth 12");
}

static void testCode04() {
    using C = Code04_DistributeCoins;
    using N = C::TreeNode;

    check(C::distributeCoins(nullptr) == 0, "Code04 empty");
    check(C::distributeCoins(newNode<N>(1)) == 0, "Code04 single");

    // 小树精确对拍：BFS 枚举硬币状态
    for (int it = 0; it < 300; it++) {
        int rest = 1 + (int)(rng() % 5);
        N* t = genTree<N>(rest, 0, 0);
        std::vector<N*> nodes;
        std::vector<int> par;
        std::vector<std::vector<int>> adj;
        treeToArrays<N>(t, nodes, par, adj);
        int n = (int)nodes.size();
        if (n == 0) continue;
        std::vector<int> coins((size_t)n, 0);
        int left = n;
        for (int i = 0; i < n - 1; i++) {
            int take = left == 0 ? 0 : (int)(rng() % (unsigned)(left + 1));
            coins[(size_t)i] = take;
            left -= take;
        }
        coins[(size_t)(n - 1)] = left;
        for (int i = 0; i < n; i++) nodes[(size_t)i]->val = coins[(size_t)i];
        std::vector<std::pair<int, int>> edges;
        for (int u = 0; u < n; u++) {
            for (int v : adj[(size_t)u]) {
                if (u < v) edges.push_back({u, v});
            }
        }
        int a = C::distributeCoins(t);
        int b = bruteDistribute(n, edges, coins);
        check(a == b, "Code04 bfs #" + std::to_string(it) + " n=" + std::to_string(n) +
                          " got " + std::to_string(a) + " want " + std::to_string(b));
    }

    // 中等规模：与迭代后序的独立实现交叉验证
    for (int it = 0; it < 60; it++) {
        int rest = 1 + (int)(rng() % 200);
        N* t = genTree<N>(rest, 0, 0);
        std::vector<N*> nodes;
        std::vector<int> par;
        std::vector<std::vector<int>> adj;
        treeToArrays<N>(t, nodes, par, adj);
        int n = (int)nodes.size();
        if (n == 0) continue;
        std::vector<int> coins((size_t)n, 0);
        int left = n;
        for (int i = 0; i < n - 1; i++) {
            int take = left == 0 ? 0 : (int)(rng() % (unsigned)(left + 1));
            coins[(size_t)i] = take;
            left -= take;
        }
        coins[(size_t)(n - 1)] = left;
        for (int i = 0; i < n; i++) nodes[(size_t)i]->val = coins[(size_t)i];
        long long a = C::distributeCoins(t);
        long long b = iterativeDistribute(n, adj, coins, 0);
        check(a == b, "Code04 iter #" + std::to_string(it) + " n=" + std::to_string(n) +
                          " got " + std::to_string(a) + " want " + std::to_string(b));
    }

    // 边界：100 个点的链，硬币从根一路堆到叶子
    {
        N* t = buildChain<N>(100, true, true);
        std::vector<N*> nodes;
        collect<N>(t, nodes);
        for (N* x : nodes) x->val = 0;
        nodes.front()->val = 100; // 根上有 100 枚，其余为 0
        // 每枚硬币要走到各自的叶子，总移动次数 = 99+98+...+0 = 4950
        check(C::distributeCoins(t) == 4950, "Code04 chain 100 worst case");
    }
}

static void testCode05() {
    using C = Code05_Dancing;

    // 随机小树对拍
    for (int it = 0; it < 300; it++) {
        int n = 1 + (int)(rng() % 12);
        std::vector<int> val((size_t)n), par((size_t)n, -1);
        for (int i = 0; i < n; i++) val[(size_t)i] = (int)(rng() % 121) - 60;
        for (int i = 1; i < n; i++) par[(size_t)i] = (int)(rng() % (unsigned)i);
        C::build(n);
        for (int i = 1; i <= n; i++) C::nums[i] = val[(size_t)(i - 1)];
        for (int i = 1; i < n; i++) {
            C::addEdge(par[(size_t)i] + 1, i + 1);
            C::boss[i + 1] = false;
        }
        C::h = 1;
        C::f(C::h);
        int a = std::max(C::no[C::h], C::yes[C::h]);
        int b = bruteDancing(n, val, par);
        check(a == b, "Code05 random #" + std::to_string(it) + " got " + std::to_string(a) +
                          " want " + std::to_string(b));
    }

    // 全负：一个人都不请，答案 0
    {
        C::build(3);
        C::nums[1] = C::nums[2] = C::nums[3] = -5;
        C::addEdge(1, 2);
        C::addEdge(1, 3);
        C::boss[2] = C::boss[3] = false;
        C::h = 1;
        C::f(1);
        check(C::no[1] == 0 && C::yes[1] == -5, "Code05 all negative internal");
        check(std::max(C::no[1], C::yes[1]) == 0, "Code05 all negative answer");
    }

    // 大边界：6000 点单链，快乐值全 1 → 隔一个人请一个，答案 3000
    {
        int n = 6000;
        C::build(n);
        for (int i = 1; i <= n; i++) C::nums[i] = 1;
        for (int i = 1; i < n; i++) {
            C::addEdge(i + 1, i);
            C::boss[i] = false;
        }
        C::h = n;
        C::f(C::h);
        check(std::max(C::no[C::h], C::yes[C::h]) == 3000, "Code05 chain 6000");
    }
    // 大边界：6000 点菊花，快乐值全 1 → 全请下属，答案 5999
    {
        int n = 6000;
        C::build(n);
        for (int i = 1; i <= n; i++) C::nums[i] = 1;
        for (int i = 1; i < n; i++) {
            C::addEdge(n, i);
            C::boss[i] = false;
        }
        C::h = n;
        C::f(C::h);
        check(std::max(C::no[C::h], C::yes[C::h]) == 5999, "Code05 star 6000");
    }
}

static void testCode06() {
    using C = Code06_BinaryTreeCameras;
    using N = C::TreeNode;

    C solver;
    check(solver.minCameraCover(newNode<N>(1)) == 1, "Code06 single");

    // 小树：枚举集合
    for (int it = 0; it < 300; it++) {
        int rest = 1 + (int)(rng() % 13);
        N* t = genTree<N>(rest, 0, 0);
        std::vector<N*> nodes;
        std::vector<int> par;
        std::vector<std::vector<int>> adj;
        treeToArrays<N>(t, nodes, par, adj);
        int n = (int)nodes.size();
        if (n == 0 || n > 15) continue;
        C s;
        int a = s.minCameraCover(t);
        int b = bruteCameras(n, par, adj);
        check(a == b, "Code06 brute #" + std::to_string(it) + " n=" + std::to_string(n) +
                          " got " + std::to_string(a) + " want " + std::to_string(b));
    }

    // 中等规模：与独立 3 状态 DP 对拍
    for (int it = 0; it < 300; it++) {
        int rest = 1 + (int)(rng() % 300);
        N* t = genTree<N>(rest, 0, 0);
        C s;
        long long a = s.minCameraCover(t);
        long long b = dpCameras<N>(t);
        check(a == b, "Code06 dp #" + std::to_string(it) + " got " + std::to_string(a) +
                          " want " + std::to_string(b));
    }

    // 满二叉树：层数 1..4 用枚举验证，1..10 用 DP 验证
    for (int lv = 1; lv <= 4; lv++) {
        N* t = buildPerfectTree<N>(lv, 0);
        C s;
        int a = s.minCameraCover(t);
        std::vector<N*> nodes;
        std::vector<int> par;
        std::vector<std::vector<int>> adj;
        treeToArrays<N>(t, nodes, par, adj);
        int b = bruteCameras((int)nodes.size(), par, adj);
        check(a == b, "Code06 perfect levels " + std::to_string(lv));
    }
    for (int lv = 5; lv <= 10; lv++) {
        N* t = buildPerfectTree<N>(lv, 0);
        C s;
        check((long long)s.minCameraCover(t) == dpCameras<N>(t),
              "Code06 perfect dp levels " + std::to_string(lv));
    }
    // 链：1000 个点的路径，最小支配数 = ceil(1000/3) = 334
    {
        N* t = buildChain<N>(1000, true, true);
        C s;
        int a = s.minCameraCover(t);
        long long b = dpCameras<N>(t);
        check((long long)a == b, "Code06 chain 1000 vs dp");
        check(a == 334, "Code06 chain 1000 value");
    }
}

static void testCode07() {
    using C = Code07_PathSumIII;
    using N = C::TreeNode;

    check(C::pathSum(nullptr, 0) == 0, "Code07 empty");

    for (int it = 0; it < 400; it++) {
        int rest = 1 + (int)(rng() % 14);
        N* t = genTree<N>(rest, -4, 4);
        int target = (int)(rng() % 11) - 5;
        int a = C::pathSum(t, target);
        int b = brutePathSum<N>(t, target);
        check(a == b, "Code07 random #" + std::to_string(it) + " t=" + std::to_string(target) +
                          " got " + std::to_string(a) + " want " + std::to_string(b));
    }

    // 大边界：1000 点全 1 的链
    {
        N* t = buildChain<N>(1000, true, true);
        std::vector<N*> all;
        collect<N>(t, all);
        for (N* x : all) x->val = 1;
        check(C::pathSum(t, 1) == 1000, "Code07 chain 1000 target 1");
        check(C::pathSum(t, 1000) == 1, "Code07 chain 1000 target 1000");
        check(C::pathSum(t, 0) == 0, "Code07 chain 1000 target 0");
        check(C::pathSum(t, 1001) == 0, "Code07 chain 1000 target 1001");
    }
    // 满二叉树 1023 点全 1：与暴力一致
    {
        N* t = buildPerfectTree<N>(10, 1);
        int target = 3;
        int a = C::pathSum(t, target);
        int b = brutePathSum<N>(t, target);
        check(a == b, "Code07 perfect 1023 got " + std::to_string(a) + " want " + std::to_string(b));
    }
}

int main() {
    std::ios::sync_with_stdio(false);
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    testCode05();
    testCode06();
    testCode07();

    if (failures == 0) {
        std::cout << "all pass\n";
        return 0;
    }
    std::cout << failures << " tests failed\n";
    return 1;
}