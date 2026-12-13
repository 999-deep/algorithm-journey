// ============================================================
// 第 053 集【必备】单调栈-下  ·  Code03_BigFishEatSmallFish
// 题目：大鱼吃小鱼 / 使数组变成非递减的最少轮数
//   每个值代表一条鱼的体重，每一轮每条鱼都会吃掉右边离自己最近且比自己小的鱼，
//   每条鱼向右只吃一条；同一轮里同一条小鱼可能被多条大鱼同时吃。
//   问多少轮之后鱼的数量固定。
// 题目链接：https://www.nowcoder.com/practice/77199defc4b74b24b8ebf6244e1793de
//          https://leetcode.cn/problems/steps-to-make-array-non-decreasing/
// 原文件  ：src/class053/Code03_BigFishEatSmallFish.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_BigFishEatSmallFish.cpp -o Code03
// 提交牛客/洛谷时把结构体名改成 Main；提交 LeetCode 时用文件里第二份
// totalSteps 版本（把结构体名改成 Solution 即可）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_BigFishEatSmallFish {

    static const int MAXN = 100001;

    inline static int arr[MAXN];
    inline static int n = 0;

    inline static int stack[MAXN][2];
    inline static int r = 0;

    // arr[0...n-1]鱼的体重
    // stack[...]随便用
    static int turns() {
        r = 0;
        int ans = 0;
        for (int i = n - 1, curTurns; i >= 0; i--) {
            // i号鱼，arr[i]
            // 0轮是初始
            curTurns = 0;
            while (r > 0 && stack[r - 1][0] < arr[i]) {
                curTurns = max(curTurns + 1, stack[--r][1]);
            }
            stack[r][0] = arr[i];
            stack[r++][1] = curTurns;
            ans = max(ans, curTurns);
        }
        return ans;
    }

    // 也找到了leetcode测试链接
    // 测试链接 : https://leetcode.cn/problems/steps-to-make-array-non-decreasing/
    // 提交如下代码，可以直接通过
    static const int MAXM = 100001;

    inline static int s[MAXM][2];
    inline static int size_ = 0;

    static int totalSteps(vector<int>& arr) {
        size_ = 0;
        int ans = 0;
        int m = (int)arr.size();
        for (int i = m - 1, curTurns; i >= 0; i--) {
            curTurns = 0;
            while (size_ > 0 && s[size_ - 1][0] < arr[i]) {
                curTurns = max(curTurns + 1, s[--size_][1]);
            }
            s[size_][0] = arr[i];
            s[size_++][1] = curTurns;
            ans = max(ans, curTurns);
        }
        return ans;
    }
};

#ifndef NO_MAIN
// 原 Java main 的输入输出逻辑：反复读 n 和 n 个数，直到 EOF
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code03_BigFishEatSmallFish::n) {
        for (int i = 0; i < Code03_BigFishEatSmallFish::n; i++) {
            cin >> Code03_BigFishEatSmallFish::arr[i];
        }
        cout << Code03_BigFishEatSmallFish::turns() << '\n';
    }
    return 0;
}
#endif