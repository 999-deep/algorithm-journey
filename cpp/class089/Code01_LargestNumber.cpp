// ============================================================
// 第 089 集【必备】贪心经典题目专题1  ·  Code01_LargestNumber
// 题目：最大数（Largest Number）
//   给定一组非负整数 nums，重新排列每个数的顺序（每个数不可拆分），
//   使之组成一个最大的整数。
// 题目链接：https://leetcode.cn/problems/largest-number/
// 原文件  ：src/class089/Code01_LargestNumber.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_LargestNumber.cpp -o Code01
// ============================================================
// 【说明】
// 原文件里有两套东西：
//   1) way1 / way2 / f：把一组“字符串”拼起来形成字典序最小的结果，
//      用来演示「全排列暴力 vs 排序贪心」，main 里是这两者的对数器；
//   2) largestNumber：真正的 LeetCode 最大数（按 a+b > b+a 排序）。
// 两者排序方向相反，注释按原样保留，不要混用。
// 【提交格式】LeetCode 的 C++ 提交要求类名是 Solution；
// 本文件要能被 tests.cpp include，所以主类保留原名，
// 提交时把 Code01_LargestNumber 改成 Solution 即可。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_LargestNumber {

    // strs中全是非空字符串，要把所有字符串拼接起来，形成字典序最小的结果
    // 暴力方法
    // 为了验证
    // 生成所有可能的排列
    // 其中选出字典序最小的结果
    static string way1(vector<string> strs) {
        vector<string> ans;
        f(strs, 0, ans);
        sort(ans.begin(), ans.end());
        return ans[0];
    }

    // 全排列代码，讲解038，常见经典递归过程解析
    static void f(vector<string>& strs, int i, vector<string>& ans) {
        if (i == (int)strs.size()) {
            string path;
            for (const string& s : strs) {
                path += s;
            }
            ans.push_back(path);
        } else {
            for (int j = i; j < (int)strs.size(); j++) {
                swap(strs, i, j);
                f(strs, i + 1, ans);
                swap(strs, i, j);
            }
        }
    }

    // 原 Java 的静态 swap，这里显式用 类名::swap 调用，
    // 避免和 std::swap 的名字查找纠缠。
    static void swap(vector<string>& strs, int i, int j) {
        string tmp = strs[i];
        strs[i] = strs[j];
        strs[j] = tmp;
    }

    // strs中全是非空字符串，要把所有字符串拼接起来，形成字典序最小的结果
    // 正式方法
    // 时间复杂度O(n*logn)
    static string way2(vector<string> strs) {
        sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
            return a + b < b + a;
        });
        string path;
        for (int i = 0; i < (int)strs.size(); i++) {
            path += strs[i];
        }
        return path;
    }

    // 为了验证
    // 生成长度1~n的随机字符串数组
    static vector<string> randomStringArray(int n, int m, int v) {
        vector<string> ans(rnd(n) + 1);
        for (int i = 0; i < (int)ans.size(); i++) {
            ans[i] = randomString(m, v);
        }
        return ans;
    }

    // 为了验证
    // 生成长度1~m，字符种类有v种，随机字符串
    static string randomString(int m, int v) {
        int len = rnd(m) + 1;
        string ans(len, ' ');
        for (int i = 0; i < len; i++) {
            ans[i] = (char)('a' + rnd(v));
        }
        return ans;
    }

    // 测试链接 : https://leetcode.cn/problems/largest-number/
    static string largestNumber(vector<int>& nums) {
        int n = nums.size();
        vector<string> strs(n);
        for (int i = 0; i < n; i++) {
            strs[i] = to_string(nums[i]);
        }
        sort(strs.begin(), strs.end(), [](const string& a, const string& b) {
            // Java: (a, b) -> (b + a).compareTo(a + b)
            // 返回负数表示 a 排在 b 前面，等价于 a + b > b + a
            return a + b > b + a;
        });
        if (strs[0] == "0") {
            return "0";
        }
        string path;
        for (const string& s : strs) {
            path += s;
        }
        return path;
    }

    // 对数器用的随机源（C++ 版没有 Math.random，这里用一个固定的 mt19937）
    static int rnd(int bound) {
        static mt19937 gen(20251211u);
        return (int)(gen() % bound);
    }
};

#ifndef NO_MAIN
// 原 Java 的 main，为了验证的对数器
int main() {
    int n = 8;  // 数组中最多几个字符串
    int m = 5;  // 字符串长度最大多长
    int v = 4;  // 字符的种类有几种
    int testTimes = 2000;
    cout << "测试开始" << endl;
    for (int i = 1; i <= testTimes; i++) {
        vector<string> strs = Code01_LargestNumber::randomStringArray(n, m, v);
        string ans1 = Code01_LargestNumber::way1(strs);
        string ans2 = Code01_LargestNumber::way2(strs);
        if (ans1 != ans2) {
            // 如果出错了
            // 可以增加打印行为找到一组出错的例子
            // 然后去debug
            cout << "出错了！" << endl;
        }
        if (i % 100 == 0) {
            cout << "测试到第" << i << "组" << endl;
        }
    }
    cout << "测试结束" << endl;
    // 额外给一个 LeetCode 样例，方便单独运行时肉眼检查
    vector<int> demo = {3, 30, 34, 5, 9};
    cout << Code01_LargestNumber::largestNumber(demo) << endl;
    return 0;
}
#endif

