// ============================================================
// 第 035 集【必备】数据结构设计高频题  ·  Code05_MedianFinder
// 题目：数据流的中位数
//   不断 addNum 加数，随时 findMedian 返回当前所有数的中位数（偶数个取中间两个的平均）。
// 题目链接：https://leetcode.cn/problems/find-median-from-data-stream/
// 原文件  ：src/class035/Code05_MedianFinder.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MedianFinder.cpp -o Code05
// 说明    ：提交 LeetCode 时把内层 MedianFinder 提到顶层，类名保留 MedianFinder（结构题按类名判题）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 快速获得数据流的中位数的结构
struct Code05_MedianFinder {

    struct MedianFinder {

        // 大根堆：存较小的一半
        priority_queue<int> maxHeap;

        // 小根堆：存较大的一半
        priority_queue<int, vector<int>, greater<int>> minHeap;

        MedianFinder() {}

        void addNum(int num) {
            if (maxHeap.empty() || maxHeap.top() >= num) {
                maxHeap.push(num);
            } else {
                minHeap.push(num);
            }
            balance();
        }

        double findMedian() {
            if (maxHeap.size() == minHeap.size()) {
                // 原版是 (double)(maxHeap.peek() + minHeap.peek()) / 2，int 相加可能溢出；
                // C++ 里先转 double 再相加，语义完全一致且不会 UB
                return ((double) maxHeap.top() + (double) minHeap.top()) / 2;
            } else {
                return maxHeap.size() > minHeap.size() ? maxHeap.top() : minHeap.top();
            }
        }

    private:
        void balance() {
            if (std::abs((int) maxHeap.size() - (int) minHeap.size()) == 2) {
                if (maxHeap.size() > minHeap.size()) {
                    minHeap.push(maxHeap.top());
                    maxHeap.pop();
                } else {
                    maxHeap.push(minHeap.top());
                    minHeap.pop();
                }
            }
        }
    };
};
#ifndef NO_MAIN
int main() {
    Code05_MedianFinder::MedianFinder mf;
    mf.addNum(1);
    mf.addNum(2);
    cout << mf.findMedian() << '\n';   // 1.5
    mf.addNum(3);
    cout << mf.findMedian() << '\n';   // 2
    return 0;
}
#endif