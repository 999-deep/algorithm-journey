// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code03_LCP2
// 题目：区间 lcp 达标对（作者提供的 C++ 版本）· 洛谷 P5112
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code03_LCP1 完全一样，输入输出用 cin / cout。
//   1 <= n、k <= 3 * 10^6，1 <= m <= 10^5，字符集为 f z o u t s y
// 题目链接：https://www.luogu.com.cn/problem/P5112
// 原文件  ：src/class179/Code03_LCP2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_LCP2.cpp -o Code03_LCP2
//           静态数组约 130MB，Windows 下再加 "-Wl,--stack,268435456"
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 区间lcp达标对，C++版
// 给定一个长度为n的字符串str，还有一个参数k
// 位置a开头和位置b开头的字符串，如果最长公共前缀的长度 >= k，那么(a, b)构成lcp达标对
// 构成lcp达标对，必须是不同的位置，并且(a, b)和(b, a)只算一个达标对，不要重复统计
// 接下来有m条查询，格式为 l r : str[l..r]范围上，可以任选开头位置，打印lcp达标对的数量
// 1 <= n、k <= 3 * 10^6       1 <= m <= 10^5
// 1 <= n * n * m <= 10^15    字符集为 f z o u t s y
// 测试链接 : https://www.luogu.com.cn/problem/P5112

// 保留原 Java 类名
struct Code03_LCP2 {

    struct Query {
        int l, r, id;
    };

    static const int MAXN = 3000001;

    static const int MAXM = 100001;

    inline static int n, m, k;

    inline static int len, cntq, cntv;

    inline static char str[MAXN];

    inline static Query query[MAXM];

    static const int base = 499;

    inline static unsigned long long basePower[MAXN];

    inline static unsigned long long hashValue[MAXN];

    inline static unsigned long long val[MAXN];

    inline static unsigned long long sorted[MAXN];

    inline static int arr[MAXN];

    inline static int bi[MAXN];

    inline static int cnt[MAXN];

    inline static long long curAns;

    inline static long long ans[MAXM];

    static int kth(unsigned long long num) {
        int left = 1, right = cntv, ret = 0;
        while (left <= right) {
            int mid = (left + right) >> 1;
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
        int blen = max(1, (int) ((double) n / sqrt((double) m)));
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        sort(query + 1, query + cntq + 1, QueryCmp);
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code03_LCP2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m >> C::k;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::str[i];
    }
    C::len = C::n - C::k + 1;
    C::cntq = 0;
    for (int i = 1; i <= C::m; i++) {
        int l, r;
        cin >> l >> r;
        if (l <= C::len) {
            C::query[++C::cntq].l = l;
            C::query[C::cntq].r = min(r, C::len);
            C::query[C::cntq].id = i;
        }
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
