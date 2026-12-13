// ============================================================
// 第 038 集【必备】常见经典递归过程解析  ·  Code05_ReverseStackWithRecursive
// 题目：用递归函数逆序一个栈
//   不准申请额外的容器，只用递归把栈从底到顶颠倒过来。
// 题目链接：（课上例题，无外链）
// 原文件  ：src/class038/Code05_ReverseStackWithRecursive.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_ReverseStackWithRecursive.cpp -o Code05
// ============================================================
// 用递归函数逆序栈
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_ReverseStackWithRecursive {

    static void reverse(stack<int>& st) {
        if (st.empty()) {
            return;
        }
        int num = bottomOut(st);
        reverse(st);
        st.push(num);
    }

    // 栈底元素移除掉，上面的元素盖下来
    // 返回移除掉的栈底元素
    static int bottomOut(stack<int>& st) {
        int ans = st.top();
        st.pop();
        if (st.empty()) {
            return ans;
        } else {
            int last = bottomOut(st);
            st.push(ans);
            return last;
        }
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 的 main：压入 1..5，逆序后从栈顶依次弹出打印
    stack<int> st;
    st.push(1);
    st.push(2);
    st.push(3);
    st.push(4);
    st.push(5);
    Code05_ReverseStackWithRecursive::reverse(st);
    while (!st.empty()) {
        cout << st.top() << '\n';
        st.pop();
    }
    return 0;
}
#endif