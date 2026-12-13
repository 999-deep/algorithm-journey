// ============================================================
// 第 100 集【扩展】KMP算法原理和代码详解  ·  tests.cpp
// 对拍 + 边界检查。全部通过打印 all pass。
//   编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
//   运行：.\tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_KMP.cpp"
#include "Code02_SubtreeOfAnotherTree.cpp"

#include <random>

static mt19937 rng(2026100u);

static int checkId = 0;

#define CHECK(cond, msg)                                                        \
    do {                                                                        \
        if (!(cond)) {                                                          \
            cout << "FAIL [" << ++checkId << "] " << msg << "\n";                \
            exit(1);                                                            \
        }                                                                       \
    } while (0)

// ============================================================
// 一、Code01_KMP：kmp 与暴力 find 对拍
// ============================================================
// 独立实现：暴力逐位比对，作为 kmp 的参照
static int naiveStrStr(const string &s1, const string &s2) {
    int n = (int)s1.size(), m = (int)s2.size();
    if (m == 0) {
        return 0;
    }
    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && s1[i + j] == s2[j]) {
            j++;
        }
        if (j == m) {
            return i;
        }
    }
    return -1;
}

static void testKmp() {
    using K = Code01_KMP;

    // 1) 小范围穷举：s1 取 {a,b} 上长度 0..6 的所有串，s2 取长度 0..4 的所有串
    for (int len1 = 0; len1 <= 6; len1++) {
        for (int mask1 = 0; mask1 < (1 << len1); mask1++) {
            string s1;
            for (int i = 0; i < len1; i++) {
                s1.push_back(((mask1 >> i) & 1) ? 'b' : 'a');
            }
            for (int len2 = 0; len2 <= 4; len2++) {
                for (int mask2 = 0; mask2 < (1 << len2); mask2++) {
                    string s2;
                    for (int i = 0; i < len2; i++) {
                        s2.push_back(((mask2 >> i) & 1) ? 'b' : 'a');
                    }
                    int want = naiveStrStr(s1, s2);
                    int got = K::strStr(s1, s2);
                    CHECK(want == got, "KMP 穷举失配 s1=" << s1 << " s2=" << s2
                                            << " want=" << want << " got=" << got);
                }
            }
        }
    }

    // 2) 随机对拍：字母表大小 2 / 3 / 26 各跑一批，长度含 0
    const int rounds = 30000;
    for (int r = 0; r < rounds; r++) {
        int alpha = (r % 3 == 0) ? 2 : (r % 3 == 1 ? 3 : 26);
        int len1 = (int)(rng() % 41);
        int len2 = (int)(rng() % 11);
        string s1, s2;
        for (int i = 0; i < len1; i++) {
            s1.push_back((char)('a' + rng() % alpha));
        }
        for (int i = 0; i < len2; i++) {
            s2.push_back((char)('a' + rng() % alpha));
        }
        int want = naiveStrStr(s1, s2);
        int got = K::strStr(s1, s2);
        CHECK(want == got, "KMP 随机失配 s1=" << s1 << " s2=" << s2
                                        << " want=" << want << " got=" << got);
        // 再用标准库 find 交叉验证一遍暴力实现本身
        int want2 = (len2 == 0) ? 0 : (int)s1.find(s2);
        CHECK(want == want2, "暴力参照与 std::string::find 不一致 s1=" << s1 << " s2=" << s2);
    }

    // 3) 大边界：LeetCode 数据范围 n, m <= 1e4
    {
        // 最坏情况 1：全 a 主串 + 长 a 后跟 b 的模式串，匹配失败，考察 n 指针不回退
        string s1(10000, 'a');
        string s2(9999, 'a');
        s2.push_back('b');
        CHECK(K::strStr(s1, s2) == -1, "KMP 1e4 全 a 主串应返回 -1");
        CHECK(K::strStr(s1, s1) == 0, "KMP 1e4 完全相同应返回 0");

        // 最坏情况 2：模式串出现大量真前后缀，最后一位才失配
        string s3 = string(5000, 'a') + "ab";
        string s4 = string(5000, 'a') + "ac";
        CHECK(K::strStr(s3, s4) == -1, "KMP 长前缀相同应返回 -1");

        // 边界：单字符、模式比主串长、答案在末尾
        CHECK(K::strStr("a", "a") == 0, "KMP 单字符应匹配");
        CHECK(K::strStr("a", "aa") == -1, "KMP 模式串更长应返回 -1");
        CHECK(K::strStr(string(10000, 'a'), "a") == 0, "KMP 模式串为 a 应返回 0");
        string last(9999, 'a');
        last.push_back('b');
        CHECK(K::strStr(last, "ab") == 9998, "KMP 答案在末尾");
        // 空串边界（原 java 没处理，这里已补保护）
        CHECK(K::strStr("abc", "") == 0, "KMP 空模式串应返回 0");
        CHECK(K::strStr("", "") == 0, "KMP 双空串应返回 0");
    }
    cout << "[Code01_KMP] ok\n";
}

// ============================================================
// 二、Code02_SubtreeOfAnotherTree：两种解法和独立暴力对拍
// ============================================================
using T = Code02_SubtreeOfAnotherTree;
using N = T::TreeNode;

static N *makeNode(int v) {
    N *p = new N(v);
    p->left = nullptr;
    p->right = nullptr;
    return p;
}

// 随机 n 个节点的二叉树：每次把新节点挂到某个还有空位的已存在节点上
static N *randomTree(int n, int alpha) {
    if (n <= 0) {
        return nullptr;
    }
    N *root = makeNode((int)(rng() % alpha) + 1);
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
            N *nd = makeNode((int)(rng() % alpha) + 1);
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

// 独立的「两棵树完全一样」参照实现
static bool sameRef(N *a, N *b) {
    if (a == nullptr || b == nullptr) {
        return a == b;
    }
    return a->val == b->val && sameRef(a->left, b->left) && sameRef(a->right, b->right);
}

// 独立的暴力参照：枚举 t1 的每个节点做整树比对
// 原版语义：t2 为空树时返回 true
static bool isSubtreeRef(N *t1, N *t2) {
    if (t2 == nullptr) {
        return true;
    }
    if (t1 == nullptr) {
        return false;
    }
    return sameRef(t1, t2) || isSubtreeRef(t1->left, t2) || isSubtreeRef(t1->right, t2);
}

static N *deepCopy(N *p) {
    if (p == nullptr) {
        return nullptr;
    }
    N *q = makeNode(p->val);
    q->left = deepCopy(p->left);
    q->right = deepCopy(p->right);
    return q;
}

// 收集所有节点，用于随机截取一棵子树
static void collect(N *p, vector<N *> &out) {
    if (p == nullptr) {
        return;
    }
    out.push_back(p);
    collect(p->left, out);
    collect(p->right, out);
}

static int countNodes(N *p) {
    return p == nullptr ? 0 : countNodes(p->left) + countNodes(p->right) + 1;
}

static void testSubtree() {
    // 1) 小范围随机：形状随机 + 值域 2~3 种，让「碰巧相同」的情况足够多
    const int rounds = 4000;
    for (int r = 0; r < rounds; r++) {
        int alpha = (r % 2 == 0) ? 2 : 3;
        int n1 = (int)(rng() % 25) + 1;
        int n2 = (int)(rng() % 8) + 1;
        N *t1 = randomTree(n1, alpha);
        N *t2 = randomTree(n2, alpha);

        bool want = isSubtreeRef(t1, t2);
        bool got1 = T::isSubtree(t1, t2);
        bool got2 = T::isSubtree2(t1, t2);
        CHECK(want == got1, "isSubtree 方法1 与暴力不一致 round=" << r
                                    << " n1=" << n1 << " n2=" << n2);
        CHECK(want == got2, "isSubtree 方法2(KMP) 与暴力不一致 round=" << r
                                    << " n1=" << n1 << " n2=" << n2
                                    << " t2size=" << countNodes(t2));

        // 2) 同一批里再测「一定是子树」的情形：随机截取 t1 的某棵子树作为 t2
        vector<N *> nodes;
        collect(t1, nodes);
        N *pick = nodes[rng() % nodes.size()];
        N *t3 = deepCopy(pick);
        CHECK(T::isSubtree(t1, t3), "方法1 应判定截取出的子树为 true round=" << r);
        CHECK(T::isSubtree2(t1, t3), "方法2 应判定截取出的子树为 true round=" << r);
        CHECK(isSubtreeRef(t1, t3), "暴力参照应判定截取出的子树为 true round=" << r);
    }

    // 3) 空树语义
    {
        N *t = randomTree(5, 2);
        CHECK(T::isSubtree(nullptr, nullptr) == true, "两棵空树应为 true");
        CHECK(T::isSubtree2(nullptr, nullptr) == true, "两棵空树应为 true（KMP 版）");
        CHECK(T::isSubtree(t, nullptr) == true, "空树是任何树的子树（方法1）");
        CHECK(T::isSubtree2(t, nullptr) == true, "空树是任何树的子树（方法2）");
        CHECK(T::isSubtree(nullptr, t) == false, "空主树不含非空子树（方法1）");
        CHECK(T::isSubtree2(nullptr, t) == false, "空主树不含非空子树（方法2）");
    }

    // 4) 序列化的经典假阳性陷阱：只写值不写 null 会误判，必须验证带 null 的实现不误判
    //    t1 = [1,2,3]（2 是左孩子、3 是右孩子，2 没有孩子）
    //    t2 = [2,3]（3 是 2 的右孩子）
    //    单看先序值序列 [1,2,3] 与 [2,3] 是包含关系，但 t2 不是 t1 的子树。
    {
        N *t1 = makeNode(1);
        t1->left = makeNode(2);
        t1->right = makeNode(3);
        N *t2 = makeNode(2);
        t2->right = makeNode(3);

        CHECK(T::isSubtree(t1, t2) == false, "t1=[1,2,3] t2=[2,null,3] 应为 false（方法1）");
        CHECK(T::isSubtree2(t1, t2) == false, "t1=[1,2,3] t2=[2,null,3] 应为 false（方法2，null 标记必须起作用）");

        // 反过来 t2 恰好真实是子树时必须为 true
        N *t3 = makeNode(2);
        t3->left = makeNode(4);
        t1->left->left = makeNode(4);
        CHECK(T::isSubtree2(t1, t3), "补上左孩子 4 后同样结构应为 true（方法2）");
    }

    // 5) 大边界：LeetCode 范围 root 至多 2000 节点、subRoot 至多 1000 节点
    {
        // 5.1 单链 2000 节点，整条值都是 1；subRoot 取前 1000 个节点的链 -> true
        N *chain = nullptr;
        for (int i = 0; i < 2000; i++) {
            N *nd = makeNode(1);
            nd->right = chain;
            chain = nd;
        }
        N *sub = nullptr;
        for (int i = 0; i < 1000; i++) {
            N *nd = makeNode(1);
            nd->right = sub;
            sub = nd;
        }
        CHECK(T::isSubtree(chain, sub), "2000 长链包含 1000 长链（方法1）");
        CHECK(T::isSubtree2(chain, sub), "2000 长链包含 1000 长链（方法2）");

        // 5.2 同样长度但末位值不同 -> false
        N *chain2 = nullptr;
        for (int i = 0; i < 1000; i++) {
            N *nd = makeNode(i == 999 ? 2 : 1);
            nd->right = chain2;
            chain2 = nd;
        }
        CHECK(T::isSubtree(chain, chain2) == false, "链末位值不同应为 false（方法1）");
        CHECK(T::isSubtree2(chain, chain2) == false, "链末位值不同应为 false（方法2）");

        // 5.3 完全相同的 2000 长链 -> true
        N *chain3 = deepCopy(chain);
        CHECK(T::isSubtree(chain, chain3), "2000 长链自我匹配（方法1）");
        CHECK(T::isSubtree2(chain, chain3), "2000 长链自我匹配（方法2）");

        // 5.4 完全同值但结构不同的两棵树，必须被判 false
        //     t1 是一条全是 1 的左斜链；t2 是「根 + 左孩子 + 右孩子」的满二叉树
        N *leftChain = nullptr;
        for (int i = 0; i < 100; i++) {
            N *nd = makeNode(1);
            nd->left = leftChain;
            leftChain = nd;
        }
        N *balanced = makeNode(1);
        balanced->left = makeNode(1);
        balanced->right = makeNode(1);
        CHECK(T::isSubtree(leftChain, balanced) == false, "同值不同结构应为 false（方法1）");
        CHECK(T::isSubtree2(leftChain, balanced) == false, "同值不同结构应为 false（方法2）");
    }
    cout << "[Code02_SubtreeOfAnotherTree] ok\n";
}

int main() {
    testKmp();
    testSubtree();
    cout << "all pass\n";
    return 0;
}