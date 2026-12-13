// ============================================================
// 第 018 集【入门】二叉树遍历的非递归实现和复杂度分析  ·  tests
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 检查：随机树对拍（递归参考实现 vs 四个打印版 vs 三个返回数组版）
//       空树、单节点、全左链 200000 节点的最大规模边界
// ============================================================
#define NO_MAIN
#include "BinaryTreeTraversalIteration.cpp"

#include <random>
#include <sstream>

using BT = BinaryTreeTraversalIteration;
using Node = BT::TreeNode;

static int failures = 0;
static long long checks = 0;

static void expect(bool ok, const string& what) {
    ++checks;
    if (!ok) {
        ++failures;
        cout << "[FAIL] " << what << "\n";
    }
}

// ---------- 递归参考实现（独立于被测代码） ----------
static void refPre(Node* t, vector<int>& v) {
    if (!t) return;
    v.push_back(t->val);
    refPre(t->left, v);
    refPre(t->right, v);
}
static void refIn(Node* t, vector<int>& v) {
    if (!t) return;
    refIn(t->left, v);
    v.push_back(t->val);
    refIn(t->right, v);
}
static void refPos(Node* t, vector<int>& v) {
    if (!t) return;
    refPos(t->left, v);
    refPos(t->right, v);
    v.push_back(t->val);
}

static string join(const vector<int>& v) {
    // 与原打印函数一致：每个值后面跟一个空格，最后换行；空树不输出任何字符
    if (v.empty()) return "";
    string s;
    for (size_t i = 0; i < v.size(); ++i) {
        s += to_string(v[i]);
        s += " ";
    }
    s += "\n";
    return s;
}

// 捕获某个打印函数的标准输出
template <typename F>
static string capture(F f) {
    ostringstream oss;
    streambuf* old = cout.rdbuf(oss.rdbuf());
    f();
    cout.rdbuf(old);
    return oss.str();
}

// ---------- 迭代释放，避免深树递归析构爆栈 ----------
static void freeTree(Node* root) {
    if (!root) return;
    vector<Node*> st{root};
    while (!st.empty()) {
        Node* cur = st.back();
        st.pop_back();
        if (cur->left) st.push_back(cur->left);
        if (cur->right) st.push_back(cur->right);
        delete cur;
    }
}

// 随机二叉树：第 i 个节点随机挂到已有节点的空左/空右位置
static Node* randomTree(int n, mt19937& rng) {
    if (n <= 0) return nullptr;
    vector<Node*> nodes;
    nodes.reserve(n);
    nodes.push_back(new Node((int)(rng() % 2001) - 1000));
    for (int i = 1; i < n; ++i) {
        Node* nd = new Node((int)(rng() % 2001) - 1000);
        while (true) {
            Node* p = nodes[rng() % nodes.size()];
            bool goLeft = (rng() & 1) != 0;
            Node*& slot = goLeft ? p->left : p->right;
            if (!slot) { slot = nd; break; }
        }
        nodes.push_back(nd);
    }
    return nodes[0];
}

static void checkTree(Node* root, const string& tag) {
    vector<int> rp, ri, rr;
    refPre(root, rp);
    refIn(root, ri);
    refPos(root, rr);

    expect(BT::preorderTraversal(root) == rp, tag + " preorderTraversal");
    expect(BT::inorderTraversal(root) == ri, tag + " inorderTraversal");
    expect(BT::postorderTraversalTwoStacks(root) == rr, tag + " postorderTraversalTwoStacks");
    expect(BT::postorderTraversalOneStack(root) == rr, tag + " postorderTraversalOneStack");

    expect(capture([&] { BT::preOrder(root); }) == join(rp), tag + " preOrder 打印");
    expect(capture([&] { BT::inOrder(root); }) == join(ri), tag + " inOrder 打印");
    expect(capture([&] { BT::posOrderTwoStacks(root); }) == join(rr), tag + " posOrderTwoStacks 打印");
    expect(capture([&] { BT::posOrderOneStack(root); }) == join(rr), tag + " posOrderOneStack 打印");
}

int main() {
    // 1) 空树
    {
        expect(BT::preorderTraversal(nullptr).empty(), "空树 preorder");
        expect(BT::inorderTraversal(nullptr).empty(), "空树 inorder");
        expect(BT::postorderTraversalTwoStacks(nullptr).empty(), "空树 postorder2");
        expect(BT::postorderTraversalOneStack(nullptr).empty(), "空树 postorder1");
        expect(capture([] { BT::preOrder(nullptr); }).empty(), "空树 preOrder 不输出");
        expect(capture([] { BT::inOrder(nullptr); }).empty(), "空树 inOrder 不输出");
        expect(capture([] { BT::posOrderTwoStacks(nullptr); }).empty(), "空树 posOrder2 不输出");
        expect(capture([] { BT::posOrderOneStack(nullptr); }).empty(), "空树 posOrder1 不输出");
    }

    // 2) 单节点
    {
        Node* root = new Node(42);
        checkTree(root, "单节点");
        freeTree(root);
    }

    // 3) 原 main 里那棵树：先序 1 2 4 5 3 6 7，中序 4 2 5 1 6 3 7，后序 4 5 2 6 7 3 1
    {
        Node* root = new Node(1);
        root->left = new Node(2);
        root->right = new Node(3);
        root->left->left = new Node(4);
        root->left->right = new Node(5);
        root->right->left = new Node(6);
        root->right->right = new Node(7);
        expect(BT::preorderTraversal(root) == vector<int>({1, 2, 4, 5, 3, 6, 7}), "样例先序");
        expect(BT::inorderTraversal(root) == vector<int>({4, 2, 5, 1, 6, 3, 7}), "样例中序");
        expect(BT::postorderTraversalTwoStacks(root) == vector<int>({4, 5, 2, 6, 7, 3, 1}), "样例后序-2栈");
        expect(BT::postorderTraversalOneStack(root) == vector<int>({4, 5, 2, 6, 7, 3, 1}), "样例后序-1栈");
        freeTree(root);
    }

    // 4) 随机树对拍
    mt19937 rng(20261211u);
    for (int round = 0; round < 3000; ++round) {
        int n = (int)(rng() % 13);  // 0..12
        Node* root = randomTree(n, rng);
        checkTree(root, "随机树 n=" + to_string(n) + " round=" + to_string(round));
        freeTree(root);
    }

    // 5) 只有左孩子的链：先序 1..n，中序 n..1，后序 n..1
    {
        const int n = 200000;
        Node* root = new Node(1);
        Node* cur = root;
        for (int i = 2; i <= n; ++i) {
            cur->left = new Node(i);
            cur = cur->left;
        }
        vector<int> pre, in, pos;
        pre.reserve(n); in.reserve(n); pos.reserve(n);
        for (int i = 1; i <= n; ++i) pre.push_back(i);
        for (int i = n; i >= 1; --i) { in.push_back(i); pos.push_back(i); }

        expect(BT::preorderTraversal(root) == pre, "左链 200000 先序");
        expect(BT::inorderTraversal(root) == in, "左链 200000 中序");
        expect(BT::postorderTraversalTwoStacks(root) == pos, "左链 200000 后序-2栈");
        expect(BT::postorderTraversalOneStack(root) == pos, "左链 200000 后序-1栈");

        expect(capture([&] { BT::posOrderOneStack(root); }) == join(pos), "左链 200000 posOrderOneStack 打印");
        freeTree(root);
    }

    // 6) 只有右孩子的链
    {
        const int n = 200000;
        Node* root = new Node(1);
        Node* cur = root;
        for (int i = 2; i <= n; ++i) {
            cur->right = new Node(i);
            cur = cur->right;
        }
        vector<int> pre, in, pos;
        pre.reserve(n); in.reserve(n); pos.reserve(n);
        for (int i = 1; i <= n; ++i) { pre.push_back(i); in.push_back(i); }
        for (int i = n; i >= 1; --i) pos.push_back(i);

        expect(BT::preorderTraversal(root) == pre, "右链 200000 先序");
        expect(BT::inorderTraversal(root) == in, "右链 200000 中序");
        expect(BT::postorderTraversalTwoStacks(root) == pos, "右链 200000 后序-2栈");
        expect(BT::postorderTraversalOneStack(root) == pos, "右链 200000 后序-1栈");
        freeTree(root);
    }

    // 7) 200000 节点随机大树的规模/不变量检查
    {
        const int n = 200000;
        Node* root = randomTree(n, rng);
        vector<int> pre = BT::preorderTraversal(root);
        vector<int> in = BT::inorderTraversal(root);
        vector<int> p2 = BT::postorderTraversalTwoStacks(root);
        vector<int> p1 = BT::postorderTraversalOneStack(root);
        expect((int)pre.size() == n && (int)in.size() == n && (int)p2.size() == n && (int)p1.size() == n,
               "随机大树 各遍历长度 == n");
        expect(p1 == p2, "随机大树 两种后序一致");
        // 同一棵树：先序长度 == 中序长度 == 后序长度，且三个多重集合相同
        vector<int> sa = p2, sb = in;
        sort(sa.begin(), sa.end());
        sort(sb.begin(), sb.end());
        expect(sa == sb, "随机大树 中序与后序多重集相同");
        freeTree(root);
    }

    if (failures == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << failures << " failures / " << checks << " checks\n";
    return 1;
}