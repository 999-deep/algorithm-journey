// ============================================================
// 第 052 集【必备】单调栈-上  ·  Code06_MonotonicStackLuogu
// 题目：单调栈模版（洛谷 P5788）
//   给定长度为 n 的数组，输出每个位置右边第一个严格大于它的位置（1 基），没有则 0。
// 题目链接：https://www.luogu.com.cn/problem/P5788
// 原文件  ：src/class052/Code06_MonotonicStackLuogu.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_MonotonicStackLuogu.cpp -o Code06
// 提交洛谷时把结构体名改成 Main（或直接用下面的 main）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_MonotonicStackLuogu {

    // 对应原 java 的 InputStream in = new BufferedInputStream(System.in)
    // 用 fread 缓冲实现同样的效果，且不会比 getchar 慢
    static const int BUFSZ = 1 << 16;
    inline static char buf[BUFSZ];
    inline static int bufLen = 0, bufPos = 0;

    static int readByte() {
        if (bufPos == bufLen) {
            bufLen = (int)fread(buf, 1, BUFSZ, stdin);
            bufPos = 0;
            if (bufLen <= 0) return -1;
        }
        return buf[bufPos++];
    }

    // 用如下的方式读数据其实并不推荐
    // 但是这道题特别卡空间
    // 需要这么读数据让内存开销最小
    // 一般笔试、比赛时不需要这么写
    static int nextInt() {
        int ch, sign = 1, ans = 0;
        do { ch = readByte(); } while (ch != -1 && !(ch >= '0' && ch <= '9') && ch != '-');
        if (ch == '-') { sign = -1; ch = readByte(); }
        while (ch >= '0' && ch <= '9') {
            ans = ans * 10 + ch - '0';
            ch = readByte();
        }
        return ans * sign;
    }
};

#ifndef NO_MAIN
int main() {
    int n = Code06_MonotonicStackLuogu::nextInt();
    // +1 是为了 1 基下标
    vector<int> arr(n + 1);
    for (int i = 1; i <= n; i++) {
        arr[i] = Code06_MonotonicStackLuogu::nextInt();
    }
    // 单调栈中保证 : 左 >= 右
    vector<int> stack(n + 1);
    int r = 0;
    // 注意，这里为了省空间，直接复用了arr
    // 比如一个位置x，如果从stack中弹出，并且是当前的i位置让其弹出的
    // 那么令arr[x] = i，也就是下面 arr[stack[--r]] = i 这行
    // 此时arr[x]不再表示原始数组x位置的值
    // 而去表示，原始数组中，x的右边，大于arr[x]，最近的位置
    // 也就是说，重新复用arr，让其变成答案数组
    // 为啥这么节省？为啥不单独弄一个答案数组
    // 没办法，不这么节省通过不了测试，空间卡的非常极限
    for (int i = 1; i <= n; i++) {
        while (r > 0 && arr[stack[r - 1]] < arr[i]) {
            arr[stack[--r]] = i;
        }
        stack[r++] = i;
    }
    while (r > 0) {
        arr[stack[--r]] = 0;
    }
    printf("%d", arr[1]);
    for (int i = 2; i <= n; i++) {
        printf(" %d", arr[i]);
    }
    printf("\n");
    return 0;
}
#endif