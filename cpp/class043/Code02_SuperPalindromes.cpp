// ============================================================
// 第 043 集【必备】根据数据量猜解法的技巧-天字第一号重要技巧
//   ·  Code02_SuperPalindromes
// 题目：超级回文数的数目（java 版，枚举 + 打表两个版本）
//   如果一个正整数自身是回文数，而且它也是一个回文数的平方，那么我们称这个数为超级回文数。
//   给定两个正整数 L 和 R（以字符串形式表示），返回 [L, R] 中的超级回文数的数目。
// 题目链接：https://leetcode.cn/problems/super-palindromes/
// 原文件  ：src/class043/Code02_SuperPalindromes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SuperPalindromes.cpp -o Code02
// 说明    ：LeetCode 模式，提交时把类名 Code02_SuperPalindromes 改成 Solution。
//           两个版本：
//             superpalindromesInRange1 —— 枚举「回文种子」生成回文根，边生成边判，
//                                         10^18 -> 根 10^9 -> 种子 10^5，枚举量很小；
//             superpalindromesInRange2 —— 把 1 里枚举出来的答案直接打表，O(表长)。
//           main 是原 java 的 collect() 程序，用来重新生成 record 表（不是提交内容）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
// 提交 LeetCode 时把下面的 struct 名 Code02_SuperPalindromes 改成 Solution 即可
struct Code02_SuperPalindromes {

    // [left, right]有多少超级回文数
    // 返回数量
    static int superpalindromesInRange1(const string& left, const string& right) {
        long long l = stoll(left);
        long long r = stoll(right);
        // l....r  long
        // x根号，范围limit
        long long limit = (long long) sqrt((double) r);
        // seed : 枚举量很小，10^18 -> 10^9 -> 10^5
        // seed : 奇数长度回文、偶数长度回文
        long long seed = 1;
        // num : 根号x，num^2 -> x
        long long num = 0;
        int ans = 0;
        do {
            //  seed生成偶数长度回文数字
            // 123 -> 123321
            num = evenEnlarge(seed);
            // C++ 注意：原 java 的 long 溢出会回绕（不报错但值不可信），C++ 有符号溢出是 UB，
            // 这里用 __int128 承接平方，超过 r 的直接跳过，等价于「不在范围内」。
            __int128 sq = (__int128) num * num;
            if (sq <= (__int128) r && check((long long) sq, l, r)) {
                ans++;
            }
            //  seed生成奇数长度回文数字
            // 123 -> 12321
            num = oddEnlarge(seed);
            sq = (__int128) num * num;
            if (sq <= (__int128) r && check((long long) sq, l, r)) {
                ans++;
            }
            // 123 -> 124 -> 125
            seed++;
        } while (num < limit);
        return ans;
    }

    // 根据种子扩充到偶数长度的回文数字并返回
    static long long evenEnlarge(long long seed) {
        long long ans = seed;
        while (seed != 0) {
            ans = ans * 10 + seed % 10;
            seed /= 10;
        }
        return ans;
    }

    // 根据种子扩充到奇数长度的回文数字并返回
    static long long oddEnlarge(long long seed) {
        long long ans = seed;
        seed /= 10;
        while (seed != 0) {
            ans = ans * 10 + seed % 10;
            seed /= 10;
        }
        return ans;
    }

    // 判断ans是不是属于[l,r]范围的回文数
    static bool check(long long ans, long long l, long long r) {
        return ans >= l && ans <= r && isPalindrome(ans);
    }

    // 验证long类型的数字num，是不是回文数字
    static bool isPalindrome(long long num) {
        long long offset = 1;
        // 注意这么写是为了防止溢出
        while (num / offset >= 10) {
            offset *= 10;
        }
        // num    : 52725
        // offset : 10000
        // 首尾判断
        while (num != 0) {
            if (num / offset != num % 10) {
                return false;
            }
            num = (num % offset) / 10;
            offset /= 100;
        }
        return true;
    }

    // 打表的方法
    // 必然最优解
    // 连二分都懒得用
    static int superpalindromesInRange2(const string& left, const string& right) {
        long long l = stoll(left);
        long long r = stoll(right);
        int n = recordSize();
        int i = 0;
        for (; i < n; i++) {
            if (record[i] >= l) {
                break;
            }
        }
        int j = n - 1;
        for (; j >= 0; j--) {
            if (record[j] <= r) {
                break;
            }
        }
        return j - i + 1;
    }

    // 原 java 的 record.length
    static int recordSize() {
        return (int) (sizeof(record) / sizeof(record[0]));
    }

    // 原 java：long[] record = new long[] { 1L, 4L, ... }
    // C++ 里 64 位字面量要用 LL 后缀（Windows 上 long 是 32 位）
    inline static const long long record[] = {
            1LL,
            4LL,
            9LL,
            121LL,
            484LL,
            10201LL,
            12321LL,
            14641LL,
            40804LL,
            44944LL,
            1002001LL,
            1234321LL,
            4008004LL,
            100020001LL,
            102030201LL,
            104060401LL,
            121242121LL,
            123454321LL,
            125686521LL,
            400080004LL,
            404090404LL,
            10000200001LL,
            10221412201LL,
            12102420121LL,
            12345654321LL,
            40000800004LL,
            1000002000001LL,
            1002003002001LL,
            1004006004001LL,
            1020304030201LL,
            1022325232201LL,
            1024348434201LL,
            1210024200121LL,
            1212225222121LL,
            1214428244121LL,
            1232346432321LL,
            1234567654321LL,
            4000008000004LL,
            4004009004004LL,
            100000020000001LL,
            100220141022001LL,
            102012040210201LL,
            102234363432201LL,
            121000242000121LL,
            121242363242121LL,
            123212464212321LL,
            123456787654321LL,
            400000080000004LL,
            10000000200000001LL,
            10002000300020001LL,
            10004000600040001LL,
            10020210401202001LL,
            10022212521222001LL,
            10024214841242001LL,
            10201020402010201LL,
            10203040504030201LL,
            10205060806050201LL,
            10221432623412201LL,
            10223454745432201LL,
            12100002420000121LL,
            12102202520220121LL,
            12104402820440121LL,
            12122232623222121LL,
            12124434743442121LL,
            12321024642012321LL,
            12323244744232321LL,
            12343456865434321LL,
            12345678987654321LL,
            40000000800000004LL,
            40004000900040004LL,
            1000000002000000001LL,
            1000220014100220001LL,
            1002003004003002001LL,
            1002223236323222001LL,
            1020100204020010201LL,
            1020322416142230201LL,
            1022123226223212201LL,
            1022345658565432201LL,
            1210000024200000121LL,
            1210242036302420121LL,
            1212203226223022121LL,
            1212445458545442121LL,
            1232100246420012321LL,
            1232344458544432321LL,
            1234323468643234321LL,
            4000000008000000004LL
    };

    // 打表程序：枚举出 [1, Long.MAX_VALUE] 内所有超级回文数，排好序返回
    static vector<long long> collect() {
        long long l = 1;
        long long r = LLONG_MAX;
        long long limit = (long long) sqrt((double) r);
        long long seed = 1;
        long long enlarge = 0;
        vector<long long> ans;
        do {
            enlarge = evenEnlarge(seed);
            // 原 java 这里是 check(enlarge * enlarge, l, r)，long 乘法会溢出；
            // 这里用 __int128 判断，只在真值落在 [l, r] 内时才收进表
            __int128 sq = (__int128) enlarge * enlarge;
            if (sq <= (__int128) r && check((long long) sq, l, r)) {
                ans.push_back((long long) sq);
            }
            enlarge = oddEnlarge(seed);
            sq = (__int128) enlarge * enlarge;
            if (sq <= (__int128) r && check((long long) sq, l, r)) {
                ans.push_back((long long) sq);
            }
            seed++;
        } while (enlarge < limit);
        sort(ans.begin(), ans.end());
        return ans;
    }
};

#ifndef NO_MAIN
// 原 java 的 main：打印整张 record 表，并打印表长
int main() {
    vector<long long> ans = Code02_SuperPalindromes::collect();
    for (long long p : ans) {
        cout << p << "L," << "\n";
    }
    cout << "size : " << ans.size() << "\n";
    return 0;
}
#endif