// ============================================================
// 第 124 集【扩展】Morris遍历  ·  对拍 / 边界测试
// 覆盖：Code01 先序+中序、Code02 后序、Code03 判 BST、
//       Code04 最小深度、Code05 最近公共祖先
// 做法：随机树（含重复值）上跟递归暴力对拍；再构造 20 万节点的
//       链 / 梳子树做最大数据边界检查（这些形状递归会爆栈，
//       所以大用例直接用已知答案核对）。
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe -Wl,--stack,268435456
// ============================================================
#define NO_MAIN
#include "Code01_MorrisPreorderInorder.cpp"
#include "Code02_MorrisPostorder.cpp"
#include "Code03_MorrisCheckBST.cpp"
#include "Code04_MorrisMinimumDepth.cpp"
#include "Code05_MorrisLCS.cpp"

using namespace std;

static mt19937 rng(20241211u);

static long long checks = 0;

#define CHECK(cond, msg)                                                      \
    do {                                                                      \
        if (!(cond)) {                                                        \
            cout << "FAIL: " << msg << " (line " << __LINE__ << ")\n";        \
            return 1;                                                         \
        }                                                                     \
        checks++;                                                             \
    } while (0)

// ------------------------- 随机树生成 -------------------------
// 返回根，out 里是所有节点（便于 LCA 随机取点）
template <class T>
T* genTree(int n, int valRange, vector<T*>* out = nullptr) {
    if (n <= 0) {
        return nullptr;
    }
    vector<T*> nodes;
    nodes.reserve(n);
    nodes.push_back(new T((int)(rng() % (unsigned)valRange)));
    for (int i = 1; i < n; i++) {
        T* node = new T((int)(rng() % (unsigned)valRange));
        nodes.push_back(node);
        while (true) {
            int p = (int)(rng() % (unsigned)i);
            if (nodes[p]->left == nullptr) {
                nodes[p]->left = node;
                break;
            }
            if (nodes[p]->right == nullptr) {
                nodes[p]->right = node;
                break;
            }
        }
    }
    if (out != nullptr) {
        *out = nodes;
    }
    return nodes[0];
}

struct Shape {
    vector<int> nodes; // 按编号建点，编号即建树顺序
};

// 纯右链：0 -> 1 -> ... -> n-1（全在 right 上）
template <class T>
T* genRightChain(int n, vector<T*>* out) {
    vector<T*> nodes;
    nodes.reserve(n);
    for (int i = 0; i < n; i++) {
        nodes.push_back(new T(i));
    }
    for (int i = 0; i + 1 < n; i++) {
        nodes[i]->right = nodes[i + 1];
    }
    if (out != nullptr) {
        *out = nodes;
    }
    return n > 0 ? nodes[0] : nullptr;
}

// 纯左链：0 -> 1 -> ... -> n-1（全在 left 上）
template <class T>
T* genLeftChain(int n, vector<T*>* out) {
    vector<T*> nodes;
    nodes.reserve(n);
    for (int i = 0; i < n; i++) {
        nodes.push_back(new T(i));
    }
    for (int i = 0; i + 1 < n; i++) {
        nodes[i]->left = nodes[i + 1];
    }
    if (out != nullptr) {
        *out = nodes;
    }
    return n > 0 ? nodes[0] : nullptr;
}

// 梳子：右链 0..m-1，每个右链节点再挂一个左叶子
template <class T>
T* genComb(int m, vector<T*>* out) {
    vector<T*> nodes;
    nodes.reserve(2 * m);
    for (int i = 0; i < m; i++) {
        nodes.push_back(new T(i)); // 右链节点编号 0..m-1
    }
    for (int i = 0; i < m; i++) {
        T* leaf = new T(m + i);
        nodes.push_back(leaf);
        nodes[i]->left = leaf;
    }
    for (int i = 0; i + 1 < m; i++) {
        nodes[i]->right = nodes[i + 1];
    }
    if (out != nullptr) {
        *out = nodes;
    }
    return m > 0 ? nodes[0] : nullptr;
}

// ------------------------- 暴力参照 -------------------------
template <class T>
void bPre(T* r, vector<int>& v) {
    if (r == nullptr) return;
    v.push_back(r->val);
    bPre(r->left, v);
    bPre(r->right, v);
}

template <class T>
void bIn(T* r, vector<int>& v) {
    if (r == nullptr) return;
    bIn(r->left, v);
    v.push_back(r->val);
    bIn(r->right, v);
}

template <class T>
void bPost(T* r, vector<int>& v) {
    if (r == nullptr) return;
    bPost(r->left, v);
    bPost(r->right, v);
    v.push_back(r->val);
}

template <class T>
int bMinDepth(T* r) {
    if (r == nullptr) return 0;
    queue<pair<T*, int>> q;
    q.push({r, 1});
    while (!q.empty()) {
        auto p = q.front();
        q.pop();
        T* c = p.first;
        int d = p.second;
        if (c->left == nullptr && c->right == nullptr) return d;
        if (c->left != nullptr) q.push({c->left, d + 1});
        if (c->right != nullptr) q.push({c->right, d + 1});
    }
    return 0;
}

template <class T>
T* bLca(T* r, T* a, T* b) {
    if (r == nullptr || r == a || r == b) return r;
    T* l = bLca(r->left, a, b);
    T* rr = bLca(r->right, a, b);
    if (l != nullptr && rr != nullptr) return r;
    return l != nullptr ? l : rr;
}

// 结构签名：查 Morris 有没有把指针改回去
template <class T>
string sig(T* r) {
    if (r == nullptr) return "#";
    return to_string(r->val) + "(" + sig(r->left) + "," + sig(r->right) + ")";
}

// O(n) 检查：无环、节点数对得上（大用例用）
template <class T>
bool checkNoCycle(T* root, long long expectN) {
    unordered_set<T*> seen;
    vector<T*> st;
    st.push_back(root);
    long long cnt = 0;
    while (!st.empty()) {
        T* c = st.back();
        st.pop_back();
        if (c == nullptr) continue;
        if (seen.count(c) != 0) return false;
        seen.insert(c);
        cnt++;
        st.push_back(c->left);
        st.push_back(c->right);
    }
    return cnt == expectN;
}

template <class T>
void freeTree(T* r) {
    vector<T*> st;
    st.push_back(r);
    while (!st.empty()) {
        T* c = st.back();
        st.pop_back();
        if (c == nullptr) continue;
        st.push_back(c->left);
        st.push_back(c->right);
        delete c;
    }
}

static bool vecEq(const vector<int>& a, const vector<int>& b) { return a == b; }

// ------------------------- 1. 先序 / 中序 -------------------------
static int testPreInorder() {
    using N = Code01_MorrisPreorderInorder::TreeNode;
    using S = Code01_MorrisPreorderInorder;

    for (int it = 0; it < 400; it++) {
        int n = (int)(rng() % 40u);
        N* root = genTree<N>(n, it % 3 == 0 ? 3 : 100);
        string before = sig(root);
        vector<int> pre, in, wantPre, wantIn;
        S::morrisPreorder(root, pre);
        S::morrisInorder(root, in);
        bPre(root, wantPre);
        bIn(root, wantIn);
        CHECK(vecEq(pre, wantPre), "Code01 先序跟暴力不一致, n=" << n);
        CHECK(vecEq(in, wantIn), "Code01 中序跟暴力不一致, n=" << n);
        CHECK(sig(root) == before, "Code01 遍历后树结构被破坏, n=" << n);
        // 包装方法再走一遍
        CHECK(vecEq(S::preorderTraversal(root), wantPre), "Code01 preorderTraversal 不一致");
        CHECK(vecEq(S::inorderTraversal(root), wantIn), "Code01 inorderTraversal 不一致");
        // 光走不收集的 morris 也必须把树还原
        S::morris(root);
        CHECK(sig(root) == before, "Code01 morris 未修复指针, n=" << n);
        freeTree(root);
    }
    return 0;
}

// ------------------------- 2. 后序 -------------------------
static int testPostorder() {
    using N = Code02_MorrisPostorder::TreeNode;
    using S = Code02_MorrisPostorder;

    for (int it = 0; it < 400; it++) {
        int n = (int)(rng() % 40u);
        N* root = genTree<N>(n, it % 3 == 0 ? 3 : 100);
        string before = sig(root);
        vector<int> got, want;
        got = S::postorderTraversal(root);
        bPost(root, want);
        CHECK(vecEq(got, want), "Code02 后序跟暴力不一致, n=" << n);
        CHECK(sig(root) == before, "Code02 后序后树结构被破坏, n=" << n);
        freeTree(root);
    }
    return 0;
}

// ------------------------- 3. 判 BST -------------------------
static int testCheckBST() {
    using N = Code03_MorrisCheckBST::TreeNode;
    using S = Code03_MorrisCheckBST;

    // 随机树 + 随机 BST + 破坏一个位置的 BST
    for (int it = 0; it < 500; it++) {
        int n = (int)(rng() % 40u);
        N* root = genTree<N>(n, it % 2 == 0 ? 5 : 200);
        vector<int> in;
        bIn(root, in);
        bool want = true;
        for (size_t i = 1; i < in.size(); i++) {
            if (in[i - 1] >= in[i]) want = false;
        }
        string before = sig(root);
        bool got = S::isValidBST(root);
        CHECK(got == want, "Code03 判 BST 不一致, n=" << n);
        CHECK(sig(root) == before, "Code03 判 BST 后树结构被破坏");
        freeTree(root);
    }

    // 真 BST：按随机顺序插入 0..n-1（无重复，必然合法）
    for (int it = 0; it < 100; it++) {
        int n = 1 + (int)(rng() % 30u);
        vector<int> order(n);
        iota(order.begin(), order.end(), 0);
        shuffle(order.begin(), order.end(), rng);
        N* root = nullptr;
        N** slot = &root;
        for (int v : order) {
            slot = &root;
            while (*slot != nullptr) {
                slot = (v < (*slot)->val) ? &(*slot)->left : &(*slot)->right;
            }
            *slot = new N(v);
        }
        CHECK(S::isValidBST(root), "Code03 合法 BST 被判错, n=" << n);
        freeTree(root);
    }
    return 0;
}

// ------------------------- 4. 最小深度 -------------------------
static int testMinDepth() {
    using N = Code04_MorrisMinimumDepth::TreeNode;
    using S = Code04_MorrisMinimumDepth;

    CHECK(S::minDepth(nullptr) == 0, "Code04 空树最小深度应为 0");

    for (int it = 0; it < 500; it++) {
        int n = (int)(rng() % 40u);
        N* root = genTree<N>(n, 100);
        int want = bMinDepth(root);
        int got = S::minDepth(root);
        CHECK(got == want, "Code04 最小深度不一致, n=" << n << " got=" << got << " want=" << want);
        freeTree(root);
    }

    // 只有左孩子的链：最小深度 = n（唯一的叶子在最底下）
    for (int n = 1; n <= 12; n++) {
        N* root = nullptr;
        vector<N*> nodes;
        genLeftChain<N>(n, &nodes);
        root = nodes.empty() ? nullptr : nodes[0];
        CHECK(S::minDepth(root) == n, "Code04 左链最小深度错, n=" << n);
        freeTree(root);
    }
    return 0;
}

// ------------------------- 5. 最近公共祖先 -------------------------
static int testLca() {
    using N = Code05_MorrisLCS::TreeNode;
    using S = Code05_MorrisLCS;

    for (int it = 0; it < 400; it++) {
        int n = 1 + (int)(rng() % 40u);
        vector<N*> nodes;
        N* root = genTree<N>(n, 100, &nodes);
        if (n == 1) {
            // LeetCode 保证两个节点不同且都在树里，n==1 不构造该用例
            freeTree(root);
            continue;
        }
        int i = (int)(rng() % (unsigned)n);
        int j = (int)(rng() % (unsigned)n);
        while (j == i) j = (int)(rng() % (unsigned)n);
        N* a = nodes[i];
        N* b = nodes[j];
        N* want = bLca(root, a, b);
        string before = sig(root);
        N* got = S::lowestCommonAncestor(root, a, b);
        CHECK(got == want, "Code05 LCA 不一致, n=" << n << " i=" << i << " j=" << j);
        CHECK(sig(root) == before, "Code05 LCA 后树结构被破坏");
        freeTree(root);
    }

    // 定向：一个点是另一个的祖先 / 根和任意点
    for (int it = 0; it < 100; it++) {
        int n = 2 + (int)(rng() % 30u);
        vector<N*> nodes;
        N* root = genTree<N>(n, 100, &nodes);
        int i = 1 + (int)(rng() % (unsigned)(n - 1));
        CHECK(S::lowestCommonAncestor(root, nodes[0], nodes[i]) == nodes[0], "Code05 根与任意点 LCA 应为根");
        freeTree(root);
    }
    return 0;
}

// ------------------------- 6. 大边界 -------------------------
static int testLarge() {
    const int N = 200000;

    // ---- 右链：先序 0..N-1，中序 0..N-1，后序 N-1..0 ----
    {
        using N1 = Code01_MorrisPreorderInorder::TreeNode;
        vector<N1*> nodes;
        N1* root = genRightChain<N1>(N, &nodes);
        vector<int> got = Code01_MorrisPreorderInorder::preorderTraversal(root);
        CHECK((int)got.size() == N, "大右链先序长度错");
        bool ok = true;
        for (int i = 0; i < N; i++) {
            if (got[i] != i) { ok = false; break; }
        }
        CHECK(ok, "大右链先序答案错");
        got = Code01_MorrisPreorderInorder::inorderTraversal(root);
        ok = true;
        for (int i = 0; i < N; i++) {
            if (got[i] != i) { ok = false; break; }
        }
        CHECK(ok, "大右链中序答案错");
        CHECK(checkNoCycle(root, N), "大右链遍历后结构被破坏");

        using N2 = Code02_MorrisPostorder::TreeNode;
        vector<N2*> nodes2;
        N2* root2 = genRightChain<N2>(N, &nodes2);
        vector<int> got2 = Code02_MorrisPostorder::postorderTraversal(root2);
        CHECK((int)got2.size() == N, "大右链后序长度错");
        ok = true;
        for (int i = 0; i < N; i++) {
            if (got2[i] != N - 1 - i) { ok = false; break; }
        }
        CHECK(ok, "大右链后序答案错");
        CHECK(checkNoCycle(root2, N), "大右链后序遍历后结构被破坏");

        using N3 = Code04_MorrisMinimumDepth::TreeNode;
        vector<N3*> nodes3;
        N3* root3 = genRightChain<N3>(N, &nodes3);
        CHECK(Code04_MorrisMinimumDepth::minDepth(root3) == N, "大右链最小深度错");
        CHECK(checkNoCycle(root3, N), "大右链求最小深度后结构被破坏");

        using N4 = Code03_MorrisCheckBST::TreeNode;
        vector<N4*> nodes4;
        N4* root4 = genRightChain<N4>(N, &nodes4);
        CHECK(Code03_MorrisCheckBST::isValidBST(root4), "大右链（严格递增）应是 BST");
        CHECK(checkNoCycle(root4, N), "大右链判 BST 后结构被破坏");

        using N5 = Code05_MorrisLCS::TreeNode;
        vector<N5*> nodes5;
        N5* root5 = genRightChain<N5>(N, &nodes5);
        CHECK(Code05_MorrisLCS::lowestCommonAncestor(root5, nodes5[1000], nodes5[N - 1]) == nodes5[1000],
              "大右链 LCA 错（祖先情形）");
        CHECK(checkNoCycle(root5, N), "大右链 LCA 后结构被破坏");
    }

    // ---- 左链：先序 0..N-1，中序 N-1..0，后序 N-1..0 ----
    {
        using N1 = Code01_MorrisPreorderInorder::TreeNode;
        vector<N1*> nodes;
        N1* root = genLeftChain<N1>(N, &nodes);
        vector<int> got = Code01_MorrisPreorderInorder::preorderTraversal(root);
        bool ok = true;
        for (int i = 0; i < N; i++) {
            if (got[i] != i) { ok = false; break; }
        }
        CHECK(ok, "大左链先序答案错");
        got = Code01_MorrisPreorderInorder::inorderTraversal(root);
        ok = true;
        for (int i = 0; i < N; i++) {
            if (got[i] != N - 1 - i) { ok = false; break; }
        }
        CHECK(ok, "大左链中序答案错");
        CHECK(checkNoCycle(root, N), "大左链遍历后结构被破坏");

        using N2 = Code02_MorrisPostorder::TreeNode;
        vector<N2*> nodes2;
        N2* root2 = genLeftChain<N2>(N, &nodes2);
        vector<int> got2 = Code02_MorrisPostorder::postorderTraversal(root2);
        ok = true;
        for (int i = 0; i < N; i++) {
            if (got2[i] != N - 1 - i) { ok = false; break; }
        }
        CHECK(ok, "大左链后序答案错");
        CHECK(checkNoCycle(root2, N), "大左链后序遍历后结构被破坏");

        using N3 = Code04_MorrisMinimumDepth::TreeNode;
        vector<N3*> nodes3;
        N3* root3 = genLeftChain<N3>(N, &nodes3);
        CHECK(Code04_MorrisMinimumDepth::minDepth(root3) == N, "大左链最小深度错");
        CHECK(checkNoCycle(root3, N), "大左链求最小深度后结构被破坏");

        using N4 = Code03_MorrisCheckBST::TreeNode;
        vector<N4*> nodes4;
        N4* root4 = genLeftChain<N4>(N, &nodes4);
        CHECK(!Code03_MorrisCheckBST::isValidBST(root4), "大左链（严格递减）不该是 BST");

        using N5 = Code05_MorrisLCS::TreeNode;
        vector<N5*> nodes5;
        N5* root5 = genLeftChain<N5>(N, &nodes5);
        CHECK(Code05_MorrisLCS::lowestCommonAncestor(root5, nodes5[1], nodes5[N - 1]) == nodes5[1],
              "大左链 LCA 错（祖先情形）");
    }

    // ---- 梳子：右链每个节点挂一个左叶子，最小深度恒为 2 ----
    {
        const int M = 100000;
        using N3 = Code04_MorrisMinimumDepth::TreeNode;
        vector<N3*> nodes3;
        N3* root3 = genComb<N3>(M, &nodes3);
        CHECK(Code04_MorrisMinimumDepth::minDepth(root3) == 2, "大梳子最小深度应为 2");
        CHECK(checkNoCycle(root3, 2LL * M), "大梳子求最小深度后结构被破坏");

        using N2 = Code02_MorrisPostorder::TreeNode;
        vector<N2*> nodes2;
        N2* root2 = genComb<N2>(M, &nodes2);
        vector<int> got2 = Code02_MorrisPostorder::postorderTraversal(root2);
        CHECK((int)got2.size() == 2 * M, "大梳子后序长度错");
        CHECK(checkNoCycle(root2, 2LL * M), "大梳子后序遍历后结构被破坏");
    }
    return 0;
}

int main() {
    if (testPreInorder() != 0) return 1;
    if (testPostorder() != 0) return 1;
    if (testCheckBST() != 0) return 1;
    if (testMinDepth() != 0) return 1;
    if (testLca() != 0) return 1;
    if (testLarge() != 0) return 1;
    cout << "all pass (" << checks << " checks)\n";
    return 0;
}