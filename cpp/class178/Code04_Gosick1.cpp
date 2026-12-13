// ============================================================
// 第 178 集 莫队专题3-莫队二次离线 · Code04_Gosick1
// 题目：区间倍数二元组（洛谷 P5398，java 版）
//   若 arr[i] 是 arr[j] 的倍数（>=1 倍），(i, j) 是一个倍数二元组。
//   i != j 时 (i, j) 与 (j, i) 算两个；i == j 时只算一个。
//   例 [2,4,2,6] 有 10 个。m 次查询 l r，打印区间内倍数二元组数。
//   1 <= n、m、arr[i] <= 5*10^5
// 题目链接：https://www.luogu.com.cn/problem/P5398
// 原文件  ：src/class178/Code04_Gosick1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Gosick1.cpp -o Code04_Gosick1
//           因子表 nextf/fac 各 5*10^6，约 40MB 静态区
// 说明    ：ACM 模式，提交时把类名改成 Main。本题卡常，java 版逻辑对但过不了，
//           同一逻辑的 C++ 版（Code04_Gosick2）才能通过。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 区间倍数二元组，java版
// 给定一个长度为n的数组arr，下面给出倍数二元组的定义
// 如果arr[i]是arr[j]的倍数(>=1倍)，那么(i, j)就是一个倍数二元组
// 当i != j时，(i, j)和(j, i)认为是不同的二元组，不要漏算
// 当i == j时，(i, j)和(j, i)认为是相同的二元组，不要多算
// 比如[2, 4, 2, 6]，有10个倍数二元组
// 一共有m条查询，格式为 l r : 打印arr[l..r]范围上，有多少倍数二元组
// 1 <= n、m、arr[i] <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P5398

struct Code04_Gosick1 {

    static const int MAXN = 500001;

    static const int MAXF = 5000001;

    static const int LIMIT = 100;

    inline static int n, m, maxv;

    inline static int arr[MAXN];

    inline static int bi[MAXN];

    // 每个数的因子表，用链式前向星表达
    inline static int headf[MAXN];

    inline static int nextf[MAXF];

    inline static int fac[MAXF];

    inline static int cntf;

    // 莫队任务
    struct Query {
        int l, r, id;
    };

    inline static Query query[MAXN];

    // 二次离线的任务，也是链式前向星
    inline static int headq[MAXN];

    inline static int nextq[MAXN << 1];

    inline static int qx[MAXN << 1];

    inline static int ql[MAXN << 1];

    inline static int qr[MAXN << 1];

    inline static int qop[MAXN << 1];

    inline static int qid[MAXN << 1];

    inline static int cntq;

    // xcnt[v] = 之前出现的数中，有多少数是此时数字v的倍数
    inline static int xcnt[MAXN];

    // vcnt[v] = 之前出现的数中，数字v出现了多少次
    inline static int vcnt[MAXN];

    // 前缀信息
    inline static long long pre[MAXN];

    inline static long long ans[MAXN];

    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        return a.r < b.r;
    }

    static void addFactors(int num) {
        if (headf[num] == 0) {
            for (int f = 1; f * f <= num; f++) {
                if (num % f == 0) {
                    nextf[++cntf] = headf[num];
                    fac[cntf] = f;
                    headf[num] = cntf;
                }
            }
        }
    }

    static void addOffline(int x, int l, int r, int op, int id) {
        nextq[++cntq] = headq[x];
        headq[x] = cntq;
        qx[cntq] = x;
        ql[cntq] = l;
        qr[cntq] = r;
        qop[cntq] = op;
        qid[cntq] = id;
    }

    static void compute() {
        for (int i = 1; i <= n; i++) {
            int num = arr[i];
            pre[i] = pre[i - 1];
            pre[i] += xcnt[num];
            for (int e = headf[num], f, other; e > 0; e = nextf[e]) {
                f = fac[e];
                other = num / f;
                xcnt[f]++;
                pre[i] += vcnt[f];
                if (other != f) {
                    xcnt[other]++;
                    pre[i] += vcnt[other];
                }
            }
            vcnt[num]++;
        }
        // 第一次离线，执行莫队
        int winl = 1, winr = 0;
        for (int i = 1; i <= m; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int id = query[i].id;
            if (winr < jobr) {
                addOffline(winl - 1, winr + 1, jobr, -1, id);
                ans[id] += pre[jobr] - pre[winr];
            }
            if (winr > jobr) {
                addOffline(winl - 1, jobr + 1, winr, 1, id);
                ans[id] -= pre[winr] - pre[jobr];
            }
            winr = jobr;
            // 接下来是winl滑动
            // 课上重点图解了，需要考虑 (2 * 滑动长度) 的修正
            if (winl > jobl) {
                addOffline(winr, jobl, winl - 1, 1, id);
                ans[id] -= pre[winl - 1] - pre[jobl - 1] + 2 * (winl - jobl);
            }
            if (winl < jobl) {
                addOffline(winr, winl, jobl - 1, -1, id);
                ans[id] += pre[jobl - 1] - pre[winl - 1] + 2 * (jobl - winl);
            }
            winl = jobl;
        }
        // 第二次离线，num倍数的数量 + num一部分因子的数量，都计入xcnt[num]
        memset(xcnt, 0, sizeof(xcnt));
        for (int x = 0; x <= n; x++) {
            if (x >= 1) {
                int num = arr[x];
                for (int e = headf[num], f, other; e > 0; e = nextf[e]) {
                    f = fac[e];
                    other = num / f;
                    xcnt[f]++;
                    if (other != f) {
                        xcnt[other]++;
                    }
                }
                // 只处理大于LIMIT值的num
                if (num > LIMIT) {
                    for (int v = num; v <= maxv; v += num) {
                        xcnt[v]++;
                    }
                }
            }
            for (int q = headq[x]; q > 0; q = nextq[q]) {
                int l = ql[q], r = qr[q], op = qop[q], id = qid[q];
                for (int j = l; j <= r; j++) {
                    ans[id] += 1LL * op * xcnt[arr[j]];
                }
            }
        }
        // 第三次离线，1 ~ LIMIT 这些因子是少算了的，如今补回来
        for (int v = 1; v <= LIMIT; v++) {
            // 复用vcnt和xcnt
            // vcnt[i]，当前表示，1~i范围上，v出现的次数
            // xcnt[i]，当前表示，1~i范围上，v的倍数出现的次数
            vcnt[0] = xcnt[0] = 0;
            for (int i = 1; i <= n; i++) {
                vcnt[i] = vcnt[i - 1] + (arr[i] == v ? 1 : 0);
                xcnt[i] = xcnt[i - 1] + (arr[i] % v == 0 ? 1 : 0);
            }
            for (int i = 1; i <= cntq; i++) {
                int x = qx[i], l = ql[i], r = qr[i], op = qop[i], id = qid[i];
                ans[id] += 1LL * op * vcnt[x] * (xcnt[r] - xcnt[l - 1]);
            }
        }
    }

    static void prepare() {
        int blen = (int) sqrt(n);
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
            maxv = max(maxv, arr[i]);
            addFactors(arr[i]);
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
    using C = Code04_Gosick1;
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
    // 答案变化量生成前缀和
    for (int i = 2; i <= C::m; i++) {
        C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
    }
    // 贡献是重新定义的，答案需要补偿回来
    for (int i = 1; i <= C::m; i++) {
        C::ans[C::query[i].id] += C::query[i].r - C::query[i].l + 1;
    }
    for (int i = 1; i <= C::m; i++) {
        printf("%lld\n", C::ans[i]);
    }
    return 0;
}
#endif
