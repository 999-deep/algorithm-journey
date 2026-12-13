// ============================================================
// 第 037 集 测试文件：暴力对拍 + 大边界检查
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_LowestCommonAncestor.cpp"
#include "Code02_LowestCommonAncestorBinarySearch.cpp"
#include "Code03_PathSumII.cpp"
#include "Code04_BalancedBinaryTree.cpp"
#include "Code05_ValidateBinarySearchTree.cpp"
#include "Code06_TrimBinarySearchTree.cpp"
#include "Code07_HouseRobberIII.cpp"

#include <random>

static std::mt19937 rng(20261211u);

static int rnd(int a, int b) {                 // [a, b]
    return a + (int)(rng() % (unsigned)(b - a + 1));
}

static int failCount = 0;

#define CHECK(cond, msg)                                                      \
    do {                                                                      \
        if (!(cond)) {                                                        \
            ++failCount;                                                      \
            std::cout << "FAIL: " << msg << "  (line " << __LINE__ << ")\n";  \
        }                                                                     \
    } while (0)

// ---------------- 通用工具（模板，适配各题各自的 TreeNode 类型） ----------

template <class N>
static void freeTree(N* r) {
    if (!r) return;
    freeTree(r->left);
    freeTree(r->right);
    delete r;
}

// 前序序列化，空节点记 '#'
template <class N>
static std::string ser(N* r) {
    if (!r) return "#";
    return std::to_string(r->val) + "," + ser(r->left) + "," + ser(r->right);
}

// 随机形状的二叉树：维护一份「还没被填上的儿子位置」，每次随机挑一个挂新节点。
// 这样任意 n 都能生成，且不会因为树长满了而挂不上（旧的随机找空位写法在 n=4 时会卡住）。
template <class N>
static N* buildRandom(int n, const std::vector<int>& vals,
                      std::unordered_map<N*, N*>& par) {
    if (n == 0) return nullptr;
    N* root = new N(vals[0]);
    par[root] = nullptr;
    std::vector<std::pair<N**, N*>> slots;   // (待填的儿子指针地址, 该位置的父亲)
    slots.push_back({&root->left, root});
    slots.push_back({&root->right, root});
    for (int i = 1; i < n; ++i) {
        int k = rnd(0, (int)slots.size() - 1);
        auto [slot, parent] = slots[k];
        slots[k] = slots.back();
        slots.pop_back();
        N* cur = new N(vals[i]);
        *slot = cur;
        par[cur] = parent;
        slots.push_back({&cur->left, cur});
        slots.push_back({&cur->right, cur});
    }
    return root;
}

template <class N>
static N* bruteLCA(N* p, N* q, std::unordered_map<N*, N*>& par) {
    std::unordered_set<N*> anc;
    for (N* cur = p; cur; cur = par[cur]) anc.insert(cur);
    for (N* cur = q; cur; cur = par[cur])
        if (anc.count(cur)) return cur;
    return nullptr;
}

template <class N>
static void collectNodes(N* r, std::vector<N*>& out) {
    if (!r) return;
    out.push_back(r);
    collectNodes(r->left, out);
    collectNodes(r->right, out);
}

template <class N>
static int heightBrute(N* r) {
    if (!r) return 0;
    return std::max(heightBrute(r->left), heightBrute(r->right)) + 1;
}

template <class N>
static bool balancedBrute(N* r) {
    if (!r) return true;
    if (std::abs(heightBrute(r->left) - heightBrute(r->right)) > 1) return false;
    return balancedBrute(r->left) && balancedBrute(r->right);
}

template <class N>
static void inorderBrute(N* r, std::vector<int>& out) {
    if (!r) return;
    inorderBrute(r->left, out);
    out.push_back(r->val);
    inorderBrute(r->right, out);
}

// 按「随机插入顺序」建一棵 BST（值互不相同）
template <class N>
static N* buildBST(int n, const std::vector<int>& vals,
                   std::unordered_map<N*, N*>& par, std::vector<N*>& nodes) {
    N* root = nullptr;
    for (int v : vals) {
        N* cur = new N(v);
        par[cur] = nullptr;
        nodes.push_back(cur);
        if (!root) { root = cur; continue; }
        N* x = root;
        while (true) {
            N*& slot = (v < x->val) ? x->left : x->right;
            if (!slot) { slot = cur; par[cur] = x; break; }
            x = slot;
        }
    }
    return root;
}

// ---------------- 1. 普通二叉树最近公共祖先 ----------------
static void test01() {
    using N = Code01_LowestCommonAncestor::TreeNode;
    int rounds = 0;
    for (int it = 0; it < 2000; ++it) {
        int n = rnd(2, 9);
        std::vector<int> vals(n);
        std::vector<int> pool(1000);
        for (int i = 0; i < 1000; ++i) pool[i] = i;
        std::shuffle(pool.begin(), pool.end(), rng);
        for (int i = 0; i < n; ++i) vals[i] = pool[i];

        std::unordered_map<N*, N*> par;
        N* root = buildRandom<N>(n, vals, par);
        std::vector<N*> nodes;
        collectNodes(root, nodes);

        int a = rnd(0, n - 1), b = rnd(0, n - 2);
        if (b >= a) ++b;
        N* p = nodes[a];
        N* q = nodes[b];

        N* got = Code01_LowestCommonAncestor::lowestCommonAncestor(root, p, q);
        N* exp = bruteLCA(p, q, par);
        CHECK(got == exp, "Code01 LCA 不一致: n=" << n);
        ++rounds;
        freeTree(root);
    }
    // 边界：一条 5000 深的单链，两端节点
    {
        using NN = Code01_LowestCommonAncestor::TreeNode;
        NN* root = new NN(0);
        NN* cur = root;
        NN* last = nullptr;
        for (int i = 1; i < 5000; ++i) {
            cur->right = new NN(i);
            cur = cur->right;
            last = cur;
        }
        NN* ans = Code01_LowestCommonAncestor::lowestCommonAncestor(root, root, last);
        CHECK(ans == root, "Code01 单链 5000 深：root 应是答案");
        ans = Code01_LowestCommonAncestor::lowestCommonAncestor(root, root->right, last);
        CHECK(ans == root->right, "Code01 单链 5000 深：后段两端应是 root->right");
        freeTree(root);
    }
    std::cout << "Code01 LCA 对拍 " << rounds << " 组 + 单链边界 ok\n";
}

// ---------------- 2. 搜索二叉树最近公共祖先 ----------------
static void test02() {
    using N = Code02_LowestCommonAncestorBinarySearch::TreeNode;
    int rounds = 0;
    for (int it = 0; it < 1500; ++it) {
        int n = rnd(2, 30);
        std::vector<int> pool(200);
        for (int i = 0; i < 200; ++i) pool[i] = i - 100;
        std::shuffle(pool.begin(), pool.end(), rng);
        std::vector<int> vals(pool.begin(), pool.begin() + n);

        std::unordered_map<N*, N*> par;
        std::vector<N*> nodes;
        N* root = buildBST<N>(n, vals, par, nodes);

        int a = rnd(0, n - 1), b = rnd(0, n - 2);
        if (b >= a) ++b;
        N* p = nodes[a];
        N* q = nodes[b];

        N* got = Code02_LowestCommonAncestorBinarySearch::lowestCommonAncestor(root, p, q);
        N* exp = bruteLCA(p, q, par);
        CHECK(got == exp, "Code02 BST-LCA 不一致: n=" << n << " p=" << p->val << " q=" << q->val);
        ++rounds;
        freeTree(root);
    }
    // 边界：单链 BST，取根和它的右孩子
    {
        using NN = Code02_LowestCommonAncestorBinarySearch::TreeNode;
        NN* root = new NN(0);
        NN* cur = root;
        for (int i = 1; i < 5000; ++i) { cur->right = new NN(i); cur = cur->right; }
        NN* ans = Code02_LowestCommonAncestorBinarySearch::lowestCommonAncestor(root, root, root->right);
        CHECK(ans == root, "Code02 单链：root 应是答案");
        freeTree(root);
    }
    std::cout << "Code02 BST-LCA 对拍 " << rounds << " 组 + 单链边界 ok\n";
}

// ---------------- 3. 路径总和 II ----------------
using N3 = Code03_PathSumII::TreeNode;

static void pathBrute(N3* r, int aim, int sum, std::vector<int>& path,
                      std::vector<std::vector<int>>& ans) {
    if (!r) return;
    path.push_back(r->val);
    if (!r->left && !r->right) {
        if (sum + r->val == aim) ans.push_back(path);
    } else {
        pathBrute(r->left, aim, sum + r->val, path, ans);
        pathBrute(r->right, aim, sum + r->val, path, ans);
    }
    path.pop_back();
}

static void test03() {
    using N = Code03_PathSumII::TreeNode;
    int rounds = 0;
    for (int it = 0; it < 1500; ++it) {
        int n = rnd(1, 12);
        std::vector<int> vals(n);
        for (int i = 0; i < n; ++i) vals[i] = rnd(-10, 10);   // 允许负数
        std::unordered_map<N*, N*> par;
        N* root = buildRandom<N>(n, vals, par);
        int aim = rnd(-20, 20);

        auto got = Code03_PathSumII::pathSum(root, aim);
        std::vector<std::vector<int>> exp;
        std::vector<int> path;
        pathBrute(root, aim, 0, path, exp);

        std::sort(got.begin(), got.end());
        std::sort(exp.begin(), exp.end());
        CHECK(got == exp, "Code03 pathSum 不一致: n=" << n << " aim=" << aim);
        ++rounds;
        freeTree(root);
    }
    // 大边界：一条 3000 深的链，aim 恰好等于全链和
    {
        using NN = Code03_PathSumII::TreeNode;
        int n = 3000;
        NN* root = new NN(1);
        NN* cur = root;
        long long sum = 1;
        for (int i = 1; i < n; ++i) { cur->left = new NN(1); cur = cur->left; ++sum; }
        auto ans = Code03_PathSumII::pathSum(root, (int)sum);
        CHECK(ans.size() == 1 && (int)ans[0].size() == n, "Code03 深链 3000：应恰有 1 条全长路径");
        auto ans2 = Code03_PathSumII::pathSum(root, (int)sum - 1);
        CHECK(ans2.empty(), "Code03 深链 3000：和为 sum-1 时不应有路径");
        freeTree(root);
    }
    std::cout << "Code03 PathSumII 对拍 " << rounds << " 组 + 深链边界 ok\n";
}

// ---------------- 4. 平衡二叉树 ----------------
static void test04() {
    using N = Code04_BalancedBinaryTree::TreeNode;
    int rounds = 0, trues = 0, falses = 0;
    for (int it = 0; it < 2000; ++it) {
        int n = rnd(0, 12);
        std::vector<int> vals(n);
        for (int i = 0; i < n; ++i) vals[i] = rnd(0, 1000);
        std::unordered_map<N*, N*> par;
        N* root = buildRandom<N>(n, vals, par);

        bool got = Code04_BalancedBinaryTree::isBalanced(root);
        bool exp = balancedBrute(root);
        CHECK(got == exp, "Code04 isBalanced 不一致: n=" << n);
        (got ? trues : falses)++;
        ++rounds;
        freeTree(root);
    }
    // 边界：5000 深的单链，高度差 4999，必须判 false
    {
        using NN = Code04_BalancedBinaryTree::TreeNode;
        NN* root = new NN(0);
        NN* cur = root;
        for (int i = 1; i < 5000; ++i) { cur->right = new NN(i); cur = cur->right; }
        CHECK(!Code04_BalancedBinaryTree::isBalanced(root), "Code04 5000 深单链应为 false");
        freeTree(root);
    }
    // 边界：完全二叉树 4095 个节点，应为 true
    {
        using NN = Code04_BalancedBinaryTree::TreeNode;
        std::vector<NN*> v;
        v.push_back(new NN(0));
        for (int i = 0; i < (int)v.size() && (int)v.size() < 4095; ++i) {
            v[i]->left = new NN(0);
            v.push_back(v[i]->left);
            if ((int)v.size() < 4095) {
                v[i]->right = new NN(0);
                v.push_back(v[i]->right);
            }
        }
        CHECK(Code04_BalancedBinaryTree::isBalanced(v[0]), "Code04 4095 节点完全二叉树应为 true");
        freeTree(v[0]);
    }
    std::cout << "Code04 Balanced 对拍 " << rounds << " 组（true " << trues
              << " / false " << falses << "）+ 边界 ok\n";
}

// ---------------- 5. 验证搜索二叉树 ----------------
static void test05() {
    using N = Code05_ValidateBinarySearchTree::TreeNode;
    int rounds = 0, validCnt = 0;
    for (int it = 0; it < 2000; ++it) {
        int n = rnd(0, 12);
        std::vector<int> vals(n);
        // 一半用重复的小范围值（制造重复），一半用极端值测 long 边界
        bool extreme = (it % 4 == 0);
        for (int i = 0; i < n; ++i) {
            if (extreme) {
                int pick = rnd(0, 3);
                vals[i] = (pick == 0) ? INT_MIN : (pick == 1) ? INT_MAX : rnd(-5, 5);
            } else {
                vals[i] = rnd(-5, 5);
            }
        }
        std::unordered_map<N*, N*> par;
        N* root = buildRandom<N>(n, vals, par);

        std::vector<int> in;
        inorderBrute(root, in);
        bool exp = true;
        for (int i = 1; i < (int)in.size(); ++i)
            if (in[i - 1] >= in[i]) { exp = false; break; }

        bool g1 = Code05_ValidateBinarySearchTree::isValidBST1(root);
        bool g2 = Code05_ValidateBinarySearchTree::isValidBST2(root);
        CHECK(g1 == exp, "Code05 版本1 不一致: n=" << n);
        CHECK(g2 == exp, "Code05 版本2 不一致: n=" << n);
        if (exp) ++validCnt;
        ++rounds;
        freeTree(root);
    }
    // 边界：10000 个节点的递增单链，合法；把中间一个值改成重复 → 非法
    {
        using NN = Code05_ValidateBinarySearchTree::TreeNode;
        NN* root = new NN(1);
        NN* cur = root;
        for (int i = 2; i <= 10000; ++i) { cur->right = new NN(i); cur = cur->right; }
        CHECK(Code05_ValidateBinarySearchTree::isValidBST1(root), "Code05 10000 递增链 版本1 应为 true");
        NN* mid = root;
        for (int i = 0; i < 5000; ++i) mid = mid->right;
        int old = mid->val;
        mid->val = old - 1;   // 与中序前一个重复
        CHECK(!Code05_ValidateBinarySearchTree::isValidBST1(root), "Code05 10000 链改重复 版本1 应为 false");
        mid->val = old;
        CHECK(Code05_ValidateBinarySearchTree::isValidBST2(root), "Code05 10000 递增链 版本2 应为 true");
        mid->val = old - 1;
        CHECK(!Code05_ValidateBinarySearchTree::isValidBST2(root), "Code05 10000 链改重复 版本2 应为 false");
        freeTree(root);
    }
    std::cout << "Code05 ValidateBST 对拍 " << rounds << " 组（合法 " << validCnt
              << " / 非法 " << rounds - validCnt << "）+ 10000 节点边界 ok\n";
}

// ---------------- 6. 修剪搜索二叉树 ----------------
// 暴力：结果树 = 原树中值在 [low,high] 的节点，父亲是「最近的也在范围内的祖先」
static void test06() {
    using N = Code06_TrimBinarySearchTree::TreeNode;
    int rounds = 0, nonEmpty = 0;
    for (int it = 0; it < 1500; ++it) {
        int n = rnd(1, 20);
        std::vector<int> pool(100);
        for (int i = 0; i < 100; ++i) pool[i] = i;
        std::shuffle(pool.begin(), pool.end(), rng);
        std::vector<int> vals(pool.begin(), pool.begin() + n);

        std::unordered_map<N*, N*> par;
        std::vector<N*> nodes;
        N* root = buildBST<N>(n, vals, par, nodes);

        int low = rnd(0, 99), high = rnd(low, 99);

        // 期望的边集合： (父亲值, 孩子值, 0=左/1=右)
        std::set<std::tuple<int, int, int>> expEdges;
        bool hasRoot = false;
        int expRoot = 0;
        for (N* v : nodes) {
            if (v->val < low || v->val > high) continue;
            N* a = par[v];
            while (a && (a->val < low || a->val > high)) a = par[a];
            if (!a) {
                if (!hasRoot) { hasRoot = true; expRoot = v->val; }
                continue;
            }
            // 找 v 最初是从 a 的哪一侧下去的
            N* walk = v;
            while (par[walk] != a) walk = par[walk];
            expEdges.insert({a->val, v->val, a->left == walk ? 0 : 1});
        }

        N* got = Code06_TrimBinarySearchTree::trimBST(root, low, high);
        std::set<std::tuple<int, int, int>> gotEdges;
        std::vector<N*> out;
        collectNodes(got, out);
        for (N* v : out) {
            CHECK(v->val >= low && v->val <= high, "Code06 修剪后仍有范围外节点");
            for (int s = 0; s < 2; ++s) {
                N* c = (s == 0) ? v->left : v->right;
                if (c) gotEdges.insert({v->val, c->val, s});
            }
        }
        if (hasRoot) {
            CHECK(got != nullptr && got->val == expRoot, "Code06 根不正确: low=" << low << " high=" << high);
            ++nonEmpty;
        } else {
            CHECK(got == nullptr, "Code06 应为空树");
        }
        CHECK(gotEdges == expEdges, "Code06 结构不一致: n=" << n << " low=" << low << " high=" << high);
        // 结果必须仍是合法 BST（中序严格递增）
        std::vector<int> in;
        inorderBrute(got, in);
        bool inc = true;
        for (int i = 1; i < (int)in.size(); ++i)
            if (in[i - 1] >= in[i]) inc = false;
        CHECK(inc, "Code06 结果不是合法 BST");
        ++rounds;
        // got 是原树里的一段（同一批节点），只释放原树，不能重复释放
        freeTree(root);
    }
    // 边界：10000 节点的链式 BST，只留中间 100 个值
    {
        using NN = Code06_TrimBinarySearchTree::TreeNode;
        NN* root = new NN(1);
        NN* cur = root;
        for (int i = 2; i <= 10000; ++i) { cur->right = new NN(i); cur = cur->right; }
        NN* r = Code06_TrimBinarySearchTree::trimBST(root, 5000, 5099);
        std::vector<NN*> out;
        collectNodes(r, out);
        CHECK(out.size() == 100, "Code06 10000 链留 [5000,5099] 应剩 100 个节点");
        bool ordered = true;
        for (int i = 0; i < (int)out.size(); ++i)
            if (out[i]->val != 5000 + i) ordered = false;
        CHECK(ordered, "Code06 修剪后仍是递增链");
        freeTree(r);
    }
    std::cout << "Code06 TrimBST 对拍 " << rounds << " 组（非空 " << nonEmpty << "）+ 10000 链边界 ok\n";
}

// ---------------- 7. 打家劫舍 III ----------------
// 暴力：n <= 12 时枚举所有「不含父子同时选中」的节点子集，取最大权和
static void test07() {
    using N = Code07_HouseRobberIII::TreeNode;
    int rounds = 0;
    for (int it = 0; it < 800; ++it) {
        int n = rnd(1, 12);
        std::vector<int> vals(n);
        for (int i = 0; i < n; ++i) vals[i] = rnd(0, 100);
        std::unordered_map<N*, N*> par;
        N* root = buildRandom<N>(n, vals, par);
        std::vector<N*> nodes;
        collectNodes(root, nodes);
        std::unordered_map<N*, int> idx;
        for (int i = 0; i < n; ++i) idx[nodes[i]] = i;
        std::vector<int> pi(n, -1);
        for (int i = 0; i < n; ++i)
            if (par[nodes[i]]) pi[i] = idx[par[nodes[i]]];

        int best = 0;
        for (int mask = 0; mask < (1 << n); ++mask) {
            bool ok = true;
            for (int i = 0; i < n && ok; ++i)
                if ((mask >> i & 1) && pi[i] >= 0 && (mask >> pi[i] & 1)) ok = false;
            if (!ok) continue;
            int sum = 0;
            for (int i = 0; i < n; ++i)
                if (mask >> i & 1) sum += nodes[i]->val;
            best = std::max(best, sum);
        }

        int got = Code07_HouseRobberIII::rob(root);
        CHECK(got == best, "Code07 rob 不一致: n=" << n << " got=" << got << " exp=" << best);
        ++rounds;
        freeTree(root);
    }
    // 大边界：5000 深单链，用「路径上最大权独立集」的迭代 DP 独立验证
    {
        using NN = Code07_HouseRobberIII::TreeNode;
        int n = 5000;
        std::vector<int> vals(n);
        for (int i = 0; i < n; ++i) vals[i] = rnd(0, 1000);
        NN* root = new NN(vals[0]);
        NN* cur = root;
        for (int i = 1; i < n; ++i) { cur->right = new NN(vals[i]); cur = cur->right; }

        long long notTake = 0, take = 0;
        for (int i = 0; i < n; ++i) {
            long long nNot = std::max(notTake, take);
            long long nTake = notTake + vals[i];
            notTake = nNot;
            take = nTake;
        }
        long long exp = std::max(notTake, take);
        int got = Code07_HouseRobberIII::rob(root);
        CHECK((long long)got == exp, "Code07 5000 深链 DP 交叉验证失败: got=" << got << " exp=" << exp);
        freeTree(root);
    }
    std::cout << "Code07 HouseRobberIII 对拍 " << rounds << " 组（子集暴力）+ 5000 链 DP 交叉验证 ok\n";
}

int main() {
    std::cout << std::boolalpha;
    test01();
    test02();
    test03();
    test04();
    test05();
    test06();
    test07();
    if (failCount != 0) {
        std::cout << "FAILED, " << failCount << " 处不一致\n";
        return 1;
    }
    std::cout << "all pass\n";
    return 0;
}