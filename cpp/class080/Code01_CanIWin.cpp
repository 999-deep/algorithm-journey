// ============================================================
// 第 080 集【必备】状压dp-上  ·  Code01_CanIWin
// 题目：我能赢吗（Can I Win）
//   两个人轮流从 1~n 的整数池里取数（不放回），累计和先达到 m 的人获胜，
//   问先手在双方都绝顶聪明时能否稳赢。
// 题目链接：https://leetcode.cn/problems/can-i-win/
// 原文件  ：src/class080/Code01_CanIWin.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_CanIWin.cpp -o Code01
// 说明    ：LeetCode 模式，提交时把 struct 名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 我能赢吗
// 给定两个整数n和m
// 两个玩家可以轮流从公共整数池中抽取从1到n的整数（不放回）
// 抽取的整数会累加起来（两个玩家都算）
// 谁在自己的回合让累加和 >= m，谁获胜
// 若先出手的玩家能稳赢则返回true，否则返回false
// 假设两位玩家游戏时都绝顶聪明，可以全盘为自己打算
// 测试链接 : https://leetcode.cn/problems/can-i-win/

// 保留原 Java 类名
struct Code01_CanIWin {

    static bool canIWin(int n, int m) {
        if (m == 0) {
            // 来自题目规定
            return true;
        }
        if (n * (n + 1) / 2 < m) {
            // 如果1~n数字全加起来
            // 累加和和是n * (n+1) / 2，都小于m
            // 那么不会有赢家，也就意味着先手不会获胜
            return false;
        }
        // dp[status] == 0 代表没算过
        // dp[status] == 1 算过，答案是true
        // dp[status] == -1 算过，答案是false
        vector<int> dp(1 << (n + 1), 0);
        return f(n, (1 << (n + 1)) - 1, m, dp);
    }

    // 如果1~7范围的数字都能选，那么status的状态为：
    // 1 1 1 1 1 1 1 1
    // 7 6 5 4 3 2 1 0
    // 0位弃而不用
    // 如果1~7范围的数字，4、2已经选了不能再选，那么status的状态为：
    // 1 1 1 0 1 0 1 1
    // 7 6 5 4 3 2 1 0
    // 0位弃而不用
    // f的含义 :
    // 数字范围1~n，当前的先手，面对status给定的数字状态
    // 在累加和还剩rest的情况下
    // 返回当前的先手能不能赢，能赢返回true，不能赢返回false
    static bool f(int n, int status, int rest, vector<int>& dp) {
        if (rest <= 0) {
            return false;
        }
        if (dp[status] != 0) {
            return dp[status] == 1;
        }
        // rest > 0
        bool ans = false;
        for (int i = 1; i <= n; i++) {
            // 考察所有数字，但是不能选择之前选了的数字
            if ((status & (1 << i)) != 0 && !f(n, (status ^ (1 << i)), rest - i, dp)) {
                ans = true;
                break;
            }
        }
        dp[status] = ans ? 1 : -1;
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    // LeetCode 模式没有 main，这里只给一个自测入口：
    // 输入 n m，输出 canIWin(n, m)
    int n, m;
    if (scanf("%d %d", &n, &m) == 2) {
        printf("%s\n", Code01_CanIWin::canIWin(n, m) ? "true" : "false");
    }
    return 0;
}
#endif