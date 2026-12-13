// ============================================================
// 第 030 集【必备】异或运算的骚操作  ·  Code02_GetMaxWithoutJudge
// 题目：不用任何判断语句和比较操作，返回两个数的最大值
//   用符号位拼出 returnA/returnB 两个 0/1 系数，再线性组合出答案。
// 题目链接：https://www.nowcoder.com/practice/d2707eaf98124f1e8f1d9c18ad487f76
// 原文件  ：src/class030/Code02_GetMaxWithoutJudge.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_GetMaxWithoutJudge.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_GetMaxWithoutJudge {

    // 必须保证n一定是0或者1
    // 0变1，1变0
    static int flip(int n) {
        return n ^ 1;
    }

    // 非负数返回1
    // 负数返回0
    static int sign(int n) {
        // Java 的 >>> 是无符号右移，C++ 里必须先转 unsigned 再右移
        return flip((unsigned int) n >> 31);
    }

    // 有溢出风险的实现
    static int getMax1(int a, int b) {
        int c = a - b;
        // c非负，returnA -> 1
        // c非负，returnB -> 0
        // c负数，returnA -> 0
        // c负数，returnB -> 1
        int returnA = sign(c);
        int returnB = flip(returnA);
        return a * returnA + b * returnB;
    }

    // 没有任何问题的实现
    static int getMax2(int a, int b) {
        // c可能是溢出的
        int c = a - b;
        // a的符号
        int sa = sign(a);
        // b的符号
        int sb = sign(b);
        // c的符号
        int sc = sign(c);
        // 判断A和B，符号是不是不一样，如果不一样diffAB=1，如果一样diffAB=0
        int diffAB = sa ^ sb;
        // 判断A和B，符号是不是一样，如果一样sameAB=1，如果不一样sameAB=0
        int sameAB = flip(diffAB);
        int returnA = diffAB * sa + sameAB * sc;
        int returnB = flip(returnA);
        return a * returnA + b * returnB;
    }
};

#ifndef NO_MAIN
int main() {
    int a = INT_MIN;
    int b = INT_MAX;
    // getMax1方法会错误，因为溢出
    cout << Code02_GetMaxWithoutJudge::getMax1(a, b) << "\n";
    // getMax2方法永远正确
    cout << Code02_GetMaxWithoutJudge::getMax2(a, b) << "\n";
    return 0;
}
#endif

// 以下代码是C++版本，去掉注释之后，提交可以通过
// 测试链接 : https://www.nowcoder.com/practice/d2707eaf98124f1e8f1d9c18ad487f76
//
//#include <bits/stdc++.h>
//
//using namespace std;
//
//class Solution {
//public:
//    static int flip(int n) {
//        return n ^ 1;
//    }
//
//    static int sign(int n) {
//        return flip((uint32_t) n >> 31);
//    }
//
//    static int getMax(int a, int b) {
//        uint32_t c = (uint32_t) a - (uint32_t) b;
//        int sa = sign(a);
//        int sb = sign(b);
//        int sc = flip(c >> 31);
//        int diffAB = sa ^ sb;
//        int sameAB = flip(diffAB);
//        int returnA = diffAB * sa + sameAB * sc;
//        int returnB = flip(returnA);
//        return a * returnA + b * returnB;
//    }
//};