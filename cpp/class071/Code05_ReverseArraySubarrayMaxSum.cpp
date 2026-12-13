// ============================================================
// 第 071 集【必备】子数组最大累加和问题与扩展-下  ·  Code05_ReverseArraySubarrayMaxSum
// 题目：可以翻转1次的情况下子数组最大累加和
//   给定一个数组 nums，允许你随意选择数组连续一段进行翻转（子数组逆序），
//   返回必须翻转 1 次之后，子数组的最大累加和。
// 题目链接：对数器验证（无外链）
// 原文件  ：src/class071/Code05_ReverseArraySubarrayMaxSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_ReverseArraySubarrayMaxSum.cpp -o Code05
// 说明    ：maxSumReverse1 是暴力、maxSumReverse2 是 O(n) 正式方法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_ReverseArraySubarrayMaxSum {

    // 暴力方法
    // 为了验证
    static int maxSumReverse1(const vector<int>& nums) {
        int ans = INT_MIN;
        // 注意：这里必须真的翻转，所以拷一份可变数组
        vector<int> arr = nums;
        for (int l = 0; l < (int)arr.size(); l++) {
            for (int r = l; r < (int)arr.size(); r++) {
                reverse(arr, l, r);
                ans = max(ans, maxSum(arr));
                reverse(arr, l, r);
            }
        }
        return ans;
    }

    // nums[l...r]范围上的数字进行逆序调整
    // 原 java 方法名就叫 reverse，和 std::reverse 同名；
    // 结构体内部调用时成员函数优先，不会歧义，故名字保留。
    static void reverse(vector<int>& nums, int l, int r) {
        while (l < r) {
            int tmp = nums[l];
            nums[l++] = nums[r];
            nums[r--] = tmp;
        }
    }

    // 返回子数组最大累加和
    static int maxSum(const vector<int>& nums) {
        int n = (int)nums.size();
        int ans = nums[0];
        for (int i = 1, pre = nums[0]; i < n; i++) {
            pre = max(nums[i], pre + nums[i]);
            ans = max(ans, pre);
        }
        return ans;
    }

    // 正式方法
    // 时间复杂度O(n)
    static int maxSumReverse2(const vector<int>& nums) {
        int n = (int)nums.size();
        // start[i] : 所有必须以i开头的子数组中，最大累加和是多少
        vector<int> start(n, 0);
        start[n - 1] = nums[n - 1];
        for (int i = n - 2; i >= 0; i--) {
            // nums[i]
            // nums[i] + start[i+1]
            start[i] = max(nums[i], nums[i] + start[i + 1]);
        }
        int ans = start[0];
        // end : 子数组必须以i-1结尾，其中的最大累加和
        int end = nums[0];
        // maxEnd :
        // 0~i-1范围上，
        // 子数组必须以0结尾，其中的最大累加和
        // 子数组必须以1结尾，其中的最大累加和
        // ...
        // 子数组必须以i-1结尾，其中的最大累加和
        // 所有情况中，最大的那个累加和就是maxEnd
        int maxEnd = nums[0];
        for (int i = 1; i < n; i++) {
            // maxend   i....
            // 枚举划分点 i...
            ans = max(ans, maxEnd + start[i]);
            // 子数组必须以i结尾，其中的最大累加和
            end = max(nums[i], end + nums[i]);
            maxEnd = max(maxEnd, end);
        }
        ans = max(ans, maxEnd);
        return ans;
    }

    // 为了测试
    // 生成随机数组
    static vector<int> randomArray(int n, int v) {
        vector<int> ans(n);
        for (int i = 0; i < n; i++) {
            ans[i] = (int)(rand() % (v * 2 + 1)) - v;
        }
        return ans;
    }

    // 为了测试
    // 对数器
    static int mainTest() {
        int n = 50;
        int v = 200;
        int testTime = 20000;
        int fail = 0;
        cout << "测试开始" << endl;
        for (int i = 0; i < testTime; i++) {
            int len = (int)(rand() % n) + 1;
            vector<int> arr = randomArray(len, v);
            int ans1 = maxSumReverse1(arr);
            int ans2 = maxSumReverse2(arr);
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
    return Code05_ReverseArraySubarrayMaxSum::mainTest();
}
#endif