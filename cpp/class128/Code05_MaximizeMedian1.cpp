// ============================================================
// 第 128 集【扩展】动态规划优化专题2-优化尝试和状态设计-下  ·  Code05_MaximizeMedian1
// 题目：相邻必选的子序列最大中位数
//   合法子序列：原数组中任意相邻的两个数，至少有一个被挑中。
//   求所有合法子序列的最大中位数（上中位数）。
//   [1,2,3,4] 的上中位数是 2，[1,2,3,4,5] 的上中位数是 3。
// 题目链接：无（来自真实大厂笔试，对数器验证；在线测试见 Code05_MaximizeMedian2）
// 原文件  ：src/class128/Code05_MaximizeMedian1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MaximizeMedian1.cpp -o Code05_MaximizeMedian1
// 说明    ：二分答案 + 线性 dp 的 check；main 是原 java 的随机对数器。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_MaximizeMedian1 {

    // 正式方法
    // 时间复杂度O(n * log n)
    static int maximizeMedian(vector<int>& arr) {
        int n = (int)arr.size();
        vector<int> sort(arr);
        std::sort(sort.begin(), sort.end());
        int l = 0;
        int r = n - 1;
        int m = 0;
        int ans = -1;
        vector<int> help(n, 0);
        vector<vector<int>> dp(n + 1, vector<int>(2, 0));
        while (l <= r) {
            m = (l + r) / 2;
            if (check(arr, help, dp, sort[m], n)) {
                ans = sort[m];
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        return ans;
    }

    // 任意相邻的两数至少选一个来生成子序列
    // 到底有没有一个合法子序列，能让其中>=x的数达到一半以上
    static bool check(vector<int>& arr, vector<int>& help, vector<vector<int>>& dp, int x, int n) {
        for (int i = 0; i < n; i++) {
            help[i] = arr[i] >= x ? 1 : -1;
        }
        return dp_sum(help, dp, n) > 0;
    }

    // 任意相邻的两数至少选一个来生成子序列
    // 返回合法子序列的最大累加和
    // 原 java 里这个方法就叫 dp；C++ 中它和同名的 dp 表参数/局部变量重名，
    // 变量会把函数名遮住导致无法调用，所以改名 dp_sum，逻辑一字未动。
    static int dp_sum(vector<int>& arr, vector<vector<int>>& dp, int n) {
        dp[n][0] = dp[n][1] = 0;
        for (int i = n - 1; i >= 0; i--) {
            // dp[i][0] : i位置的数字，选和不选皆可，i...范围上形成合法子序列的最大累加和
            // dp[i][1] : i位置的数字，一定要选，i...范围上形成合法子序列的最大累加和
            dp[i][0] = max(arr[i] + dp[i + 1][0], dp[i + 1][1]);
            dp[i][1] = arr[i] + dp[i + 1][0];
        }
        return dp[0][0];
    }

    // 暴力方法
    // 为了验证
    static int right(vector<int>& arr) {
        vector<int> path(arr.size(), 0);
        return dfs(arr, 0, true, path, 0);
    }

    // 暴力方法
    // 为了验证
    static int dfs(vector<int>& arr, int i, bool pre, vector<int>& path, int size) {
        if (i == (int)arr.size()) {
            if (size == 0) {
                return 0;
            }
            vector<int> sort(path.begin(), path.begin() + size);
            std::sort(sort.begin(), sort.end());
            return sort[(sort.size() - 1) / 2];
        } else {
            path[size] = arr[i];
            int ans = dfs(arr, i + 1, true, path, size + 1);
            if (pre) {
                ans = max(ans, dfs(arr, i + 1, false, path, size));
            }
            return ans;
        }
    }

    inline static mt19937 rng{20241211u};

    // 为了测试
    static vector<int> randomArray(int n, int v) {
        vector<int> ans(n, 0);
        for (int i = 0; i < n; i++) {
            ans[i] = (int)(rng() % (unsigned)v);
        }
        return ans;
    }

    // 为了测试：原 java main
    static void main_test() {
        int n = 20;
        int v = 1000;
        int testTime = 10000;
        cout << "功能测试开始\n";
        for (int i = 0; i < testTime; i++) {
            int size = (int)(rng() % (unsigned)n) + 1;
            vector<int> arr = randomArray(size, v);
            int ans1 = right(arr);
            int ans2 = maximizeMedian(arr);
            if (ans1 != ans2) {
                cout << "出错了!\n";
            }
        }
        cout << "功能测试结束\n";
        cout << "\n";

        cout << "性能测试开始\n";
        n = 100000;
        v = 50000000;
        cout << "数组长度 : " << n << "\n";
        cout << "数值范围 : " << v << "\n";
        vector<int> arr = randomArray(n, v);
        auto start = chrono::steady_clock::now();
        maximizeMedian(arr);
        auto end = chrono::steady_clock::now();
        cout << "正式方法的运行时间 : "
             << chrono::duration_cast<chrono::milliseconds>(end - start).count()
             << " 毫秒\n";
        cout << "性能测试结束\n";
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code05_MaximizeMedian1::main_test();
    return 0;
}
#endif