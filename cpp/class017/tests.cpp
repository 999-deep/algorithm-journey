// ============================================================
// 第 017 集 · 对拍 / 边界测试
//   1. 小数据随机建树，把三个递归遍历的打印结果抓下来，
//      与三份独立的迭代实现逐项比对；
//   2. 用「自己模拟递归序」记录第 1/2/3 次经过的节点，
//      验证先序 == 第 1 次、中序 == 第 2 次、后序 == 第 3 次（递归序结论）；
//   3. 边界：空树、单节点、20000 深的左斜链、65535 节点的完全二叉树。
// 编译：g++ -std=c++17 -O2 -Wall -o tests.exe tests.cpp
// ============================================================
#define NO_MAIN
#include "BinaryTreeTraversalRecursion.cpp"

using Tree = BinaryTreeTraversalRecursion;
using Node = Tree::TreeNode;

static vector<int> parseInts(const string &s) {
    vector<int> res;
    stringstream ss(s);
    int x;
    while (ss >> x) {
        res.push_back(x);
    }
    return res;
}

template <typename F>
static string capture(F f) {
    ostringstream os;
    streambuf *old = cout.rdbuf(os.rdbuf());
    f();
    cout.rdbuf(old);
    return os.str();
}

// ---------- 三份独立的迭代实现（不依赖被测试的递归代码） ----------
static vector<int> iterPre(Node *head) {
    vector<int> res;
    if (!head) return res;
    vector<Node *> st{head};
    while (!st.empty()) {
        Node *cur = st.back();
        st.pop_back();
        res.push_back(cur->val);
        if (cur->right) st.push_back(cur->right);
        if (cur->left) st.push_back(cur->left);
    }
    return res;
}

static vector<int> iterIn(Node *head) {
    vector<int> res;
    vector<Node *> st;
    Node *cur = head;
    while (cur || !st.empty()) {
        while (cur) {
            st.push_back(cur);
            cur = cur->left;
        }
        cur = st.back();
        st.pop_back();
        res.push_back(cur->val);
        cur = cur->right;
    }
    return res;
}

static vector<int> iterPos(Node *head) {
    vector<int> res;
    if (!head) return res;
    vector<Node *> s1{head}, s2;
    while (!s1.empty()) {
        Node *cur = s1.back();
        s1.pop_back();
        s2.push_back(cur);
        if (cur->left) s1.push_back(cur->left);
        if (cur->right) s1.push_back(cur->right);
    }
    for (int i = (int)s2.size() - 1; i >= 0; --i) {
        res.push_back(s2[i]->val);
    }
    return res;
}

// ---------- 模拟递归序：记录每个节点第 1/2/3 次被经过 ----------
static void simRecursionOrder(Node *head, vector<int> &v1, vector<int> &v2, vector<int> &v3) {
    if (!head) return;
    v1.push_back(head->val);
    simRecursionOrder(head->left, v1, v2, v3);
    v2.push_back(head->val);
    simRecursionOrder(head->right, v1, v2, v3);
    v3.push_back(head->val);
}

// ---------- 随机树生成 ----------
static Node *randomTree(int n, mt19937 &rng) {
    if (n <= 0) return nullptr;
    Node *root = new Node(1);
    vector<Node *> nodes{root};
    for (int v = 2; v <= n; ++v) {
        while (true) {
            Node *p = nodes[rng() % nodes.size()];
            if (rng() & 1) {
                if (!p->left) {
                    p->left = new Node(v);
                    nodes.push_back(p->left);
                    break;
                }
            } else {
                if (!p->right) {
                    p->right = new Node(v);
                    nodes.push_back(p->right);
                    break;
                }
            }
        }
    }
    return root;
}

static int failures = 0;

static void check(bool ok, const string &what) {
    if (!ok) {
        ++failures;
        cout << "FAIL: " << what << "\n";
    }
}

static void verifyTree(Node *root, const string &tag) {
    vector<int> pre = parseInts(capture([&] { Tree::preOrder(root); }));
    vector<int> in = parseInts(capture([&] { Tree::inOrder(root); }));
    vector<int> pos = parseInts(capture([&] { Tree::posOrder(root); }));

    check(pre == iterPre(root), tag + " preOrder vs 迭代");
    check(in == iterIn(root), tag + " inOrder vs 迭代");
    check(pos == iterPos(root), tag + " posOrder vs 迭代");

    vector<int> v1, v2, v3;
    simRecursionOrder(root, v1, v2, v3);
    check(pre == v1, tag + " preOrder == 递归序第1次");
    check(in == v2, tag + " inOrder == 递归序第2次");
    check(pos == v3, tag + " posOrder == 递归序第3次");

    int n = (int)pre.size();
    check((int)in.size() == n && (int)pos.size() == n, tag + " 三种序节点数一致");
}

int main() {
    // 1. 原 java main 里的那棵树
    {
        Node *head = new Node(1);
        head->left = new Node(2);
        head->right = new Node(3);
        head->left->left = new Node(4);
        head->left->right = new Node(5);
        head->right->left = new Node(6);
        head->right->right = new Node(7);

        verifyTree(head, "固定树7节点");
        check((parseInts(capture([&] { Tree::preOrder(head); })) == vector<int>{1, 2, 4, 5, 3, 6, 7}),
              "固定树 先序 = 1 2 4 5 3 6 7");
        check((parseInts(capture([&] { Tree::inOrder(head); })) == vector<int>{4, 2, 5, 1, 6, 3, 7}),
              "固定树 中序 = 4 2 5 1 6 3 7");
        check((parseInts(capture([&] { Tree::posOrder(head); })) == vector<int>{4, 5, 2, 6, 7, 3, 1}),
              "固定树 后序 = 4 5 2 6 7 3 1");
    }

    // 2. 空树 / 单节点
    verifyTree(nullptr, "空树");
    check(capture([&] { Tree::preOrder(nullptr); }).empty(), "空树 先序不打印");
    verifyTree(new Node(42), "单节点");

    // 3. 随机树对拍
    mt19937 rng(20261211);
    for (int t = 0; t < 500; ++t) {
        int n = 1 + (int)(rng() % 30);
        Node *root = randomTree(n, rng);
        verifyTree(root, "随机树#" + to_string(t) + "(n=" + to_string(n) + ")");
    }

    // 4. 边界：20000 深的左斜链
    {
        Node *root = new Node(1);
        Node *cur = root;
        for (int v = 2; v <= 20000; ++v) {
            cur->left = new Node(v);
            cur = cur->left;
        }
        verifyTree(root, "左斜链20000");
        check(parseInts(capture([&] { Tree::preOrder(root); })) == iterPre(root), "斜链 先序");
    }

    // 5. 边界：65535 节点的完全二叉树（值按层序 1..65535）
    {
        int n = 65535;
        vector<Node *> nodes(n + 1, nullptr);
        for (int i = 1; i <= n; ++i) nodes[i] = new Node(i);
        for (int i = 1; i <= n; ++i) {
            if (2 * i <= n) nodes[i]->left = nodes[2 * i];
            if (2 * i + 1 <= n) nodes[i]->right = nodes[2 * i + 1];
        }
        verifyTree(nodes[1], "完全二叉树65535");
    }

    if (failures == 0) {
        cout << "all pass\n";
        return 0;
    }
    cout << failures << " failures\n";
    return 1;
}