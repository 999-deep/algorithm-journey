// ============================================================
// 第 083 集【必备】动态规划中用观察优化枚举的技巧-下  ·  Code03_FreedomTrail
// 题目：自由之路（Freedom Trail）
//   圆盘 ring 上按圆周顺序刻着字母，指针初始指向 12 点方向（ring[0]）。
//   每次可以顺时针/逆时针转一格（代价 1），或按下按钮拼出 key 的当前字符（代价 1）。
//   问拼出 key 全部字符的最小总代价。
// 题目链接：https://leetcode.cn/problems/freedom-trail/
// 原文件  ：src/class083/Code03_FreedomTrail.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_FreedomTrail.cpp -o Code03
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 自由之路
// 题目描述比较多，打开链接查看
// 测试链接 : https://leetcode.cn/problems/freedom-trail/

// 保留原 Java 类名
struct Code03_FreedomTrail {

    // 为了让所有语言的同学都可以理解
    // 不会使用任何java语言自带的数据结构
    // 只使用最简单的数组结构
    static const int MAXN = 101;

    static const int MAXC = 26;

    inline static int ring[MAXN];

    inline static int key[MAXN];

    inline static int size[MAXC];

    inline static int where[MAXC][MAXN];

    inline static int dp[MAXN][MAXN];

    inline static int n, m;

    static void build(const string& r, const string& k) {
        for (int i = 0; i < MAXC; i++) {
            size[i] = 0;
        }
        n = (int) r.length();
        m = (int) k.length();
        for (int i = 0, v; i < n; i++) {
            v = r[i] - 'a';
            where[v][size[v]++] = i;
            ring[i] = v;
        }
        for (int i = 0; i < m; i++) {
            key[i] = k[i] - 'a';
        }
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                dp[i][j] = -1;
            }
        }
    }

    static int findRotateSteps(const string& r, const string& k) {
        build(r, k);
        return f(0, 0);
    }

    // 指针当前指着轮盘i位置的字符，要搞定key[j....]所有字符，最小代价返回
    static int f(int i, int j) {
        if (j == m) {
            // key长度是m
            // 都搞定
            return 0;
        }
        if (dp[i][j] != -1) {
            return dp[i][j];
        }
        int ans;
        if (ring[i] == key[j]) {
            // ring b
            //      i
            // key  b
            //      j
            ans = 1 + f(i, j + 1);
        } else {
            // 轮盘处在i位置，ring[i] != key[j]
            // jump1 : 顺时针找到最近的key[j]字符在轮盘的什么位置
            // distance1 : 从i顺时针走向jump1有多远
            int jump1 = clock(i, key[j]);
            int distance1 = (jump1 > i ? (jump1 - i) : (n - i + jump1));
            // jump2 : 逆时针找到最近的key[j]字符在轮盘的什么位置
            // distance2 : 从i逆时针走向jump2有多远
            int jump2 = counterClock(i, key[j]);
            int distance2 = (i > jump2 ? (i - jump2) : (i + n - jump2));
            ans = min(distance1 + f(jump1, j), distance2 + f(jump2, j));
        }
        dp[i][j] = ans;
        return ans;
    }

    // 从i开始，顺时针找到最近的v在轮盘的什么位置
    static int clock(int i, int v) {
        int l = 0;
        // size[v] : 属于v这个字符的下标有几个
        int r = size[v] - 1, m;
        // sorted[0...size[v]-1]收集了所有的下标，并且有序
        int* sorted = where[v];
        int find = -1;
        // 有序数组中，找>i尽量靠左的下标
        while (l <= r) {
            m = (l + r) / 2;
            if (sorted[m] > i) {
                find = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        // 找到了就返回
        // 没找到，那i顺指针一定先走到最小的下标
        return find != -1 ? sorted[find] : sorted[0];
    }

    static int counterClock(int i, int v) {
        int l = 0;
        int r = size[v] - 1, m;
        int* sorted = where[v];
        int find = -1;
        // 有序数组中，找<i尽量靠右的下标
        while (l <= r) {
            m = (l + r) / 2;
            if (sorted[m] < i) {
                find = m;
                l = m + 1;
            } else {
                r = m - 1;
            }
        }
        // 找到了就返回
        // 没找到，那i逆指针一定先走到最大的下标
        return find != -1 ? sorted[find] : sorted[size[v] - 1];
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里给一个自测入口：
    // 输入 ring 和 key 两个串，输出 findRotateSteps 的结果
    string r, k;
    if (cin >> r >> k) {
        printf("%d\n", Code03_FreedomTrail::findRotateSteps(r, k));
    }
    return 0;
}
#endif