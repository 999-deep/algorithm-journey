// ============================================================
// 第 019 集【必备】算法笔试中处理输入和输出  ·  Code04_ReadByLine
// 题目：按行读数据（A+B(7) 那类没有给定数据规模的题）
//   每行若干个整数，求这一行的和并输出；一直读到文件结束。
// 题目链接：https://www.nowcoder.com/exam/test/70070648/detail?pid=27976983
// 原文件  ：src/class019/Code04_ReadByLine.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_ReadByLine.cpp -o Code04
//
// 说明：输入没有给定数据规模，只能按行读，再自己切分出数据来计算。
//       提交时把类名改成 Main 即可（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_ReadByLine {

    inline static string line;

    inline static vector<string> parts;

    inline static int sum;

    // 把「切分一行 + 求和」抽出来，方便 tests.cpp 对拍；main 的逻辑不变。
    // 原版用 line.split(" ") 只按单个空格切，这里用 istringstream 按任意空白切，
    // 遇到多个连续空格也不会切出空串（原版会切出空串，Integer.valueOf 会抛异常）。
    static int sumOfLine(const string& s) {
        istringstream in(s);
        parts.clear();
        string token;
        while (in >> token) {
            parts.push_back(token);
        }
        sum = 0;
        for (const string& num : parts) {
            sum += stoi(num);
        }
        return sum;
    }

    // 原 Java main 的输入输出逻辑
    static void solve() {
        while (getline(cin, line)) {
            cout << sumOfLine(line) << '\n';
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code04_ReadByLine::solve();
    return 0;
}
#endif