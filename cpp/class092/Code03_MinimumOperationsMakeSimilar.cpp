// ============================================================
// 第 092 集【必备】贪心经典题目专题4  ·  Code03_MinimumOperationsMakeSimilar
// 题目：使数组相似的最少操作次数
//   一次操作给一个元素 +2、另一个元素 -2，求把 nums 变成与 target 相似的最少次数。
// 题目链接：https://leetcode.cn/problems/minimum-number-of-operations-to-make-arrays-similar/
// 原文件  ：src/class092/Code03_MinimumOperationsMakeSimilar.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_MinimumOperationsMakeSimilar.cpp -o Code03
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_MinimumOperationsMakeSimilar {

    static long long makeSimilar(vector<int>& nums, vector<int>& target) {
        int n = (int)nums.size();
        int oddSize = split(nums, n);
        split(target, n);
        sort(nums.begin(), nums.begin() + oddSize);
        sort(nums.begin() + oddSize, nums.begin() + n);
        sort(target.begin(), target.begin() + oddSize);
        sort(target.begin() + oddSize, target.begin() + n);
        long long ans = 0;
        for (int i = 0; i < n; i++) {
            ans += llabs((long long) nums[i] - target[i]);
        }
        return ans / 4;
    }

    // 把数组分割成左部分全是奇数，右部分全是偶数
    // 返回左部分的长度
    static int split(vector<int>& arr, int n) {
        int oddSize = 0;
        for (int i = 0; i < n; i++) {
            if ((arr[i] & 1) == 1) {
                swap(arr, i, oddSize++);
            }
        }
        return oddSize;
    }

    static void swap(vector<int>& arr, int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    cin >> n;
    vector<int> nums(n), target(n);
    for (int i = 0; i < n; i++) {
        cin >> nums[i];
    }
    for (int i = 0; i < n; i++) {
        cin >> target[i];
    }
    cout << Code03_MinimumOperationsMakeSimilar::makeSimilar(nums, target) << "\n";
    return 0;
}
#endif