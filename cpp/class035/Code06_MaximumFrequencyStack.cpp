// ============================================================
// 第 035 集【必备】数据结构设计高频题  ·  Code06_MaximumFrequencyStack
// 题目：最大频率栈
//   push(val) 压栈；pop() 弹出出现次数最多的元素，次数相同弹最靠近栈顶的。
// 题目链接：https://leetcode.cn/problems/maximum-frequency-stack/
// 原文件  ：src/class035/Code06_MaximumFrequencyStack.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_MaximumFrequencyStack.cpp -o Code06
// 说明    ：提交 LeetCode 时把内层 FreqStack 提到顶层，类名保留 FreqStack（结构题按类名判题）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 最大频率栈
struct Code06_MaximumFrequencyStack {

    struct FreqStack {

        // 出现的最大次数
        int topTimes = 0;
        // 每层节点：次数 -> 达到这个次数的元素，按 push 顺序排列
        unordered_map<int, vector<int>> cntValues;
        // 每一个数出现了几次
        unordered_map<int, int> valueTimes;

        FreqStack() {}

        void push(int val) {
            int &times = valueTimes[val];
            times++;
            int curTopTimes = times;
            cntValues[curTopTimes].push_back(val);
            topTimes = std::max(topTimes, curTopTimes);
        }

        int pop() {
            vector<int> &topTimeValues = cntValues[topTimes];
            int ans = topTimeValues.back();
            topTimeValues.pop_back();
            if (topTimeValues.empty()) {
                cntValues.erase(topTimes--);
            }
            auto it = valueTimes.find(ans);
            int times = it->second;
            if (times == 1) {
                valueTimes.erase(it);
            } else {
                it->second = times - 1;
            }
            return ans;
        }
    };
};
#ifndef NO_MAIN
int main() {
    Code06_MaximumFrequencyStack::FreqStack st;
    st.push(5);
    st.push(7);
    st.push(5);
    st.push(7);
    st.push(4);
    st.push(5);
    cout << st.pop() << '\n';   // 5
    cout << st.pop() << '\n';   // 7
    cout << st.pop() << '\n';   // 5
    cout << st.pop() << '\n';   // 4
    return 0;
}
#endif