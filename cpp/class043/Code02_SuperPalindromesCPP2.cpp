// ============================================================
// 第 043 集【必备】根据数据量猜解法的技巧-天字第一号重要技巧
//   ·  Code02_SuperPalindromesCPP2
// 题目：超级回文数的数目（C++ 版本二，对应 superpalindromesInRange2 打表）
//   如果一个正整数自身是回文数，而且它也是一个回文数的平方，那么我们称这个数为超级回文数。
//   给定两个正整数 L 和 R（以字符串形式表示），返回 [L, R] 中的超级回文数的数目。
// 题目链接：https://leetcode.cn/problems/super-palindromes/
// 原文件  ：src/class043/Code02_SuperPalindromesCPP2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SuperPalindromesCPP2.cpp -o CPP2
// 说明    ：原 java 文件整个文件都是注释（课上给的、可直接提交的 C++ 代码），
//           这里把注释里的 class Solution 还原成可编译的 struct，逻辑一字未改；
//           提交 LeetCode 时把 struct 名 Code02_SuperPalindromesCPP2 改成 Solution。
//           如下实现是课上讲的 superpalindromesInRange2 方法的 C++ 版本，提交如下代码可以直接通过。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 提交 LeetCode 时把下面的 struct 名改成 Solution 即可
struct Code02_SuperPalindromesCPP2 {

public:
    static int superpalindromesInRange(const string& left, const string& right) {
        long long l = stoll(left);
        long long r = stoll(right);
        int n = (int) record.size();
        int i = 0;
        while (i < n && record[i] < l) {
            i++;
        }
        int j = n - 1;
        while (j >= 0 && record[j] > r) {
            j--;
        }
        return (j >= i) ? (j - i + 1) : 0;
    }

    // 表长 / 取表项：原 java 是 record.length 和 record[i]，
    // 这里把 record 保持 private，另外开两个只读入口给本集 tests.cpp 用
    static int recordSize() {
        return (int) record.size();
    }

    static long long recordAt(int i) {
        return record[i];
    }

private:
    // 原 java 的 long[]，C++ 里 64 位字面量用 LL 后缀
    inline static const vector<long long> record = {
        1LL, 4LL, 9LL, 121LL, 484LL, 10201LL, 12321LL, 14641LL, 40804LL, 44944LL,
        1002001LL, 1234321LL, 4008004LL, 100020001LL, 102030201LL, 104060401LL,
        121242121LL, 123454321LL, 125686521LL, 400080004LL, 404090404LL,
        10000200001LL, 10221412201LL, 12102420121LL, 12345654321LL,
        40000800004LL, 1000002000001LL, 1002003002001LL, 1004006004001LL,
        1020304030201LL, 1022325232201LL, 1024348434201LL, 1210024200121LL,
        1212225222121LL, 1214428244121LL, 1232346432321LL, 1234567654321LL,
        4000008000004LL, 4004009004004LL, 100000020000001LL, 100220141022001LL,
        102012040210201LL, 102234363432201LL, 121000242000121LL,
        121242363242121LL, 123212464212321LL, 123456787654321LL,
        400000080000004LL, 10000000200000001LL, 10002000300020001LL,
        10004000600040001LL, 10020210401202001LL, 10022212521222001LL,
        10024214841242001LL, 10201020402010201LL, 10203040504030201LL,
        10205060806050201LL, 10221432623412201LL, 10223454745432201LL,
        12100002420000121LL, 12102202520220121LL, 12104402820440121LL,
        12122232623222121LL, 12124434743442121LL, 12321024642012321LL,
        12323244744232321LL, 12343456865434321LL, 12345678987654321LL,
        40000000800000004LL, 40004000900040004LL, 1000000002000000001LL,
        1000220014100220001LL, 1002003004003002001LL, 1002223236323222001LL,
        1020100204020010201LL, 1020322416142230201LL, 1022123226223212201LL,
        1022345658565432201LL, 1210000024200000121LL, 1210242036302420121LL,
        1212203226223022121LL, 1212445458545442121LL, 1232100246420012321LL,
        1232344458544432321LL, 1234323468643234321LL, 4000000008000000004LL
    };
};

#ifndef NO_MAIN
// 原 java 没有 main（LeetCode 模式）。这里补一个最小自测入口，不参与提交。
int main() {
    string l, r;
    while (cin >> l >> r) {
        cout << Code02_SuperPalindromesCPP2::superpalindromesInRange(l, r) << "\n";
    }
    return 0;
}
#endif