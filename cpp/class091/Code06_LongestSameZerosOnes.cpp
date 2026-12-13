// ============================================================
// 第 091 集【必备】贪心经典题目专题3  ·  Code06_LongestSameZerosOnes
// 题目：两个 0 和 1 数量相等区间的最大长度
//   给出一个长度为 n 的 01 串，找到两个区间，使得这两个区间中
//   1 的个数相等、0 的个数也相等。两个区间可以相交，但不可以完全重叠
//   （左右端点不可以完全一样）。求区间最大长度。
// 来自真实大厂笔试，没有在线测试，对数器验证
// 原文件  ：src/class091/Code06_LongestSameZerosOnes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_LongestSameZerosOnes.cpp -o Code06
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_LongestSameZerosOnes {

    // 暴力方法
    // 为了验证
    // 枚举所有区间，用 (0 的个数, 1 的个数) 做 key 统计出现次数，
    // 同一个 key 出现 >= 2 次，就能凑出一对区间
    static int len1(vector<int>& arr) {
        map<pair<int, int>, int> mp;
        for (int i = 0; i < (int)arr.size(); i++) {
            int zero = 0;
            int one = 0;
            for (int j = i; j < (int)arr.size(); j++) {
                zero += arr[j] == 0 ? 1 : 0;
                one += arr[j] == 1 ? 1 : 0;
                mp[{zero, one}]++;
            }
        }
        int ans = 0;
        for (auto& kv : mp) {
            int num = kv.second;
            if (num > 1) {
                ans = std::max(ans, kv.first.first + kv.first.second);
            }
        }
        return ans;
    }

    // 正式方法
    // 时间复杂度O(n)
    // 结论：能凑成一对的最长区间，一定是一端取到「某个字符的最左位置」、
    //       另一端取到「同种字符的最右位置」的那段，
    //       所以答案只有两个候选：rightZero-leftZero 和 rightOne-leftOne。
    static int len2(vector<int>& arr) {
        int leftZero = -1;
        int rightZero = -1;
        int leftOne = -1;
        int rightOne = -1;
        for (int i = 0; i < (int)arr.size(); i++) {
            if (arr[i] == 0) {
                leftZero = i;
                break;
            }
        }
        for (int i = 0; i < (int)arr.size(); i++) {
            if (arr[i] == 1) {
                leftOne = i;
                break;
            }
        }
        for (int i = (int)arr.size() - 1; i >= 0; i--) {
            if (arr[i] == 0) {
                rightZero = i;
                break;
            }
        }
        for (int i = (int)arr.size() - 1; i >= 0; i--) {
            if (arr[i] == 1) {
                rightOne = i;
                break;
            }
        }
        int p1 = rightZero - leftZero;
        int p2 = rightOne - leftOne;
        return std::max(p1, p2);
    }

    // 为了验证
    static vector<int> randomArray(int len, mt19937& rng) {
        vector<int> ans(len, 0);
        for (int i = 0; i < len; i++) {
            ans[i] = (int)(rng() % 2);
        }
        return ans;
    }

    // 为了验证
    static void mainTest() {
        int N = 500;
        int testTimes = 2000;
        mt19937 rng(20261211u);
        cout << "测试开始" << "\n";
        for (int i = 1; i <= testTimes; i++) {
            int n = (int)(rng() % N) + 2;
            vector<int> arr = randomArray(n, rng);
            int ans1 = len1(arr);
            int ans2 = len2(arr);
            if (ans1 != ans2) {
                cout << "出错了!" << "\n";
            }
            if (i % 100 == 0) {
                cout << "测试到第" << i << "组" << "\n";
            }
        }
        cout << "测试结束" << "\n";
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 的 main 是对数器（暴力 vs 结论，随机 2000 组），照搬
    Code06_LongestSameZerosOnes::mainTest();
    return 0;
}
#endif