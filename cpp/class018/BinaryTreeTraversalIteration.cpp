// ============================================================
// 第 018 集【入门】二叉树遍历的非递归实现和复杂度分析  ·  BinaryTreeTraversalIteration
// 题目：二叉树先序 / 中序 / 后序遍历的非递归实现
//   不用递归，用栈完成三序遍历；附带 LeetCode 三道题的解法返回值版本。
// 题目链接：https://leetcode.cn/problems/binary-tree-preorder-traversal/
//           https://leetcode.cn/problems/binary-tree-inorder-traversal/
//           https://leetcode.cn/problems/binary-tree-postorder-traversal/
// 原文件  ：src/class018/BinaryTreeTraversalIteration.java
// 编译    ：g++ -std=c++17 -O2 -Wall BinaryTreeTraversalIteration.cpp -o BinaryTreeTraversalIteration
// 说明    ：LeetCode 模式下保留原名类；提交 LeetCode 时把类名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 不用递归，用迭代的方式实现二叉树的三序遍历
struct BinaryTreeTraversalIteration {

    // 原 Java 的 static 内部类 TreeNode
    struct TreeNode {
        int val;
        TreeNode* left;
        TreeNode* right;

        TreeNode(int v) : val(v), left(nullptr), right(nullptr) {}
    };

    // 先序打印所有节点，非递归版
    static void preOrder(TreeNode* head) {
        if (head != nullptr) {
            stack<TreeNode*> st;
            st.push(head);
            while (!st.empty()) {
                head = st.top();
                st.pop();
                cout << head->val << " ";
                if (head->right != nullptr) {
                    st.push(head->right);
                }
                if (head->left != nullptr) {
                    st.push(head->left);
                }
            }
            cout << "\n";
        }
    }

    // 中序打印所有节点，非递归版
    static void inOrder(TreeNode* head) {
        if (head != nullptr) {
            stack<TreeNode*> st;
            while (!st.empty() || head != nullptr) {
                if (head != nullptr) {
                    st.push(head);
                    head = head->left;
                } else {
                    head = st.top();
                    st.pop();
                    cout << head->val << " ";
                    head = head->right;
                }
            }
            cout << "\n";
        }
    }

    // 后序打印所有节点，非递归版
    // 这是用两个栈的方法
    static void posOrderTwoStacks(TreeNode* head) {
        if (head != nullptr) {
            stack<TreeNode*> st;
            stack<TreeNode*> collect;
            st.push(head);
            while (!st.empty()) {
                head = st.top();
                st.pop();
                collect.push(head);
                if (head->left != nullptr) {
                    st.push(head->left);
                }
                if (head->right != nullptr) {
                    st.push(head->right);
                }
            }
            while (!collect.empty()) {
                cout << collect.top()->val << " ";
                collect.pop();
            }
            cout << "\n";
        }
    }

    // 后序打印所有节点，非递归版
    // 这是用一个栈的方法
    static void posOrderOneStack(TreeNode* h) {
        if (h != nullptr) {
            stack<TreeNode*> st;
            st.push(h);
            // 如果始终没有打印过节点，h就一直是头节点
            // 一旦打印过节点，h就变成打印节点
            // 之后h的含义 : 上一次打印的节点
            while (!st.empty()) {
                TreeNode* cur = st.top();
                if (cur->left != nullptr && h != cur->left && h != cur->right) {
                    // 有左树且左树没处理过
                    st.push(cur->left);
                } else if (cur->right != nullptr && h != cur->right) {
                    // 有右树且右树没处理过
                    st.push(cur->right);
                } else {
                    // 左树、右树 没有 或者 都处理过了
                    cout << cur->val << " ";
                    h = st.top();
                    st.pop();
                }
            }
            cout << "\n";
        }
    }

    // 用一个栈完成先序遍历
    // 测试链接 : https://leetcode.cn/problems/binary-tree-preorder-traversal/
    static vector<int> preorderTraversal(TreeNode* head) {
        vector<int> ans;
        if (head != nullptr) {
            stack<TreeNode*> st;
            st.push(head);
            while (!st.empty()) {
                head = st.top();
                st.pop();
                ans.push_back(head->val);
                if (head->right != nullptr) {
                    st.push(head->right);
                }
                if (head->left != nullptr) {
                    st.push(head->left);
                }
            }
        }
        return ans;
    }

    // 用一个栈完成中序遍历
    // 测试链接 : https://leetcode.cn/problems/binary-tree-inorder-traversal/
    static vector<int> inorderTraversal(TreeNode* head) {
        vector<int> ans;
        if (head != nullptr) {
            stack<TreeNode*> st;
            while (!st.empty() || head != nullptr) {
                if (head != nullptr) {
                    st.push(head);
                    head = head->left;
                } else {
                    head = st.top();
                    st.pop();
                    ans.push_back(head->val);
                    head = head->right;
                }
            }
        }
        return ans;
    }

    // 用两个栈完成后序遍历
    // 提交时函数名改为postorderTraversal
    // 测试链接 : https://leetcode.cn/problems/binary-tree-postorder-traversal/
    static vector<int> postorderTraversalTwoStacks(TreeNode* head) {
        vector<int> ans;
        if (head != nullptr) {
            stack<TreeNode*> st;
            stack<TreeNode*> collect;
            st.push(head);
            while (!st.empty()) {
                head = st.top();
                st.pop();
                collect.push(head);
                if (head->left != nullptr) {
                    st.push(head->left);
                }
                if (head->right != nullptr) {
                    st.push(head->right);
                }
            }
            while (!collect.empty()) {
                ans.push_back(collect.top()->val);
                collect.pop();
            }
        }
        return ans;
    }

    // 用一个栈完成后序遍历
    // 提交时函数名改为postorderTraversal
    // 测试链接 : https://leetcode.cn/problems/binary-tree-postorder-traversal/
    static vector<int> postorderTraversalOneStack(TreeNode* h) {
        vector<int> ans;
        if (h != nullptr) {
            stack<TreeNode*> st;
            st.push(h);
            while (!st.empty()) {
                TreeNode* cur = st.top();
                if (cur->left != nullptr && h != cur->left && h != cur->right) {
                    st.push(cur->left);
                } else if (cur->right != nullptr && h != cur->right) {
                    st.push(cur->right);
                } else {
                    ans.push_back(cur->val);
                    h = st.top();
                    st.pop();
                }
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    using BT = BinaryTreeTraversalIteration;
    BT::TreeNode* head = new BT::TreeNode(1);
    head->left = new BT::TreeNode(2);
    head->right = new BT::TreeNode(3);
    head->left->left = new BT::TreeNode(4);
    head->left->right = new BT::TreeNode(5);
    head->right->left = new BT::TreeNode(6);
    head->right->right = new BT::TreeNode(7);
    BT::preOrder(head);
    cout << "先序遍历非递归版\n";
    BT::inOrder(head);
    cout << "中序遍历非递归版\n";
    BT::posOrderTwoStacks(head);
    cout << "后序遍历非递归版 - 2个栈实现\n";
    BT::posOrderOneStack(head);
    cout << "后序遍历非递归版 - 1个栈实现\n";
    return 0;
}
#endif