// ============================================================
// 第 092 集【必备】贪心经典题目专题4  ·  Code02_RabbitsInForest
// 题目：森林中的兔子
//   每只兔子回答「还有多少只兔子与它同色」，求森林中最少兔子数。
// 题目链接：https://leetcode.cn/problems/rabbits-in-forest/
// 原文件  ：src/class092/Code02_RabbitsInForest.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_RabbitsInForest.cpp -o Code02
// 提交 LeetCode 时把类名改成 Solution
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_RabbitsInForest {

    static int numRabbits(vector<int>& arr) {
        // a / b 向上取整 -> (a + b - 1) / b
        sort(arr.begin(), arr.end());
        int n = (int)arr.size();
        int ans = 0;
        for (int i = 0, j = 1, x; i < n; j++) {
            x = arr[i];
            while (j < n && x == arr[j]) {
                j++;
            }
            // i...j-1 都是同一种答案，当前组有j-i个回答
            ans += (j - i + x) / (x + 1) * (x + 1);
            i = j;
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    cin >> n;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }
    cout << Code02_RabbitsInForest::numRabbits(arr) << "\n";
    return 0;
}
#endif