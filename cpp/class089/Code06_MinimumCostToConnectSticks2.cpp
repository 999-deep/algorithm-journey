// ============================================================
// 第 089 集【必备】贪心经典题目专题1  ·  Code06_MinimumCostToConnectSticks2
// 题目：合并果子 / 连接棒材的最低费用（洛谷 P1090）
//   每次支付 x+y 把两根长度 x、y 的棍子连成一根，直到只剩一根，
//   求最小总费用；多组输入。
// 题目链接：https://www.luogu.com.cn/problem/P1090
// 原文件  ：src/class089/Code06_MinimumCostToConnectSticks2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_MinimumCostToConnectSticks2.cpp -o Code06_2
// ============================================================
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过
//
// 【C++ 移植】原版堆数组、cur、sum 全是 int。P1090 的 n<=10000、
// ai<=20000，最坏答案约 2.66e9，已经超过 int 上限 2147483647，
// Java 的 int 会静默回绕、C++ 的有符号溢出是未定义行为。
// 所以这里把堆、nums、sum、cur、minCost 的返回类型全部改成 long long。
// 原版有溢出问题，这里改掉，原因见上。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_MinimumCostToConnectSticks2 {

    static const int MAXN = 10001;

    inline static long long nums[MAXN];

    inline static int n;

    static long long minCost() {
        size = 0;
        for (int i = 0; i < n; i++) {
            add(nums[i]);
        }
        long long sum = 0;
        long long cur = 0;
        while (size > 1) {
            cur = pop() + pop();
            sum += cur;
            add(cur);
        }
        return sum;
    }

    // 手写小根堆
    inline static long long heap[MAXN];

    // 堆的大小
    inline static int size;

    static void add(long long x) {
        heap[size] = x;
        int i = size++;
        while (heap[i] < heap[(i - 1) / 2]) {
            swap(i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    static long long pop() {
        long long ans = heap[0];
        swap(0, --size);
        int i = 0, l = 1, best;
        while (l < size) {
            best = l + 1 < size && heap[l + 1] < heap[l] ? l + 1 : l;
            best = heap[best] < heap[i] ? best : i;
            if (best == i) {
                break;
            }
            swap(i, best);
            i = best;
            l = i * 2 + 1;
        }
        return ans;
    }

    static void swap(int i, int j) {
        long long tmp = heap[i];
        heap[i] = heap[j];
        heap[j] = tmp;
    }
};

#ifndef NO_MAIN
int main() {
    // 原版是 StreamTokenizer 读多组到 EOF，这里用 cin 的等价写法
    while (cin >> Code06_MinimumCostToConnectSticks2::n) {
        for (int i = 0; i < Code06_MinimumCostToConnectSticks2::n; i++) {
            cin >> Code06_MinimumCostToConnectSticks2::nums[i];
        }
        cout << Code06_MinimumCostToConnectSticks2::minCost() << "\n";
    }
    return 0;
}
#endif