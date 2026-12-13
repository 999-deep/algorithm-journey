// ============================================================
// 第 047 集【必备】一维差分与等差数列差分  ·  Code02_ArithmeticSequenceDifference
// 题目：三步必杀（洛谷 P4231）
//   一开始 1~n 上都是 0，m 次操作 (l, r, s, e, d)：
//   在 l~r 上依次加上首项 s、末项 e、公差 d 的等差数列；
//   全部做完后输出 1~n 的异或和与最大值。
// 题目链接：https://www.luogu.com.cn/problem/P4231
// 原文件  ：src/class047/Code02_ArithmeticSequenceDifference.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_ArithmeticSequenceDifference.cpp -o Code02
// 说明    ：ACM 模式，提交时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code02_ArithmeticSequenceDifference {

    static const int MAXN = 10000005;

    // 二阶差分会累加到 1e14 量级，必须用 long long
    inline static long long arr[MAXN];

    inline static int n, m;

    static void set(int l, int r, int s, int e, int d) {
        arr[l] += s;
        arr[l + 1] += d - s;
        arr[r + 1] -= d + e;
        arr[r + 2] += e;
    }

    static void build() {
        for (int i = 1; i <= n; i++) {
            arr[i] += arr[i - 1];
        }
        for (int i = 1; i <= n; i++) {
            arr[i] += arr[i - 1];
        }
    }

};

#ifndef NO_MAIN
namespace {

// 手写 fread 快读，替代原 Java 的 StreamTokenizer
const int BUFSZ = 1 << 16;
char buf[BUFSZ];
int bufLen = 0, bufPos = 0;

inline int readChar() {
    if (bufPos == bufLen) {
        bufLen = (int)fread(buf, 1, BUFSZ, stdin);
        bufPos = 0;
        if (bufLen <= 0) return -1;
    }
    return buf[bufPos++];
}

inline bool readInt(int& x) {
    int c = readChar();
    while (c != -1 && (c < '0' || c > '9') && c != '-') c = readChar();
    if (c == -1) return false;
    bool neg = false;
    if (c == '-') { neg = true; c = readChar(); }
    long long v = 0;
    while (c >= '0' && c <= '9') {
        v = v * 10 + (c - '0');
        c = readChar();
    }
    x = (int)(neg ? -v : v);
    return true;
}

} // namespace

int main() {
    while (readInt(Code02_ArithmeticSequenceDifference::n)) {
        if (!readInt(Code02_ArithmeticSequenceDifference::m)) break;
        int n = Code02_ArithmeticSequenceDifference::n;
        int m = Code02_ArithmeticSequenceDifference::m;
        for (int i = 0, l, r, s, e; i < m; i++) {
            if (!readInt(l) || !readInt(r) || !readInt(s) || !readInt(e)) break;
            // 防御：l == r 时原版 (e - s) / (r - l) 会除零；单点区间公差记 0
            int d = (r == l) ? 0 : (e - s) / (r - l);
            Code02_ArithmeticSequenceDifference::set(l, r, s, e, d);
        }
        Code02_ArithmeticSequenceDifference::build();
        long long mx = 0, xr = 0;
        for (int i = 1; i <= n; i++) {
            mx = max(mx, Code02_ArithmeticSequenceDifference::arr[i]);
            xr ^= Code02_ArithmeticSequenceDifference::arr[i];
        }
        printf("%lld %lld\n", xr, mx);
    }
    return 0;
}
#endif