// ============================================================
// 第 072 集【必备】最长递增子序列问题与扩展  ·  Code05_LongestNoDecreaseModifyKSubarray
// 题目：有一次修改机会的最长不下降子序列（洛谷 P8776 / 蓝桥杯）
//   给定长度 n 的数组 arr 和整数 k，只有一次机会把连续 k 个数全改成同一个
//   任意值（也可以不用），返回最长不下降子序列长度。
//   1 <= k, n <= 10^5，1 <= arr[i] <= 10^6。
// 题目链接：https://www.luogu.com.cn/problem/P8776
// 原文件  ：src/class072/Code05_LongestNoDecreaseModifyKSubarray.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_LongestNoDecreaseModifyKSubarray.cpp -o Code05
// 说明    ：ACM 模式，多组数据读到 EOF；提交时把 struct 名改成 Main。
//           与 Java 的一处差异：Java 允许字段和方法同名（int[] right 与 right()），
//           C++ 同一作用域不允许，故把方法 right() 改名为 buildRight()，数组名仍叫 right。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 有一次修改机会的最长不下降子序列
// 给定一个长度为n的数组arr，和一个整数k
// 只有一次机会可以将其中连续的k个数全修改成任意一个值
// 这次机会你可以用也可以不用，请返回最长不下降子序列长度
// 1 <= k, n <= 10^5
// 1 <= arr[i] <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P8776
// 请同学们务必参考如下代码中关于输入、输出的处理
// 这是输入输出处理效率很高的写法
// 提交以下的所有代码，并把主类名改成"Main"，可以直接通过

// 保留原 Java 类名
struct Code05_LongestNoDecreaseModifyKSubarray {

    static const int MAXN = 100001;

    inline static int arr[MAXN];

    inline static int right[MAXN];

    inline static int ends[MAXN];

    inline static int n, k;

    static int compute() {
        buildRight();
        int len = 0;
        int ans = 0;
        for (int i = 0, j = k, find, left; j < n; i++, j++) {
            find = bs2(len, arr[j]);
            left = find == -1 ? len : find;
            ans = max(ans, left + k + right[j]);
            find = bs2(len, arr[i]);
            if (find == -1) {
                ends[len++] = arr[i];
            } else {
                ends[find] = arr[i];
            }
        }
        ans = max(ans, len + k);
        return ans;
    }

    // 生成辅助数组right
    // right[j] :
    // 一定以arr[j]做开头的情况下，arr[j...]上最长不下降子序列长度是多少
    // 关键逻辑 :
    // 一定以arr[i]做开头的情况下，arr[i...]上最长不下降子序列
    // 就是！从n-1出发来看(从右往左遍历)，以arr[i]做结尾的情况下的最长不上升子序列
    static void buildRight() {
        int len = 0;
        for (int i = n - 1, find; i >= 0; i--) {
            find = bs1(len, arr[i]);
            if (find == -1) {
                ends[len++] = arr[i];
                right[i] = len;
            } else {
                ends[find] = arr[i];
                right[i] = find + 1;
            }
        }
    }

    // 求最长不上升子序列长度的二分
    // ends[0...len-1]是降序的，找到<num的最左位置
    // 不存在返回-1
    static int bs1(int len, int num) {
        int l = 0, r = len - 1, m, ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (ends[m] < num) {
                ans = m;
                r = m - 1;
            } else {
                l = m + 1;
            }
        }
        return ans;
    }

    // 求最长不下降子序列长度的二分
    // ends[0...len-1]是升序的，找到>num的最左位置
    // 不存在返回-1
    static int bs2(int len, int num) {
        int l = 0, r = len - 1, m, ans = -1;
        while (l <= r) {
            m = (l + r) / 2;
            if (ends[m] > num) {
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
int main() {
    // 原 java 用 StreamTokenizer + while (nextToken != TT_EOF) 支持多组数据，
    // 这里用关同步的 cin，while (cin >> n) 等价
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_LongestNoDecreaseModifyKSubarray;
    while (cin >> C::n) {
        cin >> C::k;
        for (int i = 0; i < C::n; i++) cin >> C::arr[i];
        if (C::k >= C::n) {
            cout << C::n << '\n';
        } else {
            cout << C::compute() << '\n';
        }
    }
    return 0;
}
#endif