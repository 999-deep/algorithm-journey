// ============================================================
// 第 046 集【必备】构建前缀信息的技巧-解决子数组相关问题  ·  Code02_LongestSubarraySumEqualsAim
// 题目：返回无序数组中累加和为给定值的最长子数组长度
//   数组元素可正、可负、可 0，求所有子数组中累加和恰好为 aim 的最长长度。
// 题目链接：https://www.nowcoder.com/practice/36fb0fd3c656480c92b569258a1223d5
// 原文件  ：src/class046/Code02_LongestSubarraySumEqualsAim.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LongestSubarraySumEqualsAim.cpp -o Code02
// 说明    ：ACM 模式，提交时把结构体名改成 Main 即可通过。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 返回无序数组中累加和为给定值的最长子数组长度
// 给定一个无序数组arr, 其中元素可正、可负、可0
// 给定一个整数aim
// 求arr所有子数组中累加和为aim的最长子数组长度
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的code，提交时请把类名改成"Main"，可以直接通过

struct Code02_LongestSubarraySumEqualsAim {

    static const int MAXN = 100001;

    inline static int arr[MAXN];

    inline static int n, aim;

    // key : 某个前缀和
    // value : 这个前缀和最早出现的位置
    // 原 java 是 HashMap<Integer, Integer>，C++ 用 unordered_map 等价
    inline static unordered_map<int, int> map;

    static int compute() {
        map.clear();
        // 重要 : 0这个前缀和，一个数字也没有的时候，就存在了
        map[0] = -1;
        int ans = 0;
        for (int i = 0, sum = 0; i < n; i++) {
            sum += arr[i];
            auto it = map.find(sum - aim);
            if (it != map.end()) {
                ans = max(ans, i - it->second);
            }
            if (!map.count(sum)) {
                map[sum] = i;
            }
        }
        return ans;
    }
};

#ifndef NO_MAIN
// 原 java 的 main：while 读 n、aim、n 个数，每组输出一行答案，直到 EOF
int main() {
    // 关同步 + 绑 cin/cout，等价于原 java 的 BufferedReader/PrintWriter
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code02_LongestSubarraySumEqualsAim::n) {
        cin >> Code02_LongestSubarraySumEqualsAim::aim;
        for (int i = 0; i < Code02_LongestSubarraySumEqualsAim::n; i++) {
            cin >> Code02_LongestSubarraySumEqualsAim::arr[i];
        }
        cout << Code02_LongestSubarraySumEqualsAim::compute() << '\n';
    }
    return 0;
}
#endif