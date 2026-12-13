// ============================================================
// 第 036 集【必备】二叉树高频题目-上-不含树型dp  ·  Code06_LevelorderSerializeAndDeserialize
// 题目：二叉树按层序列化和反序列化（LeetCode 297，另一种写法）
//   序列化：根先入串，然后 bfs，每个节点无论孩子是否为空都写两个位置（空写 "#"）。
//   反序列化：同样按 bfs 顺序，每弹出一个节点就消费两个 token 当它的左右孩子。
// 题目链接：https://leetcode.cn/problems/serialize-and-deserialize-binary-tree/
// 原文件  ：src/class036/Code06_LevelorderSerializeAndDeserialize.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_LevelorderSerializeAndDeserialize.cpp -o Code06
// 提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_LevelorderSerializeAndDeserialize {

    // 不提交这个类
    struct TreeNode {
        int val;
        TreeNode *left;
        TreeNode *right;

        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 提交这个类
    // 按层序列化
    struct Codec {

        string serialize(TreeNode *root) {
            string builder;
            if (root != nullptr) {
                builder.append(to_string(root->val) + ",");
                // 修改了课上代码，改用自带的队列结构
                queue<TreeNode *> que;
                que.push(root);
                while (!que.empty()) {
                    root = que.front();
                    que.pop();
                    if (root->left != nullptr) {
                        builder.append(to_string(root->left->val) + ",");
                        que.push(root->left);
                    } else {
                        builder.append("#,");
                    }
                    if (root->right != nullptr) {
                        builder.append(to_string(root->right->val) + ",");
                        que.push(root->right);
                    } else {
                        builder.append("#,");
                    }
                }
            }
            return builder;
        }

        TreeNode *deserialize(string data) {
            if (data == "") {
                return nullptr;
            }
            vector<string> nodes = split(data);
            int index = 0;
            TreeNode *root = generate(nodes[index++]);
            // 修改了课上代码，改用自带的队列结构
            queue<TreeNode *> que;
            que.push(root);
            while (!que.empty()) {
                TreeNode *cur = que.front();
                que.pop();
                cur->left = generate(nodes[index++]);
                cur->right = generate(nodes[index++]);
                if (cur->left != nullptr) {
                    que.push(cur->left);
                }
                if (cur->right != nullptr) {
                    que.push(cur->right);
                }
            }
            return root;
        }

    private:
        // Java 的 split(",") 末尾空串会被丢掉，这里按同样语义切分
        vector<string> split(const string &data) {
            vector<string> res;
            string token;
            for (char c : data) {
                if (c == ',') {
                    if (!token.empty()) {
                        res.push_back(token);
                        token.clear();
                    }
                } else {
                    token.push_back(c);
                }
            }
            if (!token.empty()) {
                res.push_back(token);
            }
            return res;
        }

        TreeNode *generate(string val) {
            return val == "#" ? nullptr : new TreeNode(stoi(val));
        }
    };
};

#ifndef NO_MAIN
int main() {
    using Tree = Code06_LevelorderSerializeAndDeserialize;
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