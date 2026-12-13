// ============================================================
// 第 054 集【必备】单调队列-上  ·  Code02_LongestSubarrayAbsoluteLimit
// 题目：绝对差不超过限制的最长连续子数组
//   任意两元素绝对差 <= limit 的最长连续子数组长度，不存在返回 0。
// 题目链接：https://leetcode.cn/problems/longest-continuous-subarray-with-absolute-diff-less-than-or-equal-to-limit/
// 原文件  ：src/class054/Code02_LongestSubarrayAbsoluteLimit.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LongestSubarrayAbsoluteLimit.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把结构体名改成 Solution。
//           下面 main 只是本地自测（读 n limit 与数组，输出长度），原 java 没有 main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_LongestSubarrayAbsoluteLimit {

    static const int MAXN = 100001;

    // 窗口内最大值的更新结构（单调队列）
    inline static int maxDeque[MAXN];

    // 窗口内最小值的更新结构（单调队列）
    inline static int minDeque[MAXN];

    inline static int maxh, maxt, minh, mint;

    // 原 java 是 static int[] arr，这里指向调用方传进来的数组
    inline static const int* arr = nullptr;

    static int longestSubarray(const vector<int>& nums, int limit) {
        maxh = maxt = minh = mint = 0;
        arr = nums.data();
        int n = (int)nums.size();
        int ans = 0;
        for (int l = 0, r = 0; l < n; l++) {
            // [l,r)，r永远是没有进入窗口的、下一个数所在的位置
            while (r < n && ok(limit, nums[r])) {
                push(r++);
            }
            // 从while出来的时候，[l,r)是l开头的子数组能向右延伸的最大范围
            ans = max(ans, r - l);
            pop(l);
        }
        return ans;
    }

    // 判断如果加入数字number，窗口最大值 - 窗口最小值是否依然 <= limit
    // 依然 <= limit，返回true
    // 不再 <= limit，返回false
    static bool ok(int limit, int number) {
        // max : 如果number进来，新窗口的最大值
        // 注意：局部变量叫 max / min 会遮住 std::max / std::min，所以这里必须写全 std::
        int max = maxh < maxt ? std::max(arr[maxDeque[maxh]], number) : number;
        // min : 如果number进来，新窗口的最小值
        int min = minh < mint ? std::min(arr[minDeque[minh]], number) : number;
        return max - min <= limit;
    }

    // r位置的数字进入窗口，修改窗口内最大值的更新结构、修改窗口内最小值的更新结构
    static void push(int r) {
        while (maxh < maxt && arr[maxDeque[maxt - 1]] <= arr[r]) {
            maxt--;
        }
        maxDeque[maxt++] = r;
        while (minh < mint && arr[minDeque[mint - 1]] >= arr[r]) {
            mint--;
        }
        minDeque[mint++] = r;
    }

    // 窗口要吐出l位置的数了！检查过期！
    static void pop(int l) {
        if (maxh < maxt && maxDeque[maxh] == l) {
            maxh++;
        }
        if (minh < mint && minDeque[minh] == l) {
            minh++;
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code02_LongestSubarrayAbsoluteLimit;
    int n, limit;
    // 本地自测：n limit，然后 n 个数
    while (cin >> n >> limit) {
        vector<int> a(n);
        for (int i = 0; i < n; i++) {
            cin >> a[i];
        }
        cout << C::longestSubarray(a, limit) << '\n';
    }
    return 0;
}
#endif