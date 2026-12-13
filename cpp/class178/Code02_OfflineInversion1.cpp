// ============================================================
// 第 178 集 莫队专题3-莫队二次离线 · Code02_OfflineInversion1
// 题目：区间逆序对（洛谷 P5047，java 版）
//   给定长度 n 的数组，m 次查询 l r，打印 arr[l..r] 里逆序对数量。
//   1 <= n、m <= 10^5，0 <= arr[i] <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P5047
// 原文件  ：src/class178/Code02_OfflineInversion1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_OfflineInversion1.cpp -o Code02_OfflineInversion1
// 说明    ：ACM 模式，提交时把类名改成 Main。本题卡常，java 版逻辑对但过不了，
//           同一逻辑的 C++ 版（Code02_OfflineInversion2）才能通过。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 区间逆序对，java版
// 给定一个长度为n的数组arr，如果i < j，并且arr[i] > arr[j]，那么(i,j)就是逆序对
// 一共有m条查询，格式为 l r : 打印arr[l..r]范围上，逆序对的数量
// 1 <= n、m <= 10^5
// 0 <= arr[i] <= 10^9
// 本题允许离线，讲解173，题目4，讲了在线查询区间逆序对，但是给定的数组为排列
// 测试链接 : https://www.luogu.com.cn/problem/P5047

struct Code02_OfflineInversion1 {

    static const int MAXN = 100002;

    static const int MAXB = 401;

    inline static int n, m;

    inline static int arr[MAXN];

    inline static int sorted[MAXN];

    inline static int cntv;

    struct Query {
        int l, r, id;
    };

    inline static Query query[MAXN];

    inline static int headl[MAXN];

    inline static int headr[MAXN];

    inline static int nextq[MAXN << 1];

    inline static int ql[MAXN << 1];

    inline static int qr[MAXN << 1];

    inline static int qop[MAXN << 1];

    inline static int qid[MAXN << 1];

    inline static int cntq;

    // bi用于序列分块、值域分块，bl和br用于值域分块
    inline static int bi[MAXN];

    inline static int bl[MAXB];

    inline static int br[MAXB];

    // 树状数组
    inline static int tree[MAXN];

    // 前缀信息
    inline static long long pre[MAXN];

    // 后缀信息
    inline static long long suf[MAXN];

    // 整块增加的词频
    inline static long long blockCnt[MAXB];

    // 单个数值的词频
    inline static long long numCnt[MAXN];

    inline static long long ans[MAXN];

    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        return a.r < b.r;
    }

    static int kth(int num) {
        int left = 1, right = cntv, mid, ret = 0;
        while (left <= right) {
            mid = (left + right) >> 1;
            if (sorted[mid] <= num) {
                ret = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return ret;
    }

    static int lowbit(int i) {
        return i & -i;
    }

    static void add(int i, int v) {
        while (i <= cntv) {
            tree[i] += v;
            i += lowbit(i);
        }
    }

    static int sum(int i) {
        int ret = 0;
        while (i > 0) {
            ret += tree[i];
            i -= lowbit(i);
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

    // 增加1 ~ val-1，这些数字的词频
    static void addLeftCnt(int val) {
        for (int b = 1; b <= bi[val] - 1; b++) {
            blockCnt[b]++;
        }
        for (int i = bl[bi[val]]; i < val; i++) {
            numCnt[i]++;
        }
    }

    // 增加val+1 ~ cntv，这些数字的词频
    static void addRightCnt(int val) {
        for (int b = bi[val] + 1; b <= bi[cntv]; b++) {
            blockCnt[b]++;
        }
        for (int i = val + 1; i <= br[bi[val]]; i++) {
            numCnt[i]++;
        }
    }

    static long long getCnt(int val) {
        return blockCnt[bi[val]] + numCnt[val];
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            sorted[i] = arr[i];
        }
        sort(sorted + 1, sorted + n + 1);
        cntv = 1;
        for (int i = 2; i <= n; i++) {
            if (sorted[cntv] != sorted[i]) {
                sorted[++cntv] = sorted[i];
            }
        }
        for (int i = 1; i <= n; i++) {
            arr[i] = kth(arr[i]);
        }
        int blen = (int) sqrt(n);
        int bnum = (n + blen - 1) / blen;
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= bnum; i++) {
            bl[i] = (i - 1) * blen + 1;
            br[i] = min(i * blen, cntv);
        }
        sort(query + 1, query + m + 1, QueryCmp);
    }

    static void compute() {
        for (int i = 1; i <= n; i++) {
            pre[i] = pre[i - 1] + sum(cntv) - sum(arr[i]);
            add(arr[i], 1);
        }
        memset(tree + 1, 0, cntv * sizeof(int));
        for (int i = n; i >= 1; i--) {
            suf[i] = suf[i + 1] + sum(arr[i] - 1);
            add(arr[i], 1);
        }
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
        for (int x = 0; x <= n; x++) {
            if (x >= 1) {
                addLeftCnt(arr[x]);
            }
            for (int q = headl[x]; q > 0; q = nextq[q]) {
                int l = ql[q], r = qr[q], op = qop[q], id = qid[q];
                long long ret = 0;
                for (int j = l; j <= r; j++) {
                    ret += getCnt(arr[j]);
                }
                ans[id] += ret * op;
            }
        }
        memset(blockCnt, 0, sizeof(blockCnt));
        memset(numCnt, 0, sizeof(numCnt));
        for (int x = n + 1; x >= 1; x--) {
            if (x <= n) {
                addRightCnt(arr[x]);
            }
            for (int q = headr[x]; q > 0; q = nextq[q]) {
                int l = ql[q], r = qr[q], op = qop[q], id = qid[q];
                long long ret = 0;
                for (int j = l; j <= r; j++) {
                    ret += getCnt(arr[j]);
                }
                ans[id] += ret * op;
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
    using C = Code02_OfflineInversion1;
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
    for (int i = 2; i <= C::m; i++) {
        C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
    }
    for (int i = 1; i <= C::m; i++) {
        printf("%lld\n", C::ans[i]);
    }
    return 0;
}
#endif
