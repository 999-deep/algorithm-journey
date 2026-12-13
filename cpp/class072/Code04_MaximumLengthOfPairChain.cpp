// ============================================================
// 第 072 集【必备】最长递增子序列问题与扩展  ·  Code04_MaximumLengthOfPairChain
// 题目：最长数对链（LeetCode 646）
//   pairs[i] = [left, right] 且 left < right；b < c 时 [c, d] 能接在 [a, b] 后，
//   求最长数对链长度。
// 题目链接：https://leetcode.cn/problems/maximum-length-of-pair-chain/
// 原文件  ：src/class072/Code04_MaximumLengthOfPairChain.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MaximumLengthOfPairChain.cpp -o Code04
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
//           两个版本都保留：findLongestChain 是「按开始位置排序 + ends 表」，
//           findLongestChain2 是「按结束位置排序 + 贪心」。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最长数对链
// 给你一个由n个数对组成的数对数组pairs
// 其中 pairs[i] = [lefti, righti] 且 lefti < righti
// 现在，我们定义一种 跟随 关系，当且仅当 b < c 时
// 数对 p2 = [c, d] 才可以跟在 p1 = [a, b] 后面
// 我们用这种形式来构造 数对链
// 找出并返回能够形成的最长数对链的长度
// 测试链接 : https://leetcode.cn/problems/maximum-length-of-pair-chain/

// 保留原 Java 类名
struct Code04_MaximumLengthOfPairChain {

    static int findLongestChain(vector<vector<int>>& pairs) {
        int n = (int)pairs.size();
        // 数对根据开始位置排序，从小到大
        // 结束位置无所谓！
        sort(pairs.begin(), pairs.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] < b[0];
        });
        // 结尾的数值
        vector<int> ends(n);
        int len = 0;
        for (const vector<int>& pair : pairs) {
            int find = bs(ends, len, pair[0]);
            if (find == -1) {
                ends[len++] = pair[1];
            } else {
                ends[find] = min(ends[find], pair[1]);
            }
        }
        return len;
    }

    // >= num最左位置
    static int bs(vector<int>& ends, int len, int num) {
        int l = 0, r = len - 1, m, ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (ends[m] >= num) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }

    // 最优解利用贪心
    static int findLongestChain2(vector<vector<int>>& pairs) {
        int pre = INT_MIN, ans = 0;
        sort(pairs.begin(), pairs.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[1] < b[1];
        });
        for (const vector<int>& pair : pairs) {
            if (pre < pair[0]) {
                pre = pair[1];
                ans++;
            }
        }
        return ans;
    }

};

#ifndef NO_MAIN
// 本地自测：n，然后 n 行 left right
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<int>> pairs(n, vector<int>(2));
    for (int i = 0; i < n; i++) cin >> pairs[i][0] >> pairs[i][1];
    vector<vector<int>> a = pairs, b = pairs;
    using C = Code04_MaximumLengthOfPairChain;
    cout << C::findLongestChain(a) << ' ' << C::findLongestChain2(b) << '\n';
    return 0;
}
#endif