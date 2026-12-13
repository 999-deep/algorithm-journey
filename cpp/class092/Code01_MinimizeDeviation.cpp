// ============================================================
// 第 092 集【必备】贪心经典题目专题4  ·  Code01_MinimizeDeviation
// 题目：数组的最小偏移量
//   可以任意次把偶数除以 2、把奇数乘以 2，求操作后数组最大值与最小值之差的最小值。
// 题目链接：https://leetcode.cn/problems/minimize-deviation-in-array/
// 原文件  ：src/class092/Code01_MinimizeDeviation.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MinimizeDeviation.cpp -o Code01
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_MinimizeDeviation {

    static int minimumDeviation(vector<int>& nums) {
        // 有序表可以查询最大值、最小值
        set<int> s;
        for (int num : nums) {
            if (num % 2 == 0) {
                s.insert(num);
            } else {
                s.insert(num * 2);
            }
        }
        int ans = *s.rbegin() - *s.begin();
        while (ans > 0 && *s.rbegin() % 2 == 0) {
            int mx = *s.rbegin();
            s.erase(mx);
            s.insert(mx / 2);
            ans = min(ans, *s.rbegin() - *s.begin());
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    cin >> n;
    vector<int> nums(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    cout << Code01_MinimizeDeviation::minimumDeviation(nums) << "\n";
    return 0;
}
#endif