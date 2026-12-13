// ============================================================
// 第 047 集【必备】一维差分与等差数列差分  ·  Code01_CorporateFlightBookings
// 题目：航班预订统计
//   有 n 个航班（编号 1~n），bookings[i] = [first, last, seats]
//   表示 first~last 每个航班订了 seats 个座位，返回每个航班的座位总数。
// 题目链接：https://leetcode.cn/problems/corporate-flight-bookings/
// 原文件  ：src/class047/Code01_CorporateFlightBookings.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CorporateFlightBookings.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_CorporateFlightBookings {

    // bookings
    // [1,5,6]
    // [2,9,3]
    // ...
    static vector<int> corpFlightBookings(vector<vector<int>>& bookings, int n) {
        vector<int> cnt(n + 2, 0);
        // 设置差分数组，每一个操作对应两个设置
        for (auto& book : bookings) {
            cnt[book[0]] += book[2];
            cnt[book[1] + 1] -= book[2];
        }
        // 加工前缀和
        for (int i = 1; i < (int)cnt.size(); i++) {
            cnt[i] += cnt[i - 1];
        }
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[i] = cnt[i + 1];
        }
        return ans;
    }

};

// LeetCode 模式没有 main，tests.cpp 直接调用上面的方法