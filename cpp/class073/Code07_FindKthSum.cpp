// ============================================================
// 第 073 集【必备】背包dp-01背包、有依赖的背包  ·  Code07_FindKthSum
// 题目：找出数组的第 K 大和（LeetCode 2386）
//   可以选择数组的任何子序列并求和，求第 k 大的子序列和（允许重复），
//   空子序列的和视作 0，数组中的值可正、可负、可 0。
// 题目链接：https://leetcode.cn/problems/find-the-k-sum-of-an-array/description/
// 原文件  ：src/class073/Code07_FindKthSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_FindKthSum.cpp -o Code07
// 说明    ：LeetCode 模式。原 Java 是外部类 Code07_FindKthSum 里再套一个 class Solution，
//           这里把 kSum 直接做成 Code07_FindKthSum 的静态方法，提交时把类名改成 Solution 即可。
//
// 转化逻辑如下 :
// 1，先把所有正数加起来，得到sum，这是nums第1大子序列和
// 2，nums第2大子序列和，要么sum中去掉一个最小的正数，要么sum + (选剩下的非正数字，拼出最大的累加和)
// 3，nums第2大子序列和 = (sum - 最小的正数) 或者 (sum - 选剩下的非正数字，拼出最小的绝对值)
// 4，原始数组记为nums，把每个数转成绝对值的数组记为a
// 5，nums第1大子序列和 = sum = sum - 0，其中0表示数组a取空集的累加和，认为是a的第1小子序列和
// 6，nums第1大子序列和 = sum - a的第1小子序列和
// 7，nums第2大子序列和 = sum - a的第2小子序列和
// 8，nums第k大子序列和 = sum - a的第k小子序列和
// 9，求a的第k小子序列和即可，注意，a的第1小子序列和，是空集的情况
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code07_FindKthSum {

    struct Node {
        int idx;
        long long val;
        Node(int i, long long v) : idx(i), val(v) {}
    };

    // 小根堆：先按 val 升序，val 相同再按 idx 升序
    struct NodeCmp {
        bool operator()(const Node& o1, const Node& o2) const {
            if (o1.val != o2.val) {
                return o1.val > o2.val;
            } else {
                return o1.idx > o2.idx;
            }
        }
    };

    static long long kSum(vector<int>& nums, int k) {
        int n = (int)nums.size();
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            if (nums[i] > 0) {
                sum += nums[i];
            } else {
                nums[i] = -nums[i];
            }
        }
        sort(nums.begin(), nums.end());
        priority_queue<Node, vector<Node>, NodeCmp> heap;
        // 空集，下标为-1，累加和为0，这是a的第1小子序列和
        heap.push(Node(-1, 0LL));
        // 弹出前k-1小
        for (int i = 1; i < k; i++) {
            Node cur = heap.top();
            heap.pop();
            int idx = cur.idx;
            long long val = cur.val;
            if (idx + 1 < n) {
                heap.push(Node(idx + 1, val + nums[idx + 1]));
                if (idx >= 0) {
                    heap.push(Node(idx + 1, val - nums[idx] + nums[idx + 1]));
                }
            }
        }
        // sum - a的第k小子序列和
        long long kth = heap.top().val;
        heap.pop();
        return sum - kth;
    }
};

#ifndef NO_MAIN
// 原 Java 是 LeetCode 模式，没有 main。这里补一个最小自测入口。
int main() {
    vector<int> nums = {2, 4, -2};
    cout << Code07_FindKthSum::kSum(nums, 5) << '\n';
    return 0;
}
#endif