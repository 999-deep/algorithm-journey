// ============================================================
// 第 083 集【必备】动态规划中用观察优化枚举的技巧-下  ·  Code04_LongestSubarraySumNoMoreK
// 题目：累加和不大于k的最长子数组
//   无序数组 arr（元素可正、可负、可 0），求所有子数组中累加和 <= k 的最长长度。
//   要求 O(n)。
// 题目链接：https://www.nowcoder.com/practice/3473e545d6924077a4f7cbc850408ade
// 原文件  ：src/class083/Code04_LongestSubarraySumNoMoreK.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_LongestSubarraySumNoMoreK.cpp -o Code04
// 说明    ：ACM 模式，提交时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 累加和不大于k的最长子数组
// 给定一个无序数组arr，长度为n，其中元素可能是正、负、0
// 给定一个整数k，求arr所有的子数组中累加和不大于k的最长子数组长度
// 要求时间复杂度为O(n)
// 测试链接 : https://www.nowcoder.com/practice/3473e545d6924077a4f7cbc850408ade
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

// 至今的最优解，全网题解几乎都是我几年前讲的方法

// 保留原 Java 类名
struct Code04_LongestSubarraySumNoMoreK {

    static const int MAXN = 100001;

    inline static int nums[MAXN];

    // 原 java 用 int 存，这里用 long long：n = 1e5、|nums[i]| 可达 1e9 时
    // 前缀和能到 1e14，int 会溢出。比较和减法逻辑完全不变。
    inline static long long minSums[MAXN];

    inline static int minSumEnds[MAXN];

    inline static int n, k;

    // ---------------- 高效输入：fread 快读，对应原 java 的 StreamTokenizer ----------------
    inline static char buf[1 << 16];
    inline static int blen = 0, bpos = 0;

    static int readByte() {
        if (bpos == blen) {
            blen = (int) fread(buf, 1, sizeof(buf), stdin);
            bpos = 0;
            if (blen == 0) {
                return -1;
            }
        }
        return buf[bpos++];
    }

    // 读一个整数，返回 false 表示文件结束（等价于 TT_EOF）
    static bool readInt(int& x) {
        int c = readByte();
        while (c != -1 && (c < '0' || c > '9') && c != '-') {
            c = readByte();
        }
        if (c == -1) {
            return false;
        }
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = readByte();
        }
        x = 0;
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            c = readByte();
        }
        if (neg) {
            x = -x;
        }
        return true;
    }

    static void solve() {
        while (readInt(n)) {
            if (!readInt(k)) {
                break;
            }
            for (int i = 0; i < n; i++) {
                readInt(nums[i]);
            }
            printf("%d\n", compute2());
        }
    }
    // ------------------------------------------------------------------------------

    static int compute1() {
        vector<long long> sums(n + 1, 0);
        long long sum = 0;
        for (int i = 0; i < n; i++) {
            // sum : 0...i范围上，这前i+1个数字的累加和
            sum += nums[i];
            // sums[i + 1] : 前i+1个，包括一个数字也没有的时候，所有前缀和中的最大值
            sums[i + 1] = max(sum, sums[i]);
        }
        int ans = 0;
        sum = 0;
        for (int i = 0, pre, len; i < n; i++) {
            sum += nums[i];
            pre = find(sums, sum - k);
            len = pre == -1 ? 0 : i - pre + 1;
            ans = max(ans, len);
        }
        return ans;
    }

    static int find(const vector<long long>& sums, long long num) {
        int l = 0;
        int r = n;
        int m = 0;
        int ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (sums[m] >= num) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }

    static int compute2() {
        minSums[n - 1] = nums[n - 1];
        minSumEnds[n - 1] = n - 1;
        for (int i = n - 2; i >= 0; i--) {
            if (minSums[i + 1] < 0) {
                minSums[i] = nums[i] + minSums[i + 1];
                minSumEnds[i] = minSumEnds[i + 1];
            } else {
                minSums[i] = nums[i];
                minSumEnds[i] = i;
            }
        }
        int ans = 0;
        long long sum = 0;
        for (int i = 0, end = 0; i < n; i++) {
            while (end < n && sum + minSums[end] <= k) {
                sum += minSums[end];
                end = minSumEnds[end] + 1;
            }
            if (end > i) {
                // 如果end > i，
                // 窗口范围：i...end-1，那么窗口有效
                ans = max(ans, end - i);
                sum -= nums[i];
            } else {
                // 如果end == i，那么说明窗口根本没扩出来，代表窗口无效
                // end来到i+1位置，然后i++了
                // 继续以新的i位置做开头去扩窗口
                end = i + 1;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // 多组数据读到 EOF：n k a[0..n-1]，每组输出 compute2() 的答案
    Code04_LongestSubarraySumNoMoreK::solve();
    return 0;
}
#endif