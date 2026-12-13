// ============================================================
// 第 100 集【扩展】KMP算法原理和代码详解  ·  Code02_SubtreeOfAnotherTree
// 题目：另一棵树的子树（LeetCode 572）
//   给你两棵二叉树 root 和 subRoot，检验 root 中是否包含和 subRoot 具有
//   相同结构和节点值的子树。存在返回 true，否则返回 false。
// 题目链接：https://leetcode.cn/problems/subtree-of-another-tree/
// 原文件  ：src/class100/Code02_SubtreeOfAnotherTree.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SubtreeOfAnotherTree.cpp -o Code02
// 提交 LeetCode 时把类名改成 Solution（TreeNode 不要提交）。
// 两个版本：
//   isSubtree  —— 方法1，暴力递归，O(n * m)
//   isSubtree2 —— 方法2，二叉树先序序列化 + KMP 匹配，O(n + m)
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_SubtreeOfAnotherTree {

    // 不要提交这个类
    // 原 java 是内部类，C++ 里用嵌套 struct 保持同样的从属关系
    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;

        TreeNode(int v = 0) : val(v), left(nullptr), right(nullptr) {}
    };

    // 方法1
    // 暴力递归
    // 时间复杂度O(n * m)
    static bool isSubtree(TreeNode *t1, TreeNode *t2) {
        if (t1 != nullptr && t2 != nullptr) {
            return same(t1, t2) || isSubtree(t1->left, t2) || isSubtree(t1->right, t2);
        }
        return t2 == nullptr;
    }

    // 判断a和b这两棵树是否完全一样
    static bool same(TreeNode *a, TreeNode *b) {
        if (a == nullptr && b == nullptr) {
            return true;
        }
        if (a != nullptr && b != nullptr) {
            return a->val == b->val && same(a->left, b->left) && same(a->right, b->right);
        }
        return false;
    }

    // 方法2
    // 二叉树先序序列化 + KMP算法匹配
    // 时间复杂度O(n + m)
    //
    // 关键点：序列化必须把空指针也写成一个 token（原 java 里是 null）。
    // 只有带上空指针标记，任意一段「完整子树」的序列在 token 流里才是自洽的：
    // 匹配到 t2 的整段序列时，结构必然也是 t2 那棵树，否则中间的空标记对不上。
    // 如果只写节点值不写 null，就会出现「值的序列匹配了、但结构不是子树」的假阳性。
    static bool isSubtree2(TreeNode *t1, TreeNode *t2) {
        if (t1 != nullptr && t2 != nullptr) {
            vector<string> s1;
            vector<string> s2;
            serial(t1, s1);
            serial(t2, s2);
            return kmp(s1, s2) != -1;
        }
        return t2 == nullptr;
    }

    // 序列化时代表空指针的记号。节点值用 to_string(int) 生成，
    // 一定形如 "123" / "-7"，永远不会等于 "#"，所以 "#" 当哨兵不会和值撞车。
    inline static const string NIL = "#";

    static void serial(TreeNode *head, vector<string> &path) {
        if (head == nullptr) {
            path.push_back(NIL);
        } else {
            path.push_back(to_string(head->val));
            serial(head->left, path);
            serial(head->right, path);
        }
    }

    static int kmp(const vector<string> &s1, const vector<string> &s2) {
        int n = (int)s1.size(), m = (int)s2.size(), x = 0, y = 0;
        vector<int> next = nextArray(s2, m);
        while (x < n && y < m) {
            if (isEqual(s1[x], s2[y])) {
                x++;
                y++;
            } else if (y == 0) {
                x++;
            } else {
                y = next[y];
            }
        }
        return y == m ? x - y : -1;
    }

    static vector<int> nextArray(const vector<string> &s, int m) {
        if (m == 1) {
            return vector<int>{-1};
        }
        vector<int> next(m);
        next[0] = -1;
        next[1] = 0;
        int i = 2, cn = 0;
        while (i < m) {
            if (isEqual(s[i - 1], s[cn])) {
                next[i++] = ++cn;
            } else if (cn > 0) {
                cn = next[cn];
            } else {
                next[i++] = 0;
            }
        }
        return next;
    }

    // 比对两个字符串是否相等
    // a和b可能为null（C++ 里用 NIL 记号表示）
    static bool isEqual(const string &a, const string &b) {
        if (a == NIL && b == NIL) {
            return true;
        }
        if (a != NIL && b != NIL) {
            return a == b;
        }
        return false;
    }
};

#ifndef NO_MAIN
int main() {
    using T = Code02_SubtreeOfAnotherTree;
    using N = T::TreeNode;

    // root = [3,4,5,1,2], subRoot = [4,1,2] -> true
    N *t1 = new N(3);
    t1->left = new N(4);
    t1->right = new N(5);
    t1->left->left = new N(1);
    t1->left->right = new N(2);

    N *t2 = new N(4);
    t2->left = new N(1);
    t2->right = new N(2);

    cout << (T::isSubtree(t1, t2) ? "true" : "false") << "\n";  // true
    cout << (T::isSubtree2(t1, t2) ? "true" : "false") << "\n"; // true

    // root = [3,4,5,1,2,null,null,null,null,0], subRoot = [4,1,2] -> false
    t1->left->right->left = new N(0);
    cout << (T::isSubtree(t1, t2) ? "true" : "false") << "\n";  // false
    cout << (T::isSubtree2(t1, t2) ? "true" : "false") << "\n"; // false
    return 0;
}
#endif