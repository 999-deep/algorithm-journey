// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code04_MaximumMatch1
// 题目：区间最大匹配（a、b 两数组 x+y<=z 配对数）· 洛谷 P4477
//   给定长度 n 的数组 a、长度 m 的数组 b、正数 z；x + y <= z 即构成一个匹配，
//   已匹配的数字不能重复使用。q 条查询 l r：数组 b[l..r] 上的数字随意选 a 中的数字，
//   打印最多匹配数。1 <= n <= 152501，1 <= m、q <= 52501，1 <= a[i]、b[i]、z <= 1e9
// 题目链接：https://www.luogu.com.cn/problem/P4477
// 原文件  ：src/class179/Code04_MaximumMatch1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MaximumMatch1.cpp -o Code04_MaximumMatch1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           线段树维护 (match, resta, overb) 三元组；a 排序后，每个叶子 = 一个 a 值。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 区间最大匹配，java版
// 给定长度为n的数组a、长度为m的数组b、一个正数z
// 数组a中数字x、数组b中数字y，如果x + y <= z，那么构成一个匹配
// 已经匹配的数字，不可以重复使用，一共有q条查询，格式如下
// 查询 l r : 数组b[l..r]范围上的数字，随意选择数组a中的数字，打印最多匹配数
// 1 <= n <= 152501
// 1 <= m、q <= 52501
// 1 <= a[i]、b[i]、z <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P4477

// 保留原 Java 类名
struct Code04_MaximumMatch1 {

    static const int MAXN = 152502;

    static const int MAXM = 52502;

    static const int MAXQ = 52502;

    inline static int n, m, z, q;

    inline static int a[MAXN];

    inline static int b[MAXM];

    struct Query {
        int l, r, id;
    };

    inline static Query query[MAXQ];

    inline static int bi[MAXM];

    // 线段树维护匹配信息，a[l..r]和b数组的数字进行匹配，l..r对应的信息在i位置
    // match[i] = v，a[l..r]和b数组的数字，一共匹配了v对
    // resta[i] = v，a[l..r]中还有v个数，可用于匹配b数组的数字
    // overb[i] = v，a[l..r]已经耗尽，但是还有v个b数组的数字没有满足
    inline static int match[MAXN << 2];

    inline static int resta[MAXN << 2];

    inline static int overb[MAXN << 2];

    inline static int ans[MAXQ];

    static bool QueryCmp(const Query& x, const Query& y) {
        if (bi[x.l] != bi[y.l]) {
            return bi[x.l] < bi[y.l];
        }
        if (bi[x.l] & 1) {
            return x.r < y.r;
        } else {
            return x.r > y.r;
        }
    }

    static void up(int i) {
        int l = i << 1;
        int r = i << 1 | 1;
        int newMatch = min(resta[l], overb[r]);
        resta[i] = resta[l] + resta[r] - newMatch;
        overb[i] = overb[l] + overb[r] - newMatch;
        match[i] = match[l] + match[r] + newMatch;
    }

    static void build(int l, int r, int i) {
        if (l == r) {
            match[i] = 0;
            resta[i] = 1;
            overb[i] = 0;
        } else {
            int mid = (l + r) >> 1;
            build(l, mid, i << 1);
            build(mid + 1, r, i << 1 | 1);
            up(i);
        }
    }

    // 加入一个 b 数组的数字 jobv，让它去找能匹配上的、最大的 a 值
    static void add(int jobv, int l, int r, int i) {
        if (l == r) {
            if (resta[i] == 1) {
                match[i] = 1;
                resta[i] = 0;
            } else {
                overb[i]++;
            }
        } else {
            int mid = (l + r) >> 1;
            if (jobv + a[mid + 1] <= z) {
                add(jobv, mid + 1, r, i << 1 | 1);
            } else if (jobv + a[l] <= z) {
                add(jobv, l, mid, i << 1);
            }
            up(i);
        }
    }

    // 删除一个 b 数组的数字 jobv，和加入的过程完全对称
    static void del(int jobv, int l, int r, int i) {
        if (l == r) {
            if (overb[i] > 0) {
                overb[i]--;
            } else {
                match[i] = 0;
                resta[i] = 1;
            }
        } else {
            int mid = (l + r) >> 1;
            if (jobv + a[mid + 1] <= z) {
                del(jobv, mid + 1, r, i << 1 | 1);
            } else if (jobv + a[l] <= z) {
                del(jobv, l, mid, i << 1);
            }
            up(i);
        }
    }

    static void prepare() {
        sort(a + 1, a + n + 1);
        int blen = (int) sqrt(m);
        for (int i = 1; i <= m; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        sort(query + 1, query + q + 1, QueryCmp);
        build(1, n, 1);
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= q; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int id = query[i].id;
            while (winl > jobl) {
                add(b[--winl], 1, n, 1);
            }
            while (winr < jobr) {
                add(b[++winr], 1, n, 1);
            }
            while (winl < jobl) {
                del(b[winl++], 1, n, 1);
            }
            while (winr > jobr) {
                del(b[winr--], 1, n, 1);
            }
            ans[id] = match[1];
        }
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
    using C = Code04_MaximumMatch1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    C::z = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::a[i] = in.nextInt();
    }
    for (int i = 1; i <= C::m; i++) {
        C::b[i] = in.nextInt();
    }
    C::q = in.nextInt();
    for (int i = 1; i <= C::q; i++) {
        C::query[i].l = in.nextInt();
        C::query[i].r = in.nextInt();
        C::query[i].id = i;
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::q; i++) {
        printf("%d\n", C::ans[i]);
    }
    return 0;
}
#endif
