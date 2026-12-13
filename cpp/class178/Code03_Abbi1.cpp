// ============================================================
// 第 178 集 莫队专题3-莫队二次离线 · Code03_Abbi1
// 题目：区间 Abbi 值（洛谷 P5501，java 版）
//   区间里若数字 v 是第 k 小，则这个位置的 Abbi 值 = v * k；
//   区间 Abbi 值 = 所有位置 Abbi 值的和。例 [1,2,2,3] = 1*1+2*2+2*2+3*4 = 21。
//   m 次查询 l r，打印 arr[l..r] 的 Abbi 值。
//   1 <= n、m <= 5*10^5，1 <= arr[i] <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P5501
// 原文件  ：src/class178/Code03_Abbi1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Abbi1.cpp -o Code03_Abbi1
//           大数组多，Windows 下建议再加 "-Wl,--stack,268435456"
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 区间Abbi值，java版
// 给定一个长度为n的数组arr，区间Abbi值的定义如下
// 如果arr[l..r]包含数字v，并且v是第k小，那么这个数字的Abbi值 = v * k
// 区间Abbi值 = 区间内所有数字Abbi值的累加和
// 比如[1, 2, 2, 3]的Abbi值 = 1 * 1 + 2 * 2 + 2 * 2 + 3 * 4 = 21
// 一共有m条查询，格式为 l r : 打印arr[l..r]的区间Abbi值
// 1 <= n、m <= 5 * 10^5
// 1 <= arr[i] <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P5501

struct Code03_Abbi1 {

    static const int MAXN = 500001;

    static const int MAXV = 100000;

    static const int MAXB = 401;

    inline static int n, m;

    inline static int arr[MAXN];

    inline static long long preSum[MAXN];

    // 序列分块 + 值域分块
    inline static int bi[MAXN];

    inline static int bl[MAXB];

    inline static int br[MAXB];

    // 莫队任务 + 二次离线任务(x, l, r, op)
    struct Query {
        int l, r, id;
    };

    inline static Query query[MAXN];

    inline static int headq[MAXN];

    inline static int nextq[MAXN << 1];

    inline static int ql[MAXN << 1];

    inline static int qr[MAXN << 1];

    inline static int qop[MAXN << 1];

    inline static int qid[MAXN << 1];

    inline static int cntq;

    // 值域树状数组，统计<x的个数
    inline static long long treeCnt[MAXV + 1];

    // 值域树状数组，统计>x所有数的累加和
    inline static long long treeSum[MAXV + 1];

    // 前缀信息
    inline static long long pre[MAXN];

    // 值域分块，统计<x的个数
    inline static int blockLessCnt[MAXB];

    inline static int numLessCnt[MAXN];

    // 值域分块，统计>x所有数的累加和
    inline static long long blockMoreSum[MAXB];

    inline static long long numMoreSum[MAXN];

    inline static long long ans[MAXN];

    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        return a.r < b.r;
    }

    static void addOffline(int x, int l, int r, int op, int id) {
        nextq[++cntq] = headq[x];
        headq[x] = cntq;
        ql[cntq] = l;
        qr[cntq] = r;
        qop[cntq] = op;
        qid[cntq] = id;
    }

    static int lowbit(int x) {
        return x & -x;
    }

    static void add(long long* tree, int x, long long v) {
        while (x <= MAXV) {
            tree[x] += v;
            x += lowbit(x);
        }
    }

    static long long sum(long long* tree, int x) {
        long long ret = 0;
        while (x > 0) {
            ret += tree[x];
            x -= lowbit(x);
        }
        return ret;
    }

    // 执行二次离线的过程中，加入数字val，修改相关信息
    static void addVal(int val) {
        for (int b = bi[val] + 1; b <= bi[MAXV]; b++) {
            blockLessCnt[b]++;
        }
        for (int i = val + 1; i <= br[bi[val]]; i++) {
            numLessCnt[i]++;
        }
        for (int b = 1; b <= bi[val] - 1; b++) {
            blockMoreSum[b] += val;
        }
        for (int i = bl[bi[val]]; i < val; i++) {
            numMoreSum[i] += val;
        }
    }

    // 查询<x的个数
    static int lessCnt(int x) {
        return blockLessCnt[bi[x]] + numLessCnt[x];
    }

    // 查询>x的所有数累加和
    static long long moreSum(int x) {
        return blockMoreSum[bi[x]] + numMoreSum[x];
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            preSum[i] = preSum[i - 1] + arr[i];
        }
        int blen = (int) sqrt(MAXV);
        int bnum = (MAXV + blen - 1) / blen;
        for (int i = 1; i <= MAXV; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= bnum; i++) {
            bl[i] = (i - 1) * blen + 1;
            br[i] = min(i * blen, MAXV);
        }
        sort(query + 1, query + m + 1, QueryCmp);
    }

    static void compute() {
        for (int i = 1; i <= n; i++) {
            pre[i] = pre[i - 1] + sum(treeCnt, arr[i] - 1) * arr[i] + sum(treeSum, MAXV) - sum(treeSum, arr[i]);
            add(treeCnt, arr[i], 1);
            add(treeSum, arr[i], arr[i]);
        }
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
            if (winl > jobl) {
                addOffline(winr, jobl, winl - 1, 1, id);
                ans[id] -= pre[winl - 1] - pre[jobl - 1];
            }
            if (winl < jobl) {
                addOffline(winr, winl, jobl - 1, -1, id);
                ans[id] += pre[jobl - 1] - pre[winl - 1];
            }
            winl = jobl;
        }
        long long tmp;
        for (int x = 0; x <= n; x++) {
            if (x >= 1) {
                addVal(arr[x]);
            }
            for (int q = headq[x]; q > 0; q = nextq[q]) {
                int l = ql[q], r = qr[q], op = qop[q], id = qid[q];
                for (int j = l; j <= r; j++) {
                    tmp = 1LL * lessCnt(arr[j]) * arr[j] + moreSum(arr[j]);
                    if (op == 1) {
                        ans[id] += tmp;
                    } else {
                        ans[id] -= tmp;
                    }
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
    using C = Code03_Abbi1;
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
    // 加工前缀和
    for (int i = 2; i <= C::m; i++) {
        C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
    }
    // 贡献是修正过的概念，现在补偿回来
    for (int i = 1; i <= C::m; i++) {
        C::ans[C::query[i].id] += C::preSum[C::query[i].r] - C::preSum[C::query[i].l - 1];
    }
    for (int i = 1; i <= C::m; i++) {
        printf("%lld\n", C::ans[i]);
    }
    return 0;
}
#endif
