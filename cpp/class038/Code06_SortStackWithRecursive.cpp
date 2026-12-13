// ============================================================
// 第 038 集【必备】常见经典递归过程解析  ·  Code06_SortStackWithRecursive
// 题目：用递归函数排序一个栈
//   栈只提供 push / pop / isEmpty，禁止任何额外容器（数组也不行），
//   递归函数返回值最多是单个整数；排完从栈顶到栈底从小到大。
// 题目链接：（课上例题，无外链）
// 原文件  ：src/class038/Code06_SortStackWithRecursive.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_SortStackWithRecursive.cpp -o Code06
// ------------------------------------------------------------
// 与 Java 的三处必要改名（C++ 里同名的局部变量会把函数名遮蔽掉）：
//   deep() 里的  int deep = deep(stack) + 1;   -> int d = deep(stack) + 1;
//   sort() 里的  int deep = deep(stack);       -> int dep = deep(stack);
//   sort() 里的  int max  = max(stack, deep);  -> int mx  = max(stack, dep);
// 逻辑与原名完全一致，只改了标识符。
// ============================================================
// 用递归函数排序栈
// 栈只提供push、pop、isEmpty三个方法
// 请完成无序栈的排序，要求排完序之后，从栈顶到栈底从小到大
// 只能使用栈提供的push、pop、isEmpty三个方法、以及递归函数
// 除此之外不能使用任何的容器，数组也不行
// 就是排序过程中只能用：
// 1) 栈提供的push、pop、isEmpty三个方法
// 2) 递归函数，并且返回值最多为单个整数
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_SortStackWithRecursive {

    static void sort(stack<int>& st) {
        int dep = deep(st);
        while (dep > 0) {
            int mx = max(st, dep);
            int k = times(st, dep, mx);
            down(st, dep, mx, k);
            dep -= k;
        }
    }

    // 返回栈的深度
    // 不改变栈的数据状况
    static int deep(stack<int>& st) {
        if (st.empty()) {
            return 0;
        }
        int num = st.top();
        st.pop();
        int d = deep(st) + 1;
        st.push(num);
        return d;
    }

    // 从栈当前的顶部开始，往下数deep层
    // 返回这deep层里的最大值
    static int max(stack<int>& st, int deep) {
        if (deep == 0) {
            return INT_MIN;
        }
        int num = st.top();
        st.pop();
        int restMax = max(st, deep - 1);
        int mx = std::max(num, restMax);
        st.push(num);
        return mx;
    }

    // 从栈当前的顶部开始，往下数deep层，已知最大值是max了
    // 返回，max出现了几次，不改变栈的数据状况
    static int times(stack<int>& st, int deep, int max) {
        if (deep == 0) {
            return 0;
        }
        int num = st.top();
        st.pop();
        int restTimes = times(st, deep - 1, max);
        int times = restTimes + (num == max ? 1 : 0);
        st.push(num);
        return times;
    }

    // 从栈当前的顶部开始，往下数deep层，已知最大值是max，出现了k次
    // 请把这k个最大值沉底，剩下的数据状况不变
    static void down(stack<int>& st, int deep, int max, int k) {
        if (deep == 0) {
            for (int i = 0; i < k; i++) {
                st.push(max);
            }
        } else {
            int num = st.top();
            st.pop();
            down(st, deep - 1, max, k);
            if (num != max) {
                st.push(num);
            }
        }
    }

    // 为了测试
    // 生成随机栈
    static stack<int> randomStack(int n, int v) {
        stack<int> ans;
        for (int i = 0; i < n; i++) {
            ans.push((int) (rand() % v));
        }
        return ans;
    }

    // 为了测试
    // 检测栈是不是从顶到底依次有序
    static bool isSorted(stack<int> st) {
        int step = INT_MIN;
        while (!st.empty()) {
            if (step > st.top()) {
                return false;
            }
            step = st.top();
            st.pop();
        }
        return true;
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 的 main：先手工造一个栈排一遍，再随机测 20000 次
    srand(20261211u);
    stack<int> test;
    test.push(1);
    test.push(5);
    test.push(4);
    test.push(5);
    test.push(3);
    test.push(2);
    test.push(3);
    test.push(1);
    test.push(4);
    test.push(2);
    Code06_SortStackWithRecursive::sort(test);
    while (!test.empty()) {
        cout << test.top() << '\n';
        test.pop();
    }

    // 随机测试
    int N = 20;
    int V = 20;
    int testTimes = 20000;
    cout << "测试开始" << '\n';
    for (int i = 0; i < testTimes; i++) {
        int n = (int) (rand() % N);
        stack<int> st = Code06_SortStackWithRecursive::randomStack(n, V);
        Code06_SortStackWithRecursive::sort(st);
        if (!Code06_SortStackWithRecursive::isSorted(st)) {
            cout << "出错了!" << '\n';
            break;
        }
    }
    cout << "测试结束" << '\n';
    return 0;
}
#endif