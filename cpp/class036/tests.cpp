// ============================================================
// 第 036 集【必备】二叉树高频题目-上-不含树型dp  ·  tests.cpp
// 对拍 + 边界检查。全部通过打印 all pass。
//   编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
//   运行：.\tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_LevelOrderTraversal.cpp"
#include "Code02_ZigzagLevelOrderTraversal.cpp"
#include "Code03_WidthOfBinaryTree1.cpp"
#include "Code03_WidthOfBinaryTree2.cpp"
#include "Code04_DepthOfBinaryTree.cpp"
#include "Code05_PreorderSerializeAndDeserialize.cpp"
#include "Code06_LevelorderSerializeAndDeserialize.cpp"
#include "Code07_PreorderInorderBuildBinaryTree.cpp"
#include "Code08_CompletenessOfBinaryTree.cpp"
#include "Code09_CountCompleteTreeNodes.cpp"

#include <random>

static mt19937 rng(20261211u);

static int checkId = 0;

#define CHECK(cond, msg)                                                        \
    do {                                                                        \
        if (!(cond)) {                                                          \
            cout << "FAIL [" << ++checkId << "] " << msg << "\n";                \
            exit(1);                                                            \
        }                                                                       \
    } while (0)

// ---------- 通用工具 ----------
// 所有 TreeNode 都能用 (int) 构造
template <class N>
N *makeNode(int v) {
    N *p = new N(v);
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

// 随机 n 个节点的二叉树：每次把新节点挂到某个还有空位的已存在节点上
template <class N>
N *randomTree(int n) {
    if (n <= 0) {
        return nullptr;
    }
    N *root = makeNode<N>(1);
    vector<N *> pool;
    pool.push_back(root);
    for (int i = 2; i <= n; i++) {
        while (true) {
            N *p = pool[rng() % pool.size()];
            bool lfree = (p->left == nullptr);
            bool rfree = (p->right == nullptr);
            if (!lfree && !rfree) {
                continue;
            }
            N *nd = makeNode<N>(i);
            if (lfree && (!rfree || (rng() & 1u))) {
                p->left = nd;
            } else {
                p->right = nd;
            }
            pool.push_back(nd);
            break;
        }
    }
    return root;
}

// 先序 DFS 按层收集：先序遍历天然保证同层内从左到右
template <class N>
void collectByLevel(N *p, int d, vector<vector<int>> &g) {
    if (p == nullptr) {
        return;
    }
    if ((int)g.size() <= d) {
        g.resize(d + 1);
    }
    g[d].push_back(p->val);
    collectByLevel(p->left, d + 1, g);
    collectByLevel(p->right, d + 1, g);
}

// 结构序列化，用于比较两棵树是否完全相同
template <class N>
string ser(N *p) {
    if (p == nullptr) {
        return "#,";
    }
    return to_string(p->val) + "," + ser(p->left) + ser(p->right);
}

// 把一棵树按同样形状复制成另一种 TreeNode 类型（用于让两版实现吃同一棵树）
template <class A, class B>
B *convertShape(A *p) {
    if (p == nullptr) {
        return nullptr;
    }
    B *q = makeNode<B>(p->val);
    q->left = convertShape<A, B>(p->left);
    q->right = convertShape<A, B>(p->right);
    return q;
}

// 暴力最大深度
template <class N>
int bruteMaxDepth(N *p) {
    if (p == nullptr) {
        return 0;
    }
    return 1 + max(bruteMaxDepth(p->left), bruteMaxDepth(p->right));
}

// 暴力最小深度（根到最近叶子的节点数）
template <class N>
int bruteMinDepth(N *p) {
    if (p == nullptr) {
        return 0;
    }
    if (p->left == nullptr && p->right == nullptr) {
        return 1;
    }
    int best = INT_MAX;
    if (p->left != nullptr) {
        best = min(best, bruteMinDepth(p->left));
    }
    if (p->right != nullptr) {
        best = min(best, bruteMinDepth(p->right));
    }
    return best + 1;
}

// 暴力节点数
template <class N>
int bruteCount(N *p) {
    if (p == nullptr) {
        return 0;
    }
    return 1 + bruteCount(p->left) + bruteCount(p->right);
}

// 暴力最大特殊宽度：用 __int128 编号，逻辑独立于被测代码（逐层取极值）
template <class N>
int bruteWidth(N *p) {
    if (p == nullptr) {
        return 0;
    }
    vector<pair<N *, __int128>> cur, nxt;
    cur.push_back({p, (__int128)1});
    int ans = 0;
    while (!cur.empty()) {
        __int128 lo = cur.front().second, hi = cur.back().second;
        int w = (int)(hi - lo + 1);
        ans = max(ans, w);
        nxt.clear();
        for (auto &e : cur) {
            N *node = e.first;
            __int128 id = e.second;
            if (node->left != nullptr) {
                nxt.push_back({node->left, id * 2});
            }
            if (node->right != nullptr) {
                nxt.push_back({node->right, id * 2 + 1});
            }
        }
        cur.swap(nxt);
    }
    return ans;
}

// 暴力判完全二叉树：把树按堆式编号，节点数 == 最大编号 即为完全二叉树
template <class N>
void heapIndex(N *p, long long idx, long long &cnt, long long &mx) {
    if (p == nullptr) {
        return;
    }
    cnt++;
    mx = max(mx, idx);
    heapIndex(p->left, idx * 2, cnt, mx);
    heapIndex(p->right, idx * 2 + 1, cnt, mx);
}

template <class N>
bool bruteComplete(N *p) {
    long long cnt = 0, mx = 0;
    heapIndex(p, 1, cnt, mx);
    return cnt == mx;
}

// 按堆式编号构造成完全二叉树（1..n 数组下标就是堆编号）
template <class N>
N *completeTree(int n) {
    if (n <= 0) {
        return nullptr;
    }
    vector<N *> arr(n + 1, nullptr);
    for (int i = 1; i <= n; i++) {
        arr[i] = makeNode<N>(i);
    }
    for (int i = 2; i <= n; i++) {
        if (i % 2 == 0) {
            arr[i / 2]->left = arr[i];
        } else {
            arr[i / 2]->right = arr[i];
        }
    }
    return arr[1];
}

// 先序 / 中序序列
template <class N>
void preOrder(N *p, vector<int> &out) {
    if (p == nullptr) {
        return;
    }
    out.push_back(p->val);
    preOrder(p->left, out);
    preOrder(p->right, out);
}

template <class N>
void inOrder(N *p, vector<int> &out) {
    if (p == nullptr) {
        return;
    }
    inOrder(p->left, out);
    out.push_back(p->val);
    inOrder(p->right, out);
}

using T1 = Code01_LevelOrderTraversal::TreeNode;
using T2 = Code02_ZigzagLevelOrderTraversal::TreeNode;
using T3a = Code03_WidthOfBinaryTree1::TreeNode;
using T3b = Code03_WidthOfBinaryTree2::TreeNode;
using T4 = Code04_DepthOfBinaryTree::TreeNode;
using T5 = Code05_PreorderSerializeAndDeserialize::TreeNode;
using T6 = Code06_LevelorderSerializeAndDeserialize::TreeNode;
using T7 = Code07_PreorderInorderBuildBinaryTree::TreeNode;
using T8 = Code08_CompletenessOfBinaryTree::TreeNode;
using T9 = Code09_CountCompleteTreeNodes::TreeNode;

// ---------- Code01：层序 ----------
static void test01() {
    for (int iter = 0; iter < 300; iter++) {
        int n = (int)(rng() % 61);
        T1 *root = randomTree<T1>(n);
        vector<vector<int>> want;
        collectByLevel(root, 0, want);

        vector<vector<int>> a = Code01_LevelOrderTraversal::levelOrder1(root);
        vector<vector<int>> b = Code01_LevelOrderTraversal::levelOrder2(root);
        CHECK(a == want, "levelOrder1 与暴力不一致, n=" + to_string(n));
        CHECK(b == want, "levelOrder2 与暴力不一致, n=" + to_string(n));
    }
    // 单节点 / 空树
    CHECK(Code01_LevelOrderTraversal::levelOrder2(nullptr).empty(), "空树层序应为空");
    T1 *one = makeNode<T1>(7);
    CHECK(Code01_LevelOrderTraversal::levelOrder2(one) == vector<vector<int>>{{7}}, "单节点层序错");

    // 边界：2000 节点右链，队列容量 2001
    T1 *chain = makeNode<T1>(1);
    T1 *p = chain;
    for (int i = 2; i <= 2000; i++) {
        p->right = makeNode<T1>(i);
        p = p->right;
    }
    vector<vector<int>> c = Code01_LevelOrderTraversal::levelOrder2(chain);
    CHECK((int)c.size() == 2000, "2000 链层数应为 2000, 实际 " + to_string(c.size()));
    CHECK(c[1999] == vector<int>{2000}, "2000 链最后一层错");
    CHECK((int)Code01_LevelOrderTraversal::levelOrder1(chain).size() == 2000, "levelOrder1 2000 链层数错");

    // 满二叉树 10 层 = 1023 节点
    T1 *full = completeTree<T1>(1023);
    vector<vector<int>> f = Code01_LevelOrderTraversal::levelOrder2(full);
    CHECK((int)f.size() == 10 && (int)f[9].size() == 512, "1023 节点满树层序错");
    cout << "Code01 ok\n";
}

// ---------- Code02：锯齿层序 ----------
static void test02() {
    for (int iter = 0; iter < 300; iter++) {
        int n = (int)(rng() % 61);
        T2 *root = randomTree<T2>(n);
        vector<vector<int>> want;
        collectByLevel(root, 0, want);
        for (int i = 0; i < (int)want.size(); i++) {
            if (i & 1) {
                reverse(want[i].begin(), want[i].end());
            }
        }
        vector<vector<int>> got = Code02_ZigzagLevelOrderTraversal::zigzagLevelOrder(root);
        CHECK(got == want, "锯齿层序与暴力不一致, n=" + to_string(n));
    }
    CHECK(Code02_ZigzagLevelOrderTraversal::zigzagLevelOrder(nullptr).empty(), "空树锯齿层序应为空");

    T2 *full = completeTree<T2>(1023);
    vector<vector<int>> f = Code02_ZigzagLevelOrderTraversal::zigzagLevelOrder(full);
    CHECK((int)f.size() == 10, "满树锯齿层数错");
    CHECK(f[1][0] == 3 && f[1].back() == 2, "满树第 2 层应反向");
    CHECK(f[2][0] == 4 && f[2].back() == 7, "满树第 3 层应正向");

    // 2000 节点右链（队列容量边界）
    T2 *chain = makeNode<T2>(1);
    T2 *p = chain;
    for (int i = 2; i <= 2000; i++) {
        p->right = makeNode<T2>(i);
        p = p->right;
    }
    CHECK((int)Code02_ZigzagLevelOrderTraversal::zigzagLevelOrder(chain).size() == 2000, "2000 链锯齿层数错");
    cout << "Code02 ok\n";
}

// ---------- Code03：最大特殊宽度 ----------
static void test03() {
    for (int iter = 0; iter < 400; iter++) {
        int n = (int)(rng() % 41);
        T3a *root = randomTree<T3a>(n);
        int want = bruteWidth(root);
        CHECK(Code03_WidthOfBinaryTree1::widthOfBinaryTree(root) == want,
              "宽度 java 版与暴力不一致, n=" + to_string(n) + " want=" + to_string(want));
        CHECK(Code03_WidthOfBinaryTree2::widthOfBinaryTree(convertShape<T3a, T3b>(root)) == want,
              "宽度 C++ 版与暴力不一致, n=" + to_string(n) + " want=" + to_string(want));
    }
    // 稀疏树：LeetCode 例子 [1,3,2,5,3,null,9] 宽度 4
    T3a *e = makeNode<T3a>(1);
    e->left = makeNode<T3a>(3);
    e->right = makeNode<T3a>(2);
    e->left->left = makeNode<T3a>(5);
    e->left->right = makeNode<T3a>(3);
    e->right->right = makeNode<T3a>(9);
    CHECK(Code03_WidthOfBinaryTree1::widthOfBinaryTree(e) == 4, "样例 1 宽度应为 4");
    CHECK(Code03_WidthOfBinaryTree2::widthOfBinaryTree(convertShape<T3a, T3b>(e)) == 4, "样例 1 宽度应为 4 (C++)");

    // 边界：60 节点右链，每层只有 1 个节点，宽度恒为 1（编号 2^60 量级，long long 不溢出）
    T3a *chain = makeNode<T3a>(1);
    T3a *p = chain;
    for (int i = 2; i <= 60; i++) {
        p->right = makeNode<T3a>(i);
        p = p->right;
    }
    CHECK(Code03_WidthOfBinaryTree1::widthOfBinaryTree(chain) == 1, "右链宽度应为 1");
    CHECK(Code03_WidthOfBinaryTree2::widthOfBinaryTree(convertShape<T3a, T3b>(chain)) == 1, "右链宽度应为 1 (C++)");

    // 满二叉树 10 层，最后一层 512 个节点，宽度 512
    T3a *full = completeTree<T3a>(1023);
    CHECK(Code03_WidthOfBinaryTree1::widthOfBinaryTree(full) == 512, "满树宽度应为 512");
    CHECK(Code03_WidthOfBinaryTree2::widthOfBinaryTree(convertShape<T3a, T3b>(full)) == 512, "满树宽度应为 512 (C++)");
    cout << "Code03 ok\n";
}

// ---------- Code04：最大 / 最小深度 ----------
static void test04() {
    Code04_DepthOfBinaryTree obj;
    CHECK(Code04_DepthOfBinaryTree::maxDepth(nullptr) == 0, "空树最大深度应为 0");
    CHECK(obj.minDepth(nullptr) == 0, "空树最小深度应为 0");
    T4 *one = makeNode<T4>(1);
    CHECK(Code04_DepthOfBinaryTree::maxDepth(one) == 1, "单节点最大深度应为 1");
    CHECK(obj.minDepth(one) == 1, "单节点最小深度应为 1");

    for (int iter = 0; iter < 400; iter++) {
        int n = 1 + (int)(rng() % 60);
        T4 *root = randomTree<T4>(n);
        CHECK(Code04_DepthOfBinaryTree::maxDepth(root) == bruteMaxDepth(root),
              "最大深度与暴力不一致, n=" + to_string(n));
        CHECK(obj.minDepth(root) == bruteMinDepth(root), "最小深度与暴力不一致, n=" + to_string(n));
    }

    // 只有右孩子的树：最小深度必须走到叶子，是 2 不是 1
    T4 *r = makeNode<T4>(1);
    r->right = makeNode<T4>(2);
    CHECK(obj.minDepth(r) == 2, "只有右孩子时最小深度应为 2");

    // 2000 节点右链：最大深度 2000
    T4 *chain = makeNode<T4>(1);
    T4 *p = chain;
    for (int i = 2; i <= 2000; i++) {
        p->right = makeNode<T4>(i);
        p = p->right;
    }
    CHECK(Code04_DepthOfBinaryTree::maxDepth(chain) == 2000, "2000 链最大深度应为 2000");
    cout << "Code04 ok\n";
}

// ---------- Code05：先序序列化 ----------
static void test05() {
    Code05_PreorderSerializeAndDeserialize::Codec codec;
    CHECK(codec.serialize(nullptr) == "#,", "空树先序序列应为 \"#,\"");
    CHECK(codec.deserialize("#,") == nullptr, "反序列化 \"#,\" 应为空");
    CHECK(codec.serialize(codec.deserialize("#,")) == "#,", "空树往返错");

    for (int iter = 0; iter < 300; iter++) {
        int n = (int)(rng() % 61);
        T5 *root = randomTree<T5>(n);
        string s1 = codec.serialize(root);
        T5 *back = codec.deserialize(s1);
        CHECK(ser(back) == ser(root), "先序往返结构不一致, n=" + to_string(n));
        CHECK(codec.serialize(back) == s1, "先序往返字符串不一致, n=" + to_string(n));
    }

    // 负数节点值
    T5 *neg = makeNode<T5>(-5);
    neg->left = makeNode<T5>(-100);
    neg->right = makeNode<T5>(0);
    string ns = codec.serialize(neg);
    CHECK(codec.serialize(codec.deserialize(ns)) == ns, "负数先序往返错");

    // 边界：300 节点链
    T5 *chain = makeNode<T5>(1);
    T5 *p = chain;
    for (int i = 2; i <= 300; i++) {
        p->left = makeNode<T5>(i);
        p = p->left;
    }
    string cs = codec.serialize(chain);
    CHECK(ser(codec.deserialize(cs)) == ser(chain), "300 节点链先序往返错");
    cout << "Code05 ok\n";
}

// ---------- Code06：按层序列化 ----------
static void test06() {
    Code06_LevelorderSerializeAndDeserialize::Codec codec;
    CHECK(codec.serialize(nullptr) == "", "空树按层序列应为空串");
    CHECK(codec.deserialize("") == nullptr, "空串反序列化应为空");

    for (int iter = 0; iter < 300; iter++) {
        int n = (int)(rng() % 61);
        T6 *root = randomTree<T6>(n);
        string s1 = codec.serialize(root);
        T6 *back = codec.deserialize(s1);
        CHECK(ser(back) == ser(root), "按层往返结构不一致, n=" + to_string(n));
        CHECK(codec.serialize(back) == s1, "按层往返字符串不一致, n=" + to_string(n));
    }

    T6 *neg = makeNode<T6>(-7);
    neg->left = makeNode<T6>(7);
    string ns = codec.serialize(neg);
    CHECK(codec.serialize(codec.deserialize(ns)) == ns, "负数按层往返错");

    // 边界：300 节点链（每层都要补 "#"）
    T6 *chain = makeNode<T6>(1);
    T6 *p = chain;
    for (int i = 2; i <= 300; i++) {
        p->right = makeNode<T6>(i);
        p = p->right;
    }
    string cs = codec.serialize(chain);
    CHECK(ser(codec.deserialize(cs)) == ser(chain), "300 节点链按层往返错");
    cout << "Code06 ok\n";
}

// ---------- Code07：先序 + 中序建树 ----------
static void test07() {
    for (int iter = 0; iter < 300; iter++) {
        int n = 1 + (int)(rng() % 60);
        T7 *root = randomTree<T7>(n);
        // 用 1..n 不同值保证中序位置唯一
        vector<int> pre, in;
        preOrder(root, pre);
        inOrder(root, in);
        T7 *back = Code07_PreorderInorderBuildBinaryTree::buildTree(pre, in);
        CHECK(ser(back) == ser(root), "先序中序重建结构不一致, n=" + to_string(n));

        vector<int> pre2, in2;
        preOrder(back, pre2);
        inOrder(back, in2);
        CHECK(pre2 == pre && in2 == in, "重建后先序/中序序列不回原");
    }
    // 空输入
    CHECK(Code07_PreorderInorderBuildBinaryTree::buildTree({}, {}) == nullptr, "空序列应建出空树");
    // 长度不一致返回空
    CHECK(Code07_PreorderInorderBuildBinaryTree::buildTree({1}, {}) == nullptr, "长度不一致应返回空");

    // 边界：200 节点单链（左链），递归深度 200
    vector<int> pre, in;
    for (int i = 1; i <= 200; i++) {
        pre.push_back(i);
        in.push_back(i);
    }
    T7 *chain = Code07_PreorderInorderBuildBinaryTree::buildTree(pre, in);
    CHECK(bruteCount(chain) == 200, "200 节点链重建节点数错");
    CHECK(bruteMaxDepth(chain) == 200, "200 节点链重建深度错");
    cout << "Code07 ok\n";
}

// ---------- Code08：完全二叉树判定 ----------
static void test08() {
    CHECK(Code08_CompletenessOfBinaryTree::isCompleteTree(nullptr), "空树应为完全二叉树");

    for (int iter = 0; iter < 400; iter++) {
        int n = (int)(rng() % 101); // 队列容量 MAXN=101
        T8 *root = randomTree<T8>(n);
        bool want = bruteComplete(root);
        CHECK(Code08_CompletenessOfBinaryTree::isCompleteTree(root) == want,
              "完全二叉树判定与暴力不一致, n=" + to_string(n));
    }

    // 完全二叉树 1..100 号堆式构件，应为 true
    T8 *c100 = completeTree<T8>(100);
    CHECK(Code08_CompletenessOfBinaryTree::isCompleteTree(c100), "100 节点完全二叉树应判 true");
    T9 *c100b = completeTree<T9>(100);
    CHECK(Code09_CountCompleteTreeNodes::countNodes(c100b) == 100, "100 节点完全二叉树节点数应 100");

    // 满二叉树 63 节点，true
    T8 *full = completeTree<T8>(63);
    CHECK(Code08_CompletenessOfBinaryTree::isCompleteTree(full), "63 节点满树应判 true");

    // 有右无左 —— 必 false
    T8 *bad1 = makeNode<T8>(1);
    bad1->right = makeNode<T8>(2);
    CHECK(!Code08_CompletenessOfBinaryTree::isCompleteTree(bad1), "有右无左应判 false");

    // 6 节点完全树里挖掉左孩子（3 只剩右孩子）—— false
    T8 *bad2 = completeTree<T8>(7);
    bad2->right->left = nullptr; // 节点 3 的左孩子 6 被摘掉，右边 7 还在
    CHECK(!Code08_CompletenessOfBinaryTree::isCompleteTree(bad2), "左侧缺洞应判 false");

    // 6 节点完全树（3 只有左孩子 6）—— true
    T8 *ok6 = completeTree<T8>(6);
    CHECK(Code08_CompletenessOfBinaryTree::isCompleteTree(ok6), "6 节点完全树应判 true");

    // 6 节点完全树再给 4 号节点挂一个右孩子 —— 叶子层不靠左，false
    T8 *bad3 = completeTree<T8>(6);
    bad3->left->left->right = makeNode<T8>(7);
    CHECK(!Code08_CompletenessOfBinaryTree::isCompleteTree(bad3), "叶子层右凸应判 false");
    cout << "Code08 ok\n";
}

// ---------- Code09：完全二叉树节点个数 ----------
static void test09() {
    CHECK(Code09_CountCompleteTreeNodes::countNodes(nullptr) == 0, "空树节点数应为 0");

    for (int iter = 0; iter < 400; iter++) {
        int n = (int)(rng() % 101);
        // 本题只对「完全二叉树」成立，所以必须先按堆式编号造出完全二叉树，
        // 再和暴力节点数比（随手造的任意形状树不在此题定义域内）
        T9 *root = completeTree<T9>(n);
        CHECK(Code09_CountCompleteTreeNodes::countNodes(root) == bruteCount(root),
              "节点数与暴力不一致, n=" + to_string(n));
        CHECK(Code09_CountCompleteTreeNodes::countNodes(root) == n,
              "节点数应等于构造时的节点数, n=" + to_string(n));
    }

    // 边界：65535 = 2^16-1 满二叉树
    {
        int n = 65535;
        T9 *root = completeTree<T9>(n);
        CHECK(Code09_CountCompleteTreeNodes::countNodes(root) == n, "65535 满树节点数错");
    }
    // 边界：100000 节点完全二叉树（最后一层不满）
    {
        int n = 100000;
        T9 *root = completeTree<T9>(n);
        CHECK(Code09_CountCompleteTreeNodes::countNodes(root) == n, "100000 完全树节点数错");
    }
    // 单节点
    T9 *one = makeNode<T9>(1);
    CHECK(Code09_CountCompleteTreeNodes::countNodes(one) == 1, "单节点节点数应为 1");
    cout << "Code09 ok\n";
}

int main() {
    test01();
    test02();
    test03();
    test04();
    test05();
    test06();
    test07();
    test08();
    test09();
    cout << "all pass\n";
    return 0;
}