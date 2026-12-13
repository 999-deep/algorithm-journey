// ============================================================
// 第 036 集【必备】二叉树高频题目-上-不含树型dp  ·  Code05_PreorderSerializeAndDeserialize
// 题目：二叉树先序序列化和反序列化（LeetCode 297）
//   空节点写成 "#"，节点值后都跟一个逗号；反序列化按先序递归消费这个序列。
// 题目链接：https://leetcode.cn/problems/serialize-and-deserialize-binary-tree/
// 原文件  ：src/class036/Code05_PreorderSerializeAndDeserialize.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_PreorderSerializeAndDeserialize.cpp -o Code05
// 提交 LeetCode 时把类名改成 Solution（Codec 那层原样保留）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_PreorderSerializeAndDeserialize {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;

        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 二叉树可以通过先序、后序或者按层遍历的方式序列化和反序列化
    // 但是，二叉树无法通过中序遍历的方式实现序列化和反序列化
    // 因为不同的两棵树，可能得到同样的中序序列，即便补了空位置也可能一样。
    // 比如如下两棵树
    /*         __2
             /
            1
             和
             1__
                \
                 2
    */
    // 补足空位置的中序遍历结果都是{ null, 1, null, 2, null}
    // 提交这个类
    struct Codec {

        string serialize(TreeNode *root) {
            string builder;
            f(root, builder);
            return builder;
        }

        void f(TreeNode *root, string &builder) {
            if (root == nullptr) {
                builder.append("#,");
            } else {
                builder.append(to_string(root->val) + ",");
                f(root->left, builder);
                f(root->right, builder);
            }
        }

        // leetcode增加了本题的限制
        // 不允许使用外部变量传递信息
        // 所以改用自带的队列结构
        // 消费队列中的字符串
        TreeNode *deserialize(string data) {
            queue<string> vals;
            // Java 的 split(",") 会丢掉末尾的空串，这里同样只收非空 token
            string token;
            for (char c : data) {
                if (c == ',') {
                    if (!token.empty()) {
                        vals.push(token);
                        token.clear();
                    }
                } else {
                    token.push_back(c);
                }
            }
            if (!token.empty()) {
                vals.push(token);
            }
            return g(vals);
        }

        TreeNode *g(queue<string> &vals) {
            string cur = vals.front();
            vals.pop();
            if (cur == "#") {
                return nullptr;
            } else {
                TreeNode *head = new TreeNode(stoi(cur));
                head->left = g(vals);
                head->right = g(vals);
                return head;
            }
        }
    };
};

#ifndef NO_MAIN
int main() {
    using Tree = Code05_PreorderSerializeAndDeserialize;
    Tree::TreeNode *head = new Tree::TreeNode(1);
    head->left = new Tree::TreeNode(2);
    head->right = new Tree::TreeNode(3);
    head->right->left = new Tree::TreeNode(4);
    head->right->right = new Tree::TreeNode(5);

    Tree::Codec codec;
    string s = codec.serialize(head);
    cout << s << "\n";
    Tree::TreeNode *back = codec.deserialize(s);
    cout << codec.serialize(back) << "\n";
    return 0;
}
#endif