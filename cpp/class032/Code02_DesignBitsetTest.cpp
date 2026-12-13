// ============================================================
// 第 032 集【必备】位图  ·  Code02_DesignBitsetTest
// 题目：2166. 设计位集（Design Bitset）
//   维护 n 个位，支持 fix(i) / unfix(i) / flip() 三个修改，
//   以及 all() / one() / count() / toString() 四个查询。
// 题目链接：https://leetcode-cn.com/problems/design-bitset/
// 原文件  ：src/class032/Code02_DesignBitsetTest.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_DesignBitsetTest.cpp -o Code02
// 说明    ：LeetCode 模式。提交时把内层 Bitset 提到顶层，类名就叫 Bitset
//           （LeetCode 这题要求的类名就是 Bitset，不是 Solution）。
//           下面补的 main 只供本地手动验证，提交时整段删掉。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_DesignBitsetTest {

    // 位图的实现
    // Bitset是一种能以紧凑形式存储位的数据结构
    // Bitset(int n) : 初始化n个位，所有位都是0
    // void fix(int i) : 将下标i的位上的值更新为1
    // void unfix(int i) : 将下标i的位上的值更新为0
    // void flip() : 翻转所有位的值
    // boolean all() : 是否所有位都是1
    // boolean one() : 是否至少有一位是1
    // int count() : 返回所有位中1的数量
    // String toString() : 返回所有位的状态
    struct Bitset {

        // 原 java：private int[] set
        vector<int> set;
        // 原 java：private final int size
        const int size;
        int zeros;
        int ones;
        bool reverse;

        // java 的 final 成员在 C++ 里是 const 成员，只能在初始化列表里赋值
        Bitset(int n) : size(n) {
            set.assign((n + 31) / 32, 0);
            zeros = n;
            ones = 0;
            reverse = false;
        }

        // 把i这个数字加入到位图
        void fix(int i) {
            int index = i / 32;
            int bit = i % 32;
            if (!reverse) {
                // 位图所有位的状态，维持原始含义
                // 0 : 不存在
                // 1 : 存在
                // 原 java 是 1 << bit；bit 可能取到 31，C++ 里 int 左移 31 位是
                // 未定义行为，所以统一写成 (int)(1u << bit)，位模式与 java 一致。
                if ((set[index] & (int)(1u << bit)) == 0) {
                    zeros--;
                    ones++;
                    set[index] |= (int)(1u << bit);
                }
            } else {
                // 位图所有位的状态，翻转了
                // 0 : 存在
                // 1 : 不存在
                if ((set[index] & (int)(1u << bit)) != 0) {
                    zeros--;
                    ones++;
                    set[index] ^= (int)(1u << bit);
                }
            }
        }

        // 把i这个数字从位图中移除
        void unfix(int i) {
            int index = i / 32;
            int bit = i % 32;
            if (!reverse) {
                if ((set[index] & (int)(1u << bit)) != 0) {
                    ones--;
                    zeros++;
                    set[index] ^= (int)(1u << bit);
                }
            } else {
                if ((set[index] & (int)(1u << bit)) == 0) {
                    ones--;
                    zeros++;
                    set[index] |= (int)(1u << bit);
                }
            }
        }

        void flip() {
            reverse = !reverse;
            int tmp = zeros;
            zeros = ones;
            ones = tmp;
        }

        bool all() {
            return ones == size;
        }

        bool one() {
            return ones > 0;
        }

        int count() {
            return ones;
        }

        string toString() {
            string builder;
            for (int i = 0, k = 0, number, status; i < size; k++) {
                number = set[k];
                for (int j = 0; j < 32 && i < size; j++, i++) {
                    // 原 java 是算术右移再 & 1，这里转 unsigned 做逻辑右移，
                    // 结果完全相同，避免对负数右移的实现定义行为。
                    status = ((unsigned)number >> j) & 1;
                    status ^= reverse ? 1 : 0;
                    builder.push_back((char)('0' + status));
                }
            }
            return builder;
        }

    };
};

#ifndef NO_MAIN
// 本地手动验证入口（LeetCode 提交时删掉）：
//   第一行 n，随后每行一个操作：fix i / unfix i / flip / all / one / count / str
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    if (!(cin >> n)) {
        return 0;
    }
    Code02_DesignBitsetTest::Bitset bitSet(n);
    string op;
    while (cin >> op) {
        if (op == "fix") {
            int i;
            cin >> i;
            bitSet.fix(i);
        } else if (op == "unfix") {
            int i;
            cin >> i;
            bitSet.unfix(i);
        } else if (op == "flip") {
            bitSet.flip();
        } else if (op == "all") {
            cout << (bitSet.all() ? "true" : "false") << '\n';
        } else if (op == "one") {
            cout << (bitSet.one() ? "true" : "false") << '\n';
        } else if (op == "count") {
            cout << bitSet.count() << '\n';
        } else if (op == "str") {
            cout << bitSet.toString() << '\n';
        }
    }
    return 0;
}
#endif