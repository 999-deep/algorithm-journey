// ============================================================
// 第 050 集【必备】双指针技巧与相关题目  ·  Code04_BoatsToSavePeople
// 题目：救生艇（Boats to Save People）
//   people[i] 是第 i 个人体重，每艘船载重上限 limit、最多坐两人
//   求载完所有人需要的最少船数
// 题目链接：https://leetcode.cn/problems/boats-to-save-people/
// 原文件  ：src/class050/Code04_BoatsToSavePeople.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_BoatsToSavePeople.cpp -o Code04
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_BoatsToSavePeople {

    // 时间复杂度O(n * logn)，因为有排序，额外空间复杂度O(1)
    // 贪心：排序后最重的人必须走，能让最轻的人陪他就一定陪（不亏），
    //       陪不了就自己走。每一步至少消耗一个人，所以贪心是「每一步都不浪费」。
    // 注意：原 Java 的 Arrays.sort(people) 会原地改数组，这里保持一致用引用。
    static int numRescueBoats(vector<int>& people, int limit) {
        sort(people.begin(), people.end());
        int ans = 0;
        int l = 0;
        int r = (int)people.size() - 1;
        int sum = 0;
        while (l <= r) {
            sum = l == r ? people[l] : people[l] + people[r];
            if (sum > limit) {
                r--;
            } else {
                l++;
                r--;
            }
            ans++;
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    int n, limit;
    if (!(cin >> n >> limit)) return 0;
    vector<int> people(n);
    for (int i = 0; i < n; i++) cin >> people[i];
    cout << Code04_BoatsToSavePeople::numRescueBoats(people, limit) << '\n';
    return 0;
}
#endif