// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code08_YnoiCornfield1
// 题目：由乃的玉米田（区间内两数差/和/积/商能否凑出 x）· 洛谷 P5355
//   长度 n 的数组 arr，m 条查询：
//   1 l r x 能否选出两个数差为 x；2 l r x 和为 x；
//   3 l r x 积为 x；4 l r x 商为 x 且没有余数。
//   选出的两个数可以是同一个位置的数；能则打印 "yuno"，否则 "yumi"。
//   1 <= 所有数据 <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P5355
// 原文件  ：src/class179/Code08_YnoiCornfield1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_YnoiCornfield1.cpp -o Code08_YnoiCornfield1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           bitSet1 记「值 x 出现过」，bitSet2 记「值 MAXV - x 出现过」，
//           差靠右移后的按位与，和靠 bitSet2 的补位置右移；
//           积枚举因数、商枚举倍数；商且 x 很小时改用「离线 dp 预处理」。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 由乃的玉米田，java版
// 给定一个长度为n的数组arr，接下来有m条查询，查询格式如下
// 查询 1 l r x : 打印arr[l..r]范围上能否选出两个数，减的结果为x
// 查询 2 l r x : 打印arr[l..r]范围上能否选出两个数，加的结果为x
// 查询 3 l r x : 打印arr[l..r]范围上能否选出两个数，乘的结果为x
// 查询 4 l r x : 打印arr[l..r]范围上能否选出两个数，除的结果为x，并且没有余数
// 选出的这两个数可以是同一个位置的数，答案如果为是，打印 "yuno"，否则打印 "yumi"
// 1 <= 所有数据 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P5355

// 保留原 Java 类名
struct Code08_YnoiCornfield1 {

    static const int MAXN = 100001;

    static const int MAXV = 100000;

    static const int MAXB = 401;

    // 手写位图，对应 java 的 long[] 实现
    struct BitSet {
        int len;
        long long* status;

        BitSet(int siz) {
            len = (siz + 63) >> 6;
            status = new long long[len]();
        }

        void setOne(int bit) {
            status[bit >> 6] |= 1LL << (bit & 63);
        }

        void setZero(int bit) {
            status[bit >> 6] &= ~(1LL << (bit & 63));
        }

        bool getStatus(int bit) {
            return ((status[bit >> 6] >> (bit & 63)) & 1LL) != 0LL;
        }

        // 检查 自己 & other右移k位 是否有1存在
        bool andOtherMoveRight(const BitSet& other, int move) {
            int ws = move >> 6;
            int bs = move & 63;
            for (int i = 0; i < len; i++) {
                int src = i + ws;
                if (src >= len) {
                    break;
                }
                long long shifted = (long long) (((unsigned long long) other.status[src]) >> bs);
                if (bs != 0 && src + 1 < len) {
                    shifted |= other.status[src + 1] << (64 - bs);
                }
                if ((status[i] & shifted) != 0LL) {
                    return true;
                }
            }
            return false;
        }
    };

    inline static int n, m, blen;

    inline static int arr[MAXN];

    inline static int bi[MAXN];

    // 普通查询，l、r、x、op、id
    struct Query {
        int l, r, x, op, id;
    };

    inline static Query query[MAXN];

    inline static int cntq;

    // 特别查询，x的问题列表 : l、r、id
    inline static int headq[MAXB];

    inline static int nextq[MAXN];

    inline static int ql[MAXN];

    inline static int qr[MAXN];

    inline static int qid[MAXN];

    inline static int cnts;

    // 数字出现的词频
    inline static int cnt[MAXN];

    inline static BitSet* bitSet1 = new BitSet(MAXN);

    inline static BitSet* bitSet2 = new BitSet(MAXN);

    // 特别查询的dp过程
    inline static int pre[MAXN];

    inline static int dp[MAXN];

    inline static bool ans[MAXN];

    static void addSpecial(int x, int l, int r, int id) {
        nextq[++cnts] = headq[x];
        headq[x] = cnts;
        ql[cnts] = l;
        qr[cnts] = r;
        qid[cnts] = id;
    }

    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        if (bi[a.l] & 1) {
            return a.r < b.r;
        } else {
            return a.r > b.r;
        }
    }

    static void add(int x) {
        cnt[x]++;
        if (cnt[x] == 1) {
            bitSet1->setOne(x);
            bitSet2->setOne(MAXV - x);
        }
    }

    static void del(int x) {
        cnt[x]--;
        if (cnt[x] == 0) {
            bitSet1->setZero(x);
            bitSet2->setZero(MAXV - x);
        }
    }

    static bool calc(int op, int x) {
        if (op == 1) {
            return bitSet1->andOtherMoveRight(*bitSet1, x);
        } else if (op == 2) {
            return bitSet1->andOtherMoveRight(*bitSet2, MAXV - x);
        } else if (op == 3) {
            for (int f = 1; f * f <= x; f++) {
                if (x % f == 0 && bitSet1->getStatus(f) && bitSet1->getStatus(x / f)) {
                    return true;
                }
            }
            return false;
        } else {
            if (x >= 1) {
                for (int i = 1; i * x <= MAXV; i++) {
                    if (bitSet1->getStatus(i) && bitSet1->getStatus(i * x)) {
                        return true;
                    }
                }
            }
            return false;
        }
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= cntq; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int jobx = query[i].x;
            int op = query[i].op;
            int id = query[i].id;
            while (winl > jobl) {
                add(arr[--winl]);
            }
            while (winr < jobr) {
                add(arr[++winr]);
            }
            while (winl < jobl) {
                del(arr[winl++]);
            }
            while (winr > jobr) {
                del(arr[winr--]);
            }
            ans[id] = calc(op, jobx);
        }
    }

    // 商且 x 很小：对每个 x 单独做一遍 O(n) 的 dp
    static void special() {
        for (int x = 1; x < blen; x++) {
            if (headq[x] != 0) {
                memset(pre, 0, sizeof(int) * MAXN);
                memset(dp, 0, sizeof(int) * MAXN);
                for (int i = 1; i <= n; i++) {
                    int v = arr[i];
                    pre[v] = i;
                    dp[i] = dp[i - 1];
                    if (v * x <= MAXV) {
                        dp[i] = max(dp[i], pre[v * x]);
                    }
                    if (v % x == 0) {
                        dp[i] = max(dp[i], pre[v / x]);
                    }
                }
                for (int q = headq[x]; q > 0; q = nextq[q]) {
                    int l = ql[q];
                    int r = qr[q];
                    int id = qid[q];
                    ans[id] = l <= dp[r];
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
    using C = Code08_YnoiCornfield1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    C::blen = (int) sqrt(C::MAXV);
    for (int i = 1; i <= C::n; i++) {
        C::bi[i] = (i - 1) / C::blen + 1;
    }
    for (int i = 1; i <= C::n; i++) {
        C::arr[i] = in.nextInt();
    }
    for (int i = 1, op, l, r, x; i <= C::m; i++) {
        op = in.nextInt();
        l = in.nextInt();
        r = in.nextInt();
        x = in.nextInt();
        if (op == 4 && x < C::blen) {
            C::addSpecial(x, l, r, i);
        } else {
            C::query[++C::cntq].l = l;
            C::query[C::cntq].r = r;
            C::query[C::cntq].x = x;
            C::query[C::cntq].op = op;
            C::query[C::cntq].id = i;
        }
    }
    sort(C::query + 1, C::query + C::cntq + 1, C::QueryCmp);
    C::compute();
    C::special();
    for (int i = 1; i <= C::m; i++) {
        printf("%s\n", C::ans[i] ? "yuno" : "yumi");
    }
    return 0;
}
#endif
