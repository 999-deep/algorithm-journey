// ============================================================
// 第 045 集【必备】前缀树的相关题目  ·  Code02_TwoNumbersMaximumXor
// 题目：数组中两个数的最大异或值
//   给一个整数数组 nums，返回 nums[i] XOR nums[j] 的最大值（0 <= i <= j < n）。
// 题目链接：https://leetcode.cn/problems/maximum-xor-of-two-numbers-in-an-array/
// 原文件  ：src/class045/Code02_TwoNumbersMaximumXor.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_TwoNumbersMaximumXor.cpp -o Code02
// 说明    ：LeetCode 模式。提交时把外层类名改成 Solution。
//           原 java 的 findMaximumXOR2 是实例方法（没写 static），这里统一改成
//           static，方便 tests.cpp 直接调用，逻辑一字未改。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_TwoNumbersMaximumXor {

    // 前缀树的做法
    // 好想
    static int findMaximumXOR1(const vector<int>& nums) {
        build(nums);
        int ans = 0;
        for (int num : nums) {
            ans = std::max(ans, maxXor(num));
        }
        clear();
        return ans;
    }

    // 准备这么多静态空间就够了，实验出来的
    // 如果测试数据升级了规模，就改大这个值
    static const int MAXN = 3000001;

    inline static int tree[MAXN][2];

    // 前缀树目前使用了多少空间
    inline static int cnt;

    // 数字只需要从哪一位开始考虑
    inline static int high;

    // 对应 java 的 Integer.numberOfLeadingZeros(int)
    static int numberOfLeadingZeros(int x) {
        if (x == 0) {
            return 32;
        }
        // x > 0 时 __builtin_clz 统计 32 位里前导 0 的个数
        return __builtin_clz((unsigned int)x);
    }

    static void build(const vector<int>& nums) {
        cnt = 1;
        // 找个最大值
        int max = INT_MIN;
        for (int num : nums) {
            max = std::max(num, max);
        }
        // 计算数组最大值的二进制状态，有多少个前缀的0
        // 可以忽略这些前置的0，从left位开始考虑
        high = 31 - numberOfLeadingZeros(max);
        for (int num : nums) {
            insert(num);
        }
    }

    static void insert(int num) {
        int cur = 1;
        for (int i = high, p; i >= 0; i--) {
            p = (num >> i) & 1;
            if (tree[cur][p] == 0) {
                tree[cur][p] = ++cnt;
            }
            cur = tree[cur][p];
        }
    }

    static int maxXor(int num) {
        // 最终异或的结果(尽量大)
        int ans = 0;
        // 前缀树目前来到的节点编号
        int cur = 1;
        for (int i = high, status, want; i >= 0; i--) {
            // status : num第i位的状态
            status = (num >> i) & 1;
            // want : num第i位希望遇到的状态
            want = status ^ 1;
            if (tree[cur][want] == 0) { // 询问前缀树，能不能达成
                // 不能达成
                want ^= 1;
            }
            // want变成真的往下走的路
            ans |= (status ^ want) << i;
            cur = tree[cur][want];
        }
        return ans;
    }

    static void clear() {
        for (int i = 1; i <= cnt; i++) {
            tree[i][0] = tree[i][1] = 0;
        }
    }

    // 用哈希表的做法
    // 难想
    static int findMaximumXOR2(const vector<int>& nums) {
        int max = INT_MIN;
        for (int num : nums) {
            max = std::max(num, max);
        }
        int ans = 0;
        unordered_set<int> set;
        for (int i = 31 - numberOfLeadingZeros(max); i >= 0; i--) {
            // ans : 31....i+1 已经达成的目标
            int better = ans | (1 << i);
            set.clear();
            for (int num : nums) {
                // num : 31.....i 这些状态保留，剩下全成0
                num = (num >> i) << i;
                set.insert(num);
                // num ^ 某状态 是否能 达成better目标，就在set中找 某状态 : better ^ num
                if (set.count(better ^ num)) {
                    ans = better;
                    break;
                }
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    vector<int> nums = {3, 10, 5, 25, 2, 8};
    cout << Code02_TwoNumbersMaximumXor::findMaximumXOR1(nums) << '\n';
    cout << Code02_TwoNumbersMaximumXor::findMaximumXOR2(nums) << '\n';
    return 0;
}
#endif