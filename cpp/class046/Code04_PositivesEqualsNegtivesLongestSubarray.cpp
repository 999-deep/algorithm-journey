// ============================================================
// 第 046 集【必备】构建前缀信息的技巧-解决子数组相关问题  ·  Code04_PositivesEqualsNegtivesLongestSubarray
// 题目：返回无序数组中正数和负数个数相等的最长子数组长度
//   元素可正、可负、可 0；求正数个数 == 负数个数的最长子数组。
// 题目链接：https://www.nowcoder.com/practice/545544c060804eceaed0bb84fcd992fb
// 原文件  ：src/class046/Code04_PositivesEqualsNegtivesLongestSubarray.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_PositivesEqualsNegtivesLongestSubarray.cpp -o Code04
// 说明    ：ACM 模式，提交时把结构体名改成 Main 即可通过。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 返回无序数组中正数和负数个数相等的最长子数组长度
// 给定一个无序数组arr，其中元素可正、可负、可0
// 求arr所有子数组中正数与负数个数相等的最长子数组的长度
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code04_PositivesEqualsNegtivesLongestSubarray {

    static const int MAXN = 100001;

    inline static int arr[MAXN];

    inline static int n;

    inline static unordered_map<int, int> map;

    static int compute() {
        map.clear();
        map[0] = -1;
        int ans = 0;
        for (int i = 0, sum = 0; i < n; i++) {
            sum += arr[i];
            auto it = map.find(sum);
            if (it != map.end()) {
                ans = max(ans, i - it->second);
            } else {
                map[sum] = i;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
// 原 java 的 main：读 n，再读 n 个数，读的时候就地转成 1 / -1 / 0
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code04_PositivesEqualsNegtivesLongestSubarray::n) {
        for (int i = 0, num; i < Code04_PositivesEqualsNegtivesLongestSubarray::n; i++) {
            cin >> num;
            // 正数记 1，负数记 -1，0 记 0：这样「正数个数 == 负数个数」就等价于「区间和为 0」
            Code04_PositivesEqualsNegtivesLongestSubarray::arr[i] =
                num != 0 ? (num > 0 ? 1 : -1) : 0;
        }
        cout << Code04_PositivesEqualsNegtivesLongestSubarray::compute() << '\n';
    }
    return 0;
}
#endif