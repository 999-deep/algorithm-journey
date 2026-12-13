// ============================================================
// 第 050 集【必备】双指针技巧与相关题目  ·  Code06_Heaters
// 题目：供暖器（Heaters）
//   houses 和 heaters 都是一维坐标，所有供暖器半径相同
//   求能把所有房屋都覆盖的最小加热半径
// 题目链接：https://leetcode.cn/problems/heaters/
// 原文件  ：src/class050/Code06_Heaters.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_Heaters.cpp -o Code06
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_Heaters {

    // 时间复杂度O(n * logn)，因为有排序，额外空间复杂度O(1)
    // 两个数组都排序后，房屋和供暖器各自单调向右走，
    // 每栋房屋只在「当前供暖器」和「下一个供暖器」之间做一次二选一，所以 j 不回退。
    static int findRadius(vector<int>& houses, vector<int>& heaters) {
        sort(houses.begin(), houses.end());
        sort(heaters.begin(), heaters.end());
        int ans = 0;
        for (int i = 0, j = 0; i < (int)houses.size(); i++) {
            // i号房屋
            // j号供暖器
            while (!best(houses, heaters, i, j)) {
                j++;
            }
            ans = max(ans, abs(heaters[j] - houses[i]));
        }
        return ans;
    }

    // 这个函数含义：
    // 当前的地点houses[i]由heaters[j]来供暖是最优的吗？
    // 当前的地点houses[i]由heaters[j]来供暖，产生的半径是a
    // 当前的地点houses[i]由heaters[j + 1]来供暖，产生的半径是b
    // 如果a < b, 说明是最优，供暖不应该跳下一个位置
    // 如果a >= b, 说明不是最优，应该跳下一个位置
    static bool best(vector<int>& houses, vector<int>& heaters, int i, int j) {
        return j == (int)heaters.size() - 1
                ||
               abs(heaters[j] - houses[i]) < abs(heaters[j + 1] - houses[i]);
    }

};

#ifndef NO_MAIN
int main() {
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<int> houses(n), heaters(m);
    for (int i = 0; i < n; i++) cin >> houses[i];
    for (int i = 0; i < m; i++) cin >> heaters[i];
    cout << Code06_Heaters::findRadius(houses, heaters) << '\n';
    return 0;
}
#endif