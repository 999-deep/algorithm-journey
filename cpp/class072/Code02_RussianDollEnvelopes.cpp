// ============================================================
// 第 072 集【必备】最长递增子序列问题与扩展  ·  Code02_RussianDollEnvelopes
// 题目：俄罗斯套娃信封问题（LeetCode 354）
//   每个信封是 [w, h]，宽高都严格更大才能套进去，不允许旋转，
//   求最多能套多少层。
// 题目链接：https://leetcode.cn/problems/russian-doll-envelopes/
// 原文件  ：src/class072/Code02_RussianDollEnvelopes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_RussianDollEnvelopes.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 俄罗斯套娃信封问题
// 给你一个二维整数数组envelopes ，其中envelopes[i]=[wi, hi]
// 表示第 i 个信封的宽度和高度
// 当另一个信封的宽度和高度都比这个信封大的时候
// 这个信封就可以放进另一个信封里，如同俄罗斯套娃一样
// 请计算 最多能有多少个信封能组成一组“俄罗斯套娃”信封
// 即可以把一个信封放到另一个信封里面，注意不允许旋转信封
// 测试链接 : https://leetcode.cn/problems/russian-doll-envelopes/

// 保留原 Java 类名
struct Code02_RussianDollEnvelopes {

    static int maxEnvelopes(vector<vector<int>>& envelopes) {
        int n = (int)envelopes.size();
        // 排序策略:
        // 宽度从小到大
        // 宽度一样，高度从大到小
        sort(envelopes.begin(), envelopes.end(), [](const vector<int>& a, const vector<int>& b) {
            return a[0] != b[0] ? (a[0] - b[0]) < 0 : (b[1] - a[1]) < 0;
        });
        vector<int> ends(n);
        int len = 0;
        for (int i = 0, find, num; i < n; i++) {
            num = envelopes[i][1];
            find = bs(ends, len, num);
            if (find == -1) {
                ends[len++] = num;
            } else {
                ends[find] = num;
            }
        }
        return len;
    }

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

};

#ifndef NO_MAIN
// 本地自测：n，然后 n 行 w h
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<vector<int>> envelopes(n, vector<int>(2));
    for (int i = 0; i < n; i++) cin >> envelopes[i][0] >> envelopes[i][1];
    cout << Code02_RussianDollEnvelopes::maxEnvelopes(envelopes) << '\n';
    return 0;
}
#endif