// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code05_MoDelUndo1
// 题目：只删回滚莫队入门题（区间 mex）· 洛谷 P4137
//   给定长度 n 的数组，m 条查询 l r：arr[l..r] 中没有出现过的最小自然数，
//   注意 0 是自然数。0 <= n、m、arr[i] <= 2 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P4137
// 原文件  ：src/class177/Code05_MoDelUndo1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MoDelUndo1.cpp -o Code05_MoDelUndo1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           本题最优解是主席树（讲解158 题目2），这里是回滚莫队做法：
//           初始窗口是整段 1..n，只删不增，删到某个数 cnt 变 0 时 mex 只能变小。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 只删回滚莫队入门题，java版
// 本题最优解为主席树，讲解158，题目2，已经讲述
// 给定一个长度为n的数组arr，一共有m条查询，格式如下
// 查询 l r : 打印arr[l..r]内没有出现过的最小自然数，注意0是自然数
// 0 <= n、m、arr[i] <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4137

// 保留原 Java 类名
struct Code05_MoDelUndo1 {

    static const int MAXN = 200001;

    static const int MAXB = 501;

    inline static int n, m;

    inline static int arr[MAXN];

    struct Query {
        int l, r, id;
    };

    inline static Query query[MAXN];

    inline static int blen, bnum;

    inline static int bi[MAXN];

    inline static int bl[MAXB];

    inline static int cnt[MAXN];

    inline static int mex;

    inline static int ans[MAXN];

    // 只删回滚莫队经典排序
    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        return a.r > b.r;
    }

    static void del(int num) {
        if (--cnt[num] == 0) {
            mex = min(mex, num);
        }
    }

    static void add(int num) {
        cnt[num]++;
    }

    static void compute() {
        for (int i = 1; i <= n; i++) {
            cnt[arr[i]]++;
        }
        mex = 0;
        while (cnt[mex] != 0) {
            mex++;
        }
        int winl = 1, winr = n;
        for (int block = 1, qi = 1; block <= bnum && qi <= m; block++) {
            while (winl < bl[block]) {
                del(arr[winl++]);
            }
            int beforeJob = mex;
            for (; qi <= m && bi[query[qi].l] == block; qi++) {
                int jobl = query[qi].l;
                int jobr = query[qi].r;
                int id = query[qi].id;
                while (winr > jobr) {
                    del(arr[winr--]);
                }
                int backup = mex;
                while (winl < jobl) {
                    del(arr[winl++]);
                }
                ans[id] = mex;
                mex = backup;
                while (winl > bl[block]) {
                    add(arr[--winl]);
                }
            }
            while (winr < n) {
                add(arr[++winr]);
            }
            mex = beforeJob;
        }
    }

    static void prepare() {
        blen = (int) sqrt(n);
        bnum = (n + blen - 1) / blen;
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= bnum; i++) {
            bl[i] = (i - 1) * blen + 1;
        }
        sort(query + 1, query + m + 1, QueryCmp);
    }

    // 读写工具类
    struct FastReader {
        static const int BUFFER_SIZE = 1 << 16;
        char buffer[BUFFER_SIZE];
        int ptr = 0, len = 0;

        int readByte() {
            if (ptr >= len) {
                len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
                ptr = 0;
                if (len <= 0) {
                    return -1;
                }
            }
            return (unsigned char) buffer[ptr++];
        }

        int nextInt() {
            int c;
            do {
                c = readByte();
            } while (c != -1 && c <= ' ');
            bool neg = false;
            if (c == '-') {
                neg = true;
                c = readByte();
            }
            int val = 0;
            while (c != -1 && c > ' ') {
                val = val * 10 + (c - '0');
                c = readByte();
            }
            return neg ? -val : val;
        }
    };
};

#ifndef NO_MAIN
int main() {
    using C = Code05_MoDelUndo1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::arr[i] = in.nextInt();
    }
    for (int i = 1; i <= C::m; i++) {
        C::query[i].l = in.nextInt();
        C::query[i].r = in.nextInt();
        C::query[i].id = i;
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        printf("%d\n", C::ans[i]);
    }
    return 0;
}
#endif
