// ============================================================
// 第 071 集【必备】子数组最大累加和问题与扩展-下  ·  Code06_DeleteOneNumberLengthKMaxSum
// 题目：删掉1个数字后长度为k的子数组最大累加和
//   给定一个数组 nums，求必须删除一个数字后的新数组中，
//   长度为 k 的子数组最大累加和（删除哪个数字随意）。
// 题目链接：对数器验证（无外链）
// 原文件  ：src/class071/Code06_DeleteOneNumberLengthKMaxSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_DeleteOneNumberLengthKMaxSum.cpp -o Code06
// 说明    ：maxSum2 用单调队列维持窗口内最小值（讲解 054 的内容）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_DeleteOneNumberLengthKMaxSum {

    // 暴力方法
    // 为了测试
    static int maxSum1(const vector<int>& nums, int k) {
        int n = (int)nums.size();
        if (n <= k) {
            return 0;
        }
        int ans = INT_MIN;
        for (int i = 0; i < n; i++) {
            vector<int> rest = deleteOne(nums, i);
            ans = max(ans, lenKmaxSum(rest, k));
        }
        return ans;
    }

    // 暴力方法
    // 为了测试
    // 删掉index位置的元素，然后返回新数组
    // 原方法名是 delete，是 C++ 关键字，改叫 deleteOne
    static vector<int> deleteOne(const vector<int>& nums, int index) {
        int len = (int)nums.size() - 1;
        vector<int> ans(len);
        int i = 0;
        for (int j = 0; j < (int)nums.size(); j++) {
            if (j != index) {
                ans[i++] = nums[j];
            }
        }
        return ans;
    }

    // 暴力方法
    // 为了测试
    // 枚举每一个子数组找到最大累加和
    static int lenKmaxSum(const vector<int>& nums, int k) {
        int n = (int)nums.size();
        int ans = INT_MIN;
        for (int i = 0; i <= n - k; i++) {
            int cur = 0;
            for (int j = i, cnt = 0; cnt < k; j++, cnt++) {
                cur += nums[j];
            }
            ans = max(ans, cur);
        }
        return ans;
    }

    // 正式方法
    // 时间复杂度O(N)
    static int maxSum2(const vector<int>& nums, int k) {
        int n = (int)nums.size();
        if (n <= k) {
            return 0;
        }
        // 单调队列 : 维持窗口内最小值的更新结构，讲解054的内容
        vector<int> window(n);
        int l = 0;
        int r = 0;
        // 窗口累加和
        long long sum = 0;
        int ans = INT_MIN;
        for (int i = 0; i < n; i++) {
            // 单调队列 : i位置进入单调队列
            while (l < r && nums[window[r - 1]] >= nums[i]) {
                r--;
            }
            window[r++] = i;
            sum += nums[i];
            if (i >= k) {
                ans = max(ans, (int)(sum - nums[window[l]]));
                if (window[l] == i - k) {
                    // 单调队列 : 如果单调队列最左侧的位置过期了，从队列中弹出
                    l++;
                }
                sum -= nums[i - k];
            }
        }
        return ans;
    }

    // 为了测试
    // 生成长度为n，值在[-v, +v]之间的随机数组
    static vector<int> randomArray(int n, int v) {
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[i] = (int)(rand() % (2 * v + 1)) - v;
        }
        return ans;
    }

    // 为了测试
    // 对数器
    static int mainTest() {
        int n = 200;
        int v = 1000;
        int testTimes = 10000;
        int fail = 0;
        cout << "测试开始" << endl;
        for (int i = 0; i < testTimes; i++) {
            int len = (int)(rand() % n) + 1;
            vector<int> nums = randomArray(len, v);
            int k = (int)(rand() % n) + 1;
            int ans1 = maxSum1(nums, k);
            int ans2 = maxSum2(nums, k);
            if (ans1 != ans2) {
                cout << "出错了!" << endl;
                fail++;
            }
        }
        cout << "测试结束" << endl;
        return fail;
    }

};

#ifndef NO_MAIN
int main() {
    srand((unsigned)time(nullptr));
    return Code06_DeleteOneNumberLengthKMaxSum::mainTest();
}
#endif