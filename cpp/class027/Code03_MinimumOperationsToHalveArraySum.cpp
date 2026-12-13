// ============================================================
// 第 027 集【必备】堆结构常见题  ·  Code03_MinimumOperationsToHalveArraySum
// 题目：将数组和减半的最少操作次数
//   每次操作可以选一个数把它减半，问最少几次操作能让数组总和减少一半。
//   贪心：每次都挑当前最大的数减半，大根堆维护。
// 题目链接：https://leetcode.cn/problems/minimum-operations-to-halve-array-sum/
// 原文件  ：src/class027/Code03_MinimumOperationsToHalveArraySum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MinimumOperationsToHalveArraySum.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct Code03_MinimumOperationsToHalveArraySum
//           改成 Solution，并把 halveArray1（或 halveArray2）改名为 halveArray。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MinimumOperationsToHalveArraySum {

    // 提交时把halveArray1改名为halveArray
    static int halveArray1(vector<int>& nums) {
        // 大根堆
        priority_queue<double> heap;
        double sum = 0;
        for (int num : nums) {
            heap.push((double)num);
            sum += num;
        }
        // sum，整体累加和，-> 要减少的目标！
        sum /= 2;
        int ans = 0;
        for (double minus = 0, cur; minus < sum; ans++, minus += cur) {
            cur = heap.top() / 2;
            heap.pop();
            heap.push(cur);
        }
        return ans;
    }

    static const int MAXN = 100001;

    inline static long long heap[MAXN];

    inline static int size = 0;

    // 提交时把halveArray2改名为halveArray
    // 和 halveArray1 是同一个贪心的两个版本：
    //   halveArray1 用 double 大根堆（PriorityQueue<Double>）；
    //   halveArray2 用手写大根堆 + 定点数（每个数左移 20 位），
    //   整数运算避免浮点误差，常数也小得多。
    static int halveArray2(vector<int>& nums) {
        size = (int)nums.size();
        long long sum = 0;
        for (int i = size - 1; i >= 0; i--) {
            heap[i] = (long long)nums[i] << 20;
            sum += heap[i];
            heapify(i);
        }
        sum /= 2;
        int ans = 0;
        for (long long minus = 0; minus < sum; ans++) {
            heap[0] /= 2;
            minus += heap[0];
            heapify(0);
        }
        return ans;
    }

    static void heapify(int i) {
        int l = i * 2 + 1;
        while (l < size) {
            int best = l + 1 < size && heap[l + 1] > heap[l] ? l + 1 : l;
            best = heap[best] > heap[i] ? best : i;
            if (best == i) {
                break;
            }
            swap(best, i);
            i = best;
            l = i * 2 + 1;
        }
    }

    static void swap(int i, int j) {
        long long tmp = heap[i];
        heap[i] = heap[j];
        heap[j] = tmp;
    }
};

#ifndef NO_MAIN
// 本地自测用的输入格式（原题是函数题，没有 main）：
//   n
//   a1 a2 ... an
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n;
    if (!(cin >> n)) return 0;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) cin >> nums[i];
    cout << Code03_MinimumOperationsToHalveArraySum::halveArray2(nums) << '\n';
    return 0;
}
#endif