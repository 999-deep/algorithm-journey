// ============================================================
// 第 030 集【必备】异或运算的骚操作  ·  Code05_DoubleNumber2
// 题目：只出现一次的数字 III（同一题的 C++ 写法版本）
//   数组中2种数出现奇数次、其余偶数次，返回这2个数。
// 题目链接：https://leetcode.cn/problems/single-number-iii/
// 原文件  ：src/class030/Code05_DoubleNumber2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_DoubleNumber2.cpp -o Code05_2
// 提交 LeetCode 时把结构体名 Code05_DoubleNumber2 改成 Solution
// 说明：原 java 文件整体是注释，里面就是这一版 C++ 代码，
//       这里把它落成可编译的实现，并保留原注释。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
// 原文件注释原文：
// 数组中有2种数出现了奇数次，其他的数都出现了偶数次
// 返回这2种出现了奇数次的数
// 测试链接 : https://leetcode.cn/problems/single-number-iii/
// 如下代码是C++版，直接提交可以通过，注意看代码中的注释
struct Code05_DoubleNumber2 {

    static vector<int> singleNumber(vector<int>& nums) {
        int eor1 = 0;
        for (int x : nums) {
            eor1 ^= x;
        }
        // 为什么这么写？自己去查！语言问题自己搞定
        // （C++ 里 -INT_MIN 是未定义行为，必须转到无符号再取负）
        unsigned int rightOne = (unsigned int) eor1 & (-(unsigned int) eor1);
        int a = 0;
        for (int x : nums) {
            if (((unsigned int) x & rightOne) == 0) {
                a ^= x;
            }
        }
        return { a, eor1 ^ a };
    }
};

#ifndef NO_MAIN
int main() {
    int n;
    while (cin >> n) {
        vector<int> nums(n);
        for (int i = 0; i < n; i++) cin >> nums[i];
        vector<int> ans = Code05_DoubleNumber2::singleNumber(nums);
        cout << ans[0] << " " << ans[1] << "\n";
    }
    return 0;
}
#endif

// 原 java 文件里被注释掉的提交版本（原样保留）：
//
//class Solution {
//public:
//    vector<int> singleNumber(vector<int>& nums) {
//        int eor1 = 0;
//        for (int x : nums) {
//            eor1 ^= x;
//        }
//        // 为什么这么写？自己去查！语言问题自己搞定
//        unsigned int rightOne = (unsigned int)eor1 & (-(unsigned int)eor1);
//        int a = 0;
//        for (int x : nums) {
//            if (((unsigned int)x & rightOne) == 0) {
//                a ^= x;
//            }
//        }
//        return {a, eor1 ^ a};
//    }
//};