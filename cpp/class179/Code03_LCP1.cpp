// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code03_LCP1
// 题目：区间 lcp 达标对（长度为 k 的滚动哈希 + 莫队数同值对）· 洛谷 P5112
//   给定长度为 n 的字符串 str 和参数 k；位置 a、b 开头的最长公共前缀长度 >= k 时，
//   (a,b) 是一个 lcp 达标对（不同位置，且 (a,b)、(b,a) 只算一个）。
//   m 条查询 l r：str[l..r] 上可以任选开头位置，打印 lcp 达标对数量。
//   1 <= n、k <= 3 * 10^6，1 <= m <= 10^5，1 <= n*n*m <= 10^15
//   字符集为 f z o u t s y
// 题目链接：https://www.luogu.com.cn/problem/P5112
// 原文件  ：src/class179/Code03_LCP1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_LCP1.cpp -o Code03_LCP1
//           静态数组约 130MB，Windows 下再加 "-Wl,--stack,268435456"
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           哈希在 64 位里自然溢出（java 的 long 同样回绕），相等 ⟺ 同值。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 区间lcp达标对，java版
// 给定一个长度为n的字符串str，还有一个参数k
// 位置a开头和位置b开头的字符串，如果最长公共前缀的长度 >= k，那么(a, b)构成lcp达标对
// 构成lcp达标对，必须是不同的位置，并且(a, b)和(b, a)只算一个达标对，不要重复统计
// 接下来有m条查询，格式为 l r : str[l..r]范围上，可以任选开头位置，打印lcp达标对的数量
// 1 <= n、k <= 3 * 10^6       1 <= m <= 10^5
// 1 <= n * n * m <= 10^15    字符集为 f z o u t s y
// 测试链接 : https://www.luogu.com.cn/problem/P5112

// 保留原 Java 类名
struct Code03_LCP1 {

    static const int MAXN = 3000001;

    static const int MAXM = 100001;

    inline static int n, m, k;

    // len : 有效开头的个数 = n - k + 1
    inline static int len, cntq, cntv;

    inline static char str[MAXN];

    struct Query {
        int l, r, id;
    };

    inline static Query query[MAXM];

    // 字符串哈希
    static const int base = 499;

    inline static unsigned long long basePower[MAXN];

    inline static unsigned long long hashValue[MAXN];

    // 哈希值离散化，用哈希值替代字符串，再用排名替代哈希值
    inline static unsigned long long val[MAXN];

    inline static unsigned long long sorted[MAXN];

    inline static int arr[MAXN];

    inline static int bi[MAXN];

    inline static int cnt[MAXN];

    inline static long long curAns;

    inline static long long ans[MAXM];

    static int kth(unsigned long long num) {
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
        curAns += cnt[x];
        cnt[x]++;
    }

    static void del(int x) {
        cnt[x]--;
        curAns -= cnt[x];
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= cntq; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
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
            ans[id] = curAns;
        }
    }

    static void prepare() {
        basePower[0] = 1;
        for (int i = 1; i <= n; i++) {
            basePower[i] = basePower[i - 1] * (unsigned long long) base;
            hashValue[i] = hashValue[i - 1] * (unsigned long long) base + (unsigned long long) (str[i] - 'a' + 1);
        }
        // 每个位置 l 对应长度 k 的子串哈希，恰好是 hashValue[r] - hashValue[l-1] * base^k
        for (int l = 1, r = k; r <= n; l++, r++) {
            val[l] = hashValue[r] - hashValue[l - 1] * basePower[r - l + 1];
        }
        for (int i = 1; i <= len; i++) {
            sorted[i] = val[i];
        }
        sort(sorted + 1, sorted + len + 1);
        cntv = 1;
        for (int i = 2; i <= len; i++) {
            if (sorted[cntv] != sorted[i]) {
                sorted[++cntv] = sorted[i];
            }
        }
        for (int i = 1; i <= len; i++) {
            arr[i] = kth(val[i]);
        }
        // 优化块长
        int blen = max(1, (int) ((double) n / sqrt((double) m)));
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        sort(query + 1, query + cntq + 1, QueryCmp);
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

        char nextLowerCase() {
            int c;
            while (true) {
                c = readByte();
                if (c >= 'a' && c <= 'z') {
                    return (char) c;
                }
            }
        }
    };
};

#ifndef NO_MAIN
int main() {
    using C = Code03_LCP1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    C::k = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::str[i] = in.nextLowerCase();
    }
    // 有效开头的个数，剩下的开头舍弃
    C::len = C::n - C::k + 1;
    C::cntq = 0;
    for (int i = 1; i <= C::m; i++) {
        int l = in.nextInt();
        int r = in.nextInt();
        // 过滤查询并调整查询参数
        if (l <= C::len) {
            C::query[++C::cntq].l = l;
            C::query[C::cntq].r = min(r, C::len);
            C::query[C::cntq].id = i;
        }
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        printf("%lld\n", C::ans[i]);
    }
    return 0;
}
#endif
