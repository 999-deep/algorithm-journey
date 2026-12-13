// ============================================================
// 第 015 集【入门】栈的入门题目-最小栈  ·  GetMinStack
// 题目：最小栈（LeetCode 155）
//   设计一个支持 push、pop、top 操作，并能在常数时间内检索到
//   最小元素的栈。push/pop/top/getMin 都要求 O(1)。
// 题目链接：https://leetcode.cn/problems/min-stack/
// 原文件  ：src/class015/GetMinStack.java
// 编译    ：g++ -std=c++17 -O2 -Wall GetMinStack.cpp -o GetMinStack
//
// 提交 LeetCode 时把 MinStack1（或 MinStack2）改名为 MinStack，
// 构造方法改成 MinStack()，其余方法名保持不变。
// 原 java 的 MinStack1 / MinStack2 是 GetMinStack 的内部类，
// 这里保留为 GetMinStack 的内部 struct，类名不变。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最小栈
// 测试链接 : https://leetcode.cn/problems/min-stack/
struct GetMinStack {

    // 提交时把类名、构造方法改成MinStack
    struct MinStack1 {
        vector<int> data;
        vector<int> min;

        MinStack1() {
            data.clear();
            min.clear();
        }

        void push(int val) {
            data.push_back(val);
            if (min.empty() || val <= min.back()) {
                min.push_back(val);
            } else { // !min.isEmpty() && val > min.peek()
                min.push_back(min.back());
            }
        }

        void pop() {
            data.pop_back();
            min.pop_back();
        }

        int top() {
            return data.back();
        }

        int getMin() {
            return min.back();
        }
    };

    // 提交时把类名、构造方法改成MinStack
    struct MinStack2 {
        // leetcode的数据在测试时，同时在栈里的数据不超过这个值
        // 这是几次提交实验出来的，哈哈
        // 如果leetcode补测试数据了，超过这个量导致出错，就调大
        static const int MAXN = 8001;

        int data[MAXN];
        int min[MAXN];
        int size;

        MinStack2() {
            size = 0;
        }

        void push(int val) {
            data[size] = val;
            if (size == 0 || val <= min[size - 1]) {
                min[size] = val;
            } else {
                min[size] = min[size - 1];
            }
            size++;
        }

        void pop() {
            size--;
        }

        int top() {
            return data[size - 1];
        }

        int getMin() {
            return min[size - 1];
        }
    };

};

// 本文件是 LeetCode 设计题，原 java 没有 main。
// 这里补一个最小的交互入口，方便单独编译验证（tests.cpp 会定义 NO_MAIN 跳过）。
// 输入格式：n，随后 n 行操作，push x / pop / top / getMin，按序打印 top 和 getMin 的结果。
#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) return 0;
    GetMinStack::MinStack1 st;
    string op;
    for (int i = 0; i < n; i++) {
        cin >> op;
        if (op == "push") {
            int x;
            cin >> x;
            st.push(x);
        } else if (op == "pop") {
            st.pop();
        } else if (op == "top") {
            cout << st.top() << "\n";
        } else if (op == "getMin") {
            cout << st.getMin() << "\n";
        }
    }
    return 0;
}
#endif

