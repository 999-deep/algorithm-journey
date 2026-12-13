// ============================================================
// 第 022 集【必备】归并分治  ·  Code01_SmallSum2
// 题目：小和问题（同一道题的 C++ 版，与 Code01_SmallSum1 逻辑完全一样）
// 题目链接：https://www.nowcoder.com/practice/edfe05a1d45c4ea89101d936cac32469
// 原文件  ：src/class022/Code01_SmallSum2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SmallSum2.cpp -o Code01_SmallSum2
// 说明    ：原 java 文件本身没有可执行代码——它的正文就是一整段被注释掉的
//           C++ 实现（作者用来对照两门语言）。按规范「保留原注释与多版本实现」，
//           先把原注释原样保留，再把同一份代码落成可编译的结构体封装 + main。
//           ACM 模式，读到 EOF，每次读 n 再读 n 个数，输出一行小和。
// ============================================================

// ------------------- 以下为原 java 文件中的注释原文（逐字保留） -------------------
// 小和问题，C++版
// 测试链接 : https://www.nowcoder.com/practice/edfe05a1d45c4ea89101d936cac32469
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例

//#include <bits/stdc++.h>
//
//using namespace std;
//
//const int MAXN = 100001;
//int n;
//
//int arr[MAXN];
//int help[MAXN];
//
//long long merge(int l, int m, int r) {
//    long long ans = 0;
//    for (int j = m + 1, i = l, sum = 0; j <= r; j++) {
//        while (i <= m && arr[i] <= arr[j]) {
//            sum += arr[i++];
//        }
//        ans += sum;
//    }
//    int i = l, a = l, b = m + 1;
//    while (a <= m && b <= r) {
//        help[i++] = (arr[a] <= arr[b] ? arr[a++] : arr[b++]);
//    }
//    while (a <= m) {
//        help[i++] = arr[a++];
//    }
//    while (b <= r) {
//        help[i++] = arr[b++];
//    }
//    for (i = l; i <= r; i++) {
//        arr[i] = help[i];
//    }
//    return ans;
//}
//
//long long smallSum(int l, int r) {
//    if (l == r) {
//        return 0;
//    }
//    int m = (l + r) >> 1;
//    return smallSum(l, m) + smallSum(m + 1, r) + merge(l, m, r);
//}
//
//int main() {
//    ios::sync_with_stdio(false);
//    cin.tie(nullptr);
//    while (cin >> n) {
//        for (int i = 0; i < n; i++) {
//            cin >> arr[i];
//        }
//        cout << smallSum(0, n - 1) << '\n';
//    }
//    return 0;
//}
// ------------------- 原注释结束 -------------------

#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名（对应上面注释里那份全局变量版 C++ 的结构体封装）
struct Code01_SmallSum2 {

    static const int MAXN = 100001;

    inline static int n;
    inline static int arr[MAXN];
    inline static int help[MAXN];

    static long long merge(int l, int m, int r) {
        // 原注释版这里 sum 是 int；这里用 long long，防止大值累加溢出。
        long long ans = 0;
        long long sum = 0;
        int i = l;
        for (int j = m + 1; j <= r; j++) {
            while (i <= m && arr[i] <= arr[j]) {
                sum += arr[i++];
            }
            ans += sum;
        }
        i = l;
        int a = l, b = m + 1;
        while (a <= m && b <= r) {
            help[i++] = (arr[a] <= arr[b] ? arr[a++] : arr[b++]);
        }
        while (a <= m) {
            help[i++] = arr[a++];
        }
        while (b <= r) {
            help[i++] = arr[b++];
        }
        for (i = l; i <= r; i++) {
            arr[i] = help[i];
        }
        return ans;
    }

    static long long smallSum(int l, int r) {
        if (l == r) {
            return 0;
        }
        int m = (l + r) >> 1;
        return smallSum(l, m) + smallSum(m + 1, r) + merge(l, m, r);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code01_SmallSum2::n) {
        int n = Code01_SmallSum2::n;
        if (n <= 0) {   // 原注释版没处理 n<=0（会死递归），补个保护
            cout << 0 << '\n';
            continue;
        }
        for (int i = 0; i < n; i++) {
            cin >> Code01_SmallSum2::arr[i];
        }
        cout << Code01_SmallSum2::smallSum(0, n - 1) << '\n';
    }
    return 0;
}
#endif