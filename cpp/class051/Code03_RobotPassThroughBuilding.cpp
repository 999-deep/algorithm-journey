// ============================================================
// 第 051 集【必备】二分答案法与相关题目  ·  Code03_RobotPassThroughBuilding
// 题目：机器人跳跃问题
//   N+1 座建筑，从 0 号（高度 0）往右跳，能量 E 与下一座高度 H 差多少
//   就增减多少；过程中能量不能为负，求能通关的最小初始能量。
// 题目链接：https://www.nowcoder.com/practice/7037a3d57bbd4336856b8e16a9cafd71
// 原文件  ：src/class051/Code03_RobotPassThroughBuilding.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_RobotPassThroughBuilding.cpp -o Code03
// 说明    ：ACM 模式，提交时把结构体名改成 Main（原 java 注释也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_RobotPassThroughBuilding {

    static const int MAXN = 100001;

    inline static int arr[MAXN];

    inline static int n;

    // 快速输入：等价于原 java 的 BufferedReader + StreamTokenizer
    inline static char buf[1 << 16];
    inline static int bufLen = 0, bufPos = 0;

    static int readInt(bool& ok) {
        ok = false;
        int x = 0;
        int c = 0;
        // 跳过非数字字符
        while (true) {
            if (bufPos >= bufLen) {
                bufLen = (int) fread(buf, 1, sizeof(buf), stdin);
                bufPos = 0;
                if (bufLen <= 0) {
                    return 0;
                }
            }
            c = buf[bufPos++];
            if (c == '-' || (c >= '0' && c <= '9')) {
                break;
            }
        }
        bool neg = false;
        if (c == '-') {
            neg = true;
            if (bufPos >= bufLen) {
                bufLen = (int) fread(buf, 1, sizeof(buf), stdin);
                bufPos = 0;
                if (bufLen <= 0) {
                    return 0;
                }
            }
            c = buf[bufPos++];
        }
        while (c >= '0' && c <= '9') {
            x = x * 10 + (c - '0');
            if (bufPos >= bufLen) {
                bufLen = (int) fread(buf, 1, sizeof(buf), stdin);
                bufPos = 0;
                if (bufLen <= 0) {
                    break;
                }
            }
            c = buf[bufPos++];
        }
        ok = true;
        return neg ? -x : x;
    }

    // [l,r]通关所需最小能量的范围，不停二分
    // max是所有建筑的最大高度
    // 时间复杂度O(n * log(max))，额外空间复杂度O(1)
    static int compute(int l, int r, int max) {
        int m, ans = -1;
        while (l <= r) {
            // m中点，此时通关所需规定的初始能量
            m = l + ((r - l) >> 1);
            if (f(m, max)) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }

    // 初始能量为energy，max是建筑的最大高度，返回能不能通关
    // 为什么要给定建筑的最大高度？
    // 移植注意：原 java 用 int energy，靠 "energy >= max 就提前返回" 来防溢出。
    //          C++ 这里把 energy 提成 long long，逻辑不变，溢出更不可能发生。
    static bool f(long long energy, int max) {
        // 注意！
        // 如果给的能量值很大，那么后续能量增长将非常恐怖
        // 完全有可能超出long的范围
        // 所以要在遍历时，一定要加入energy >= max的判断
        // 一旦能量超过高度最大值，后面肯定通关了，可以提前返回了
        // 这里很阴
        for (int i = 1; i <= n; i++) {
            if (energy <= arr[i]) {
                energy -= arr[i] - energy;
            } else {
                energy += energy - arr[i];
            }
            if (energy >= max) {
                return true;
            }
            if (energy < 0) {
                return false;
            }
        }
        return true;
    }
};

#ifndef NO_MAIN
int main() {
    bool ok = false;
    while (true) {
        int v = Code03_RobotPassThroughBuilding::readInt(ok);
        if (!ok) {
            break;
        }
        Code03_RobotPassThroughBuilding::n = v;
        int l = 0;
        int r = 0;
        for (int i = 1; i <= Code03_RobotPassThroughBuilding::n; i++) {
            Code03_RobotPassThroughBuilding::arr[i] = Code03_RobotPassThroughBuilding::readInt(ok);
            r = max(r, Code03_RobotPassThroughBuilding::arr[i]);
        }
        cout << Code03_RobotPassThroughBuilding::compute(l, r, r) << '\n';
    }
    return 0;
}
#endif