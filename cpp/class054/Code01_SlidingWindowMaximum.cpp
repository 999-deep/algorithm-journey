// ============================================================
// 第 054 集【必备】单调队列-上  ·  Code01_SlidingWindowMaximum
// 题目：滑动窗口最大值（单调队列经典用法模版）
//   整数数组 nums、窗口大小 k，窗口每次右移一位，返回每个窗口里的最大值。
// 题目链接：https://leetcode.cn/problems/sliding-window-maximum/
// 原文件  ：src/class054/Code01_SlidingWindowMaximum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SlidingWindowMaximum.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
//           下面 main 只是本地自测（读 n k 与数组，输出每个窗口最大值），
//           原 java 没有 main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_SlidingWindowMaximum {

    static const int MAXN = 100001;

    inline static int deque[MAXN];

    inline static int h, t;

    // 返回值原来也是 int[]，这里用 vector<int>
    static vector<int> maxSlidingWindow(const vector<int>& arr, int k) {
        h = t = 0;
        int n = (int)arr.size();
        // 先形成长度为k-1的窗口
        for (int i = 0; i < k - 1; i++) {
            // 大 -> 小
            while (h < t && arr[deque[t - 1]] <= arr[i]) {
                t--;
            }
            deque[t++] = i;
        }
        int m = n - k + 1;
        vector<int> ans(m);
        // 当前窗口k-1长度
        for (int l = 0, r = k - 1; l < m; l++, r++) {
            // 少一个，要让r位置的数进来
            while (h < t && arr[deque[t - 1]] <= arr[r]) {
                t--;
            }
            deque[t++] = r;
            // 收集答案
            ans[l] = arr[deque[h]];
            // l位置的数出去
            if (deque[h] == l) {
                h++;
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_SlidingWindowMaximum;
    int n, k;
    // 本地自测：n k，然后 n 个数
    while (cin >> n >> k) {
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }
        vector<int> ans = C::maxSlidingWindow(a, k);
        for (int i = 0; i < (int)ans.size(); i++) {
            cout << (i ? " " : "") << ans[i];
        }
        cout << '\n';
    }
    return 0;
}
#endif