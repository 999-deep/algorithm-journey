// ============================================================
// 第 096 集【必备】博弈类问题必备内容详解-下  ·  Code02_NimGameSG
// 题目：尼姆博弈（SG 定理简单用法展示）
//   一共有 n 堆石头，两人轮流进行游戏，每回合选择任一非空石头堆，
//   从中移除任意非零数量的石头；不能动的人输。返回先手是否一定获胜。
// 题目链接：无（原文件用对数器验证）
// 原文件  ：src/class096/Code02_NimGameSG.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_NimGameSG.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_NimGameSG {

    // 时间复杂度O(n)
    // 充分研究了性质
    static string nim1(vector<int>& arr) {
        int eor = 0;
        for (int num : arr) {
            eor ^= num;
        }
        return eor != 0 ? "先手" : "后手";
    }

    // sg函数去求解
    // 过程时间复杂度高，但是可以轻易发现规律，进而优化成最优解
    // 证明不好想，但是从sg表出发，去观察最终的解，要好做很多
    static string nim2(vector<int>& arr) {
        int maxVal = 0;
        for (int num : arr) {
            maxVal = max(maxVal, num);
        }
        vector<int> sg(maxVal + 1, 0);
        vector<char> appear(maxVal + 1, 0);
        for (int i = 1; i <= maxVal; i++) {
            fill(appear.begin(), appear.end(), 0);
            for (int j = 0; j < i; j++) {
                appear[j] = 1;
            }
            for (int s = 0; s <= maxVal; s++) {
                if (!appear[s]) {
                    sg[i] = s;
                    break;
                }
            }
        }
        // 打印sg表之后，可以发现，sg[x] = x
        // 那么eor ^= sg[num] 等同于 eor ^= num
        // 从sg定理发现了最优解
        int eor = 0;
        for (int num : arr) {
            eor ^= sg[num];
        }
        return eor != 0 ? "先手" : "后手";
    }
};

#ifndef NO_MAIN
// 为了验证
static vector<int> randomArray(int n, int v) {
    vector<int> ans(n);
    for (int i = 0; i < n; i++) {
        ans[i] = (int)(rand() % v);
    }
    return ans;
}

int main() {
    int N = 200;
    int V = 1000;
    int testTimes = 10000;
    cout << "测试开始" << "\n";
    for (int i = 0; i < testTimes; i++) {
        int n = (int)(rand() % N) + 1;
        vector<int> arr = randomArray(n, V);
        string ans1 = Code02_NimGameSG::nim1(arr);
        string ans2 = Code02_NimGameSG::nim2(arr);
        if (ans1 != ans2) {
            cout << "出错了!" << "\n";
        }
    }
    cout << "测试结束" << "\n";
    return 0;
}
#endif