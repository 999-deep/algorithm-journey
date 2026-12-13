// ============================================================
// 第 093 集【必备】贪心经典题目专题5  ·  Code05_SuperWashingMachines
// 题目：超级洗衣机（Super Washing Machines）
//   n 台洗衣机排成一排，每步可选任意 m 台（1 <= m <= n），同时
//   把每台的一件衣服送到相邻的一台。求让所有洗衣机衣服数相等
//   的最少步数，做不到返回 -1。
// 题目链接：https://leetcode.cn/problems/super-washing-machines/
// 原文件  ：src/class093/Code05_SuperWashingMachines.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_SuperWashingMachines.cpp -o Code05
// ============================================================
// 【提交格式】LeetCode 提交时把类名 Code05_SuperWashingMachines 改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_SuperWashingMachines {

    static int findMinMoves(vector<int>& arr) {
        int n = arr.size();
        int sum = 0;
        for (int i = 0; i < n; i++) {
            sum += arr[i];
        }
        if (sum % n != 0) {
            return -1;
        }
        int avg = sum / n; // 每台洗衣机最终要求的衣服数量一定是平均值
        int leftSum = 0; // 左侧累加和
        int leftNeed = 0; // 左边还需要多少件衣服
        int rightNeed = 0;// 右边还需要多少件衣服
        int bottleNeck = 0;// 每一步的瓶颈
        int ans = 0;
        for (int i = 0; i < n; leftSum += arr[i], i++) {
            leftNeed = i * avg - leftSum;
            rightNeed = (n - i - 1) * avg - (sum - leftSum - arr[i]);
            if (leftNeed > 0 && rightNeed > 0) {
                bottleNeck = leftNeed + rightNeed;
            } else {
                bottleNeck = max(abs(leftNeed), abs(rightNeed));
            }
            ans = max(ans, bottleNeck);
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        vector<int> arr(n);
        for (int i = 0; i < n; i++) {
            cin >> arr[i];
        }
        cout << Code05_SuperWashingMachines::findMinMoves(arr) << "\n";
    }
    return 0;
}
#endif