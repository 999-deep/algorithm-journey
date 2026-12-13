// ============================================================
// 第 047 集【必备】一维差分与等差数列差分  ·  Code03_WaterHeight
// 题目：湖泊（洛谷 P5026）
//   n 个人落水，第 i 个人体积 v、落点 x，落水后水面按四个等差数列
//   向左右扩散；求 1~m 每个位置最终的水位高度。
// 题目链接：https://www.luogu.com.cn/problem/P5026
// 原文件  ：src/class047/Code03_WaterHeight.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_WaterHeight.cpp -o Code03
// 说明    ：ACM 模式，提交时把 struct 名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_WaterHeight {

    // 题目说了m <= 10^6，代表湖泊宽度
    // 这就是MAXN的含义，湖泊最大宽度的极限
    static const int MAXN = 1000001;

    // 数值保护，因为题目中v最大是10000
    // 所以左侧影响最远的位置到达了x - 3 * v + 1
    // 所以右侧影响最远的位置到达了x + 3 * v - 1
    // x如果是正式的位置(1~m)，那么左、右侧可能超过正式位置差不多30000的规模
    // 这就是OFFSET的含义
    static const int OFFSET = 30001;

    // 湖泊宽度是MAXN，是正式位置的范围
    // 左、右侧可能超过正式位置差不多OFFSET的规模
    // 所以准备一个长度为OFFSET + MAXN + OFFSET的数组
    // 这样一来，左侧影响最远的位置...右侧影响最远的位置，
    // 都可以被arr中的下标表示出来，就省去了很多越界讨论
    // 详细解释看set方法的注释
    inline static int arr[OFFSET + MAXN + OFFSET];

    inline static int n, m;

    static void fall(int v, int x) {
        set(x - 3 * v + 1, x - 2 * v, 1, v, 1);
        set(x - 2 * v + 1, x, v - 1, -v, -1);
        set(x + 1, x + 2 * v, -v + 1, v, 1);
        set(x + 2 * v + 1, x + 3 * v - 1, v - 1, 1, -1);
    }

    static void set(int l, int r, int s, int e, int d) {
        // 为了防止x - 3 * v + 1出现负数下标，进而有很多很烦的边界讨论
        // 所以任何位置，都加上一个较大的数字(OFFSET)
        // 这样一来，所有下标就都在0以上了，省去了大量边界讨论
        // 这就是为什么arr在初始化的时候要准备OFFSET + MAXN + OFFSET这么多的空间
        arr[l + OFFSET] += s;
        arr[l + 1 + OFFSET] += d - s;
        arr[r + 1 + OFFSET] -= d + e;
        arr[r + 2 + OFFSET] += e;
    }

    static void build() {
        for (int i = 1; i <= m + OFFSET; i++) {
            arr[i] += arr[i - 1];
        }
        for (int i = 1; i <= m + OFFSET; i++) {
            arr[i] += arr[i - 1];
        }
    }

};

#ifndef NO_MAIN
namespace {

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
    while (readInt(Code03_WaterHeight::n)) {
        if (!readInt(Code03_WaterHeight::m)) break;
        int n = Code03_WaterHeight::n;
        int m = Code03_WaterHeight::m;
        for (int i = 0, v, x; i < n; i++) {
            if (!readInt(v) || !readInt(x)) break;
            // v体积的朋友，在x处落水，修改差分数组
            Code03_WaterHeight::fall(v, x);
        }
        // 生成最终的水位数组
        Code03_WaterHeight::build();
        // 开始收集答案
        // 0...OFFSET这些位置是辅助位置，为了防止越界设计的
        // 从OFFSET+1开始往下数m个，才是正式的位置1...m
        // 打印这些位置，就是返回正式位置1...m的水位
        int start = Code03_WaterHeight::OFFSET + 1;
        printf("%d", Code03_WaterHeight::arr[start++]);
        for (int i = 2; i <= m; i++) {
            printf(" %d", Code03_WaterHeight::arr[start++]);
        }
        printf("\n");
    }
    return 0;
}
#endif