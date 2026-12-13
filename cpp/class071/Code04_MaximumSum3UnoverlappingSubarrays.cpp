// ============================================================
// 第 071 集【必备】子数组最大累加和问题与扩展-下  ·  Code04_MaximumSum3UnoverlappingSubarrays
// 题目：三个无重叠子数组的最大和
//   给你一个整数数组 nums 和一个整数 k，找出三个长度为 k、互不重叠、
//   且全部数字和最大的子数组，返回这三个子数组的起始下标；
//   如果有多个结果，返回字典序最小的一个。
// 题目链接：https://leetcode.cn/problems/maximum-sum-of-3-non-overlapping-subarrays/
// 原文件  ：src/class071/Code04_MaximumSum3UnoverlappingSubarrays.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MaximumSum3UnoverlappingSubarrays.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution（返回 vector<int>）。
//           原 java 没有 main，文件末尾的 main 只是本地自测。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_MaximumSum3UnoverlappingSubarrays {

    static vector<int> maxSumOfThreeSubarrays(const vector<int>& nums, int k) {
        int n = (int)nums.size();
        // sums[i] : 以i开头并且长度为k的子数组的累加和
        vector<int> sums(n, 0);
        for (int l = 0, r = 0, sum = 0; r < n; r++) {
            // l....r
            sum += nums[r];
            if (r - l + 1 == k) {
                sums[l] = sum;
                sum -= nums[l];
                l++;
            }
        }
        // prefix[i] :
        // 0~i范围上所有长度为k的子数组中，拥有最大累加和的子数组，是以什么位置开头的
        vector<int> prefix(n, 0);
        for (int l = 1, r = k; r < n; l++, r++) {
            if (sums[l] > sums[prefix[r - 1]]) {
                // 注意>，为了同样最大累加和的情况下，最小的字典序
                prefix[r] = l;
            } else {
                prefix[r] = prefix[r - 1];
            }
        }
        // suffix[i] :
        // i~n-1范围上所有长度为k的子数组中，拥有最大累加和的子数组，是以什么位置开头的
        vector<int> suffix(n, 0);
        suffix[n - k] = n - k;
        for (int l = n - k - 1; l >= 0; l--) {
            if (sums[l] >= sums[suffix[l + 1]]) {
                // 注意>=，为了同样最大累加和的情况下，最小的字典序
                suffix[l] = l;
            } else {
                suffix[l] = suffix[l + 1];
            }
        }
        int a = 0, b = 0, c = 0, mx = 0;
        // 0...i-1    i...j    j+1...n-1
        //   左     中(长度为k)     右
        for (int p, s, i = k, j = 2 * k - 1, sum; j < n - k; i++, j++) {
            // 0.....i-1   i.....j  j+1.....n-1
            // 最好开头p      i开头     最好开头s
            p = prefix[i - 1];
            s = suffix[j + 1];
            sum = sums[p] + sums[i] + sums[s];
            if (sum > mx) {
                // 注意>，为了同样最大累加和的情况下，最小的字典序
                mx = sum;
                a = p;
                b = i;
                c = s;
            }
        }
        return vector<int>{a, b, c};
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, k;
    while (cin >> n >> k) {
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }
        vector<int> ans = Code04_MaximumSum3UnoverlappingSubarrays::maxSumOfThreeSubarrays(a, k);
        cout << ans[0] << " " << ans[1] << " " << ans[2] << '\n';
    }
    return 0;
}
#endif