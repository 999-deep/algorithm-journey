// ============================================================
// 第 178 集 莫队专题3-莫队二次离线 · Code01_MoOfflineTwice1
// 题目：区间 k1 二元组个数（洛谷 P4887，java 版）
//   给定长度 n 的数组 arr 和非负整数 k，位置二元组 (i, j)（i != j）
//   若 arr[i] ^ arr[j] 的二进制里有 k 个 1，就是一个 k1 二元组；
//   (i, j) 与 (j, i) 算同一个。m 次查询 l r，打印 arr[l..r] 上的 k1 二元组数。
//   1 <= n、m <= 10^5，0 <= arr[i]、k < 16384
// 题目链接：https://www.luogu.com.cn/problem/P4887
// 原文件  ：src/class178/Code01_MoOfflineTwice1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MoOfflineTwice1.cpp -o Code01_MoOfflineTwice1
// 说明    ：ACM 模式，提交时把类名改成 Main。本题卡常，java 版逻辑对但过不了，
//           同一逻辑的 C++ 版（Code01_MoOfflineTwice2）才能通过。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 莫队二次离线入门题，java版
// 给定一个长度为n的数组arr，给定一个非负整数k，下面给出k1二元组的定义
// 位置二元组(i, j)，i和j必须是不同的，并且 arr[i]异或arr[j] 的二进制状态里有k个1
// 当i != j时，(i, j)和(j, i)认为是相同的二元组
// 一共有m条查询，格式为 l r : 打印arr[l..r]范围上，有多少k1二元组
// 1 <= n、m <= 10^5
// 0 <= arr[i]、k < 16384(2的14次方)
// 测试链接 : https://www.luogu.com.cn/problem/P4887

struct Code01_MoOfflineTwice1 {

    static const int MAXN = 100002;

    static const int MAXV = 1 << 14;

    inline static int n, m, k;

    inline static int arr[MAXN];

    inline static int bi[MAXN];

    inline static int kOneArr[MAXV];

    inline static int cntk;

    // 莫队任务，l、r、id
    struct Query {
        int l, r, id;
    };

    inline static Query query[MAXN];

    // 离线任务，x、l、r、op、id
    // 位置x的任务列表用链式前向星表示
    // headl[x]，x在l~r左侧的离线任务列表
    // headr[x]，x在l~r右侧的离线任务列表
    inline static int headl[MAXN];

    inline static int headr[MAXN];

    inline static int nextq[MAXN << 1];

    inline static int ql[MAXN << 1];

    inline static int qr[MAXN << 1];

    inline static int qop[MAXN << 1];

    inline static int qid[MAXN << 1];

    inline static int cntq;

    // cnt[v] : 当前的数字v作为第二个数，之前出现的数字作为第一个数，产生多少k1二元组
    inline static int cnt[MAXV];

    // 前缀和
    inline static long long pre[MAXN];

    // 后缀和
    inline static long long suf[MAXN];

    inline static long long ans[MAXN];

    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        return a.r < b.r;
    }

    static int lowbit(int i) {
        return i & -i;
    }

    static int countOne(int num) {
        int ret = 0;
        while (num > 0) {
            ret++;
            num -= lowbit(num);
        }
        return ret;
    }

    static void addLeftOffline(int x, int l, int r, int op, int id) {
        nextq[++cntq] = headl[x];
        headl[x] = cntq;
        ql[cntq] = l;
        qr[cntq] = r;
        qop[cntq] = op;
        qid[cntq] = id;
    }

    static void addRightOffline(int x, int l, int r, int op, int id) {
        nextq[++cntq] = headr[x];
        headr[x] = cntq;
        ql[cntq] = l;
        qr[cntq] = r;
        qop[cntq] = op;
        qid[cntq] = id;
    }

    static void prepare() {
        int blen = (int) sqrt(n);
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        sort(query + 1, query + m + 1, QueryCmp);
        for (int v = 0; v < MAXV; v++) {
            if (countOne(v) == k) {
                kOneArr[++cntk] = v;
            }
        }
    }

    static void compute() {
        for (int i = 1; i <= n; i++) {
            pre[i] = pre[i - 1] + cnt[arr[i]];
            for (int j = 1; j <= cntk; j++) {
                cnt[arr[i] ^ kOneArr[j]]++;
            }
        }
        memset(cnt, 0, sizeof(cnt));
        for (int i = n; i >= 1; i--) {
            suf[i] = suf[i + 1] + cnt[arr[i]];
            for (int j = 1; j <= cntk; j++) {
                cnt[arr[i] ^ kOneArr[j]]++;
            }
        }
        // 执行莫队
        int winl = 1, winr = 0;
        for (int i = 1; i <= m; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int id = query[i].id;
            if (winr < jobr) {
                addLeftOffline(winl - 1, winr + 1, jobr, -1, id);
                ans[id] += pre[jobr] - pre[winr];
            }
            if (winr > jobr) {
                addLeftOffline(winl - 1, jobr + 1, winr, 1, id);
                ans[id] -= pre[winr] - pre[jobr];
            }
            winr = jobr;
            if (winl > jobl) {
                addRightOffline(winr + 1, jobl, winl - 1, -1, id);
                ans[id] += suf[jobl] - suf[winl];
            }
            if (winl < jobl) {
                addRightOffline(winr + 1, winl, jobl - 1, 1, id);
                ans[id] -= suf[winl] - suf[jobl];
            }
            winl = jobl;
        }
        memset(cnt, 0, sizeof(cnt));
        for (int x = 0; x <= n; x++) {
            if (x >= 1) {
                for (int j = 1; j <= cntk; j++) {
                    cnt[arr[x] ^ kOneArr[j]]++;
                }
            }
            for (int q = headl[x]; q > 0; q = nextq[q]) {
                int l = ql[q], r = qr[q], op = qop[q], id = qid[q];
                for (int j = l; j <= r; j++) {
                    ans[id] += 1LL * op * cnt[arr[j]];
                }
            }
        }
        memset(cnt, 0, sizeof(cnt));
        for (int x = n + 1; x >= 1; x--) {
            if (x <= n) {
                for (int j = 1; j <= cntk; j++) {
                    cnt[arr[x] ^ kOneArr[j]]++;
                }
            }
            for (int q = headr[x]; q > 0; q = nextq[q]) {
                int l = ql[q], r = qr[q], op = qop[q], id = qid[q];
                for (int j = l; j <= r; j++) {
                    ans[id] += 1LL * op * cnt[arr[j]];
                }
            }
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
    using C = Code01_MoOfflineTwice1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    C::k = in.nextInt();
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
    // ans[i]代表答案变化量
    // 所以加工出前缀和才是每个查询的答案
    // 注意在普通莫队的顺序下，去生成前缀和
    for (int i = 2; i <= C::m; i++) {
        C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
    }
    for (int i = 1; i <= C::m; i++) {
        printf("%lld\n", C::ans[i]);
    }
    return 0;
}
#endif
