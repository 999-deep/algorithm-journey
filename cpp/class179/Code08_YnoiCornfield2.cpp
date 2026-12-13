// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code08_YnoiCornfield2
// 题目：由乃的玉米田（作者提供的 C++ 版本）· 洛谷 P5355
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code08_YnoiCornfield1 完全一样，位图换成 std::bitset。
//   1 <= 所有数据 <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P5355
// 原文件  ：src/class179/Code08_YnoiCornfield2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code08_YnoiCornfield2.cpp -o Code08_YnoiCornfield2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 由乃的玉米田，C++版
// 给定一个长度为n的数组arr，接下来有m条查询，查询格式如下
// 查询 1 l r x : 打印arr[l..r]范围上能否选出两个数，减的结果为x
// 查询 2 l r x : 打印arr[l..r]范围上能否选出两个数，加的结果为x
// 查询 3 l r x : 打印arr[l..r]范围上能否选出两个数，乘的结果为x
// 查询 4 l r x : 打印arr[l..r]范围上能否选出两个数，除的结果为x，并且没有余数
// 选出的两个数可以是同一个位置的数，答案如果为是，打印 "yuno"，否则打印 "yumi"
// 1 <= 所有数据 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P5355

// 保留原 Java 类名
struct Code08_YnoiCornfield2 {

    struct Query {
        int l, r, x, op, id;
    };

    static const int MAXN = 100001;

    static const int MAXV = 100000;

    static const int MAXB = 401;

    inline static int n, m, blen;

    inline static int arr[MAXN];

    inline static int bi[MAXN];

    inline static Query query[MAXN];

    inline static int cntq = 0;

    inline static int headq[MAXB];

    inline static int nextq[MAXN];

    inline static int ql[MAXN];

    inline static int qr[MAXN];

    inline static int qid[MAXN];

    inline static int cnts = 0;

    inline static int cnt[MAXN];

    inline static bitset<MAXN> bitSet1;

    inline static bitset<MAXN> bitSet2;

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
            bitSet1[x] = 1;
            bitSet2[MAXV - x] = 1;
        }
    }

    static void del(int x) {
        cnt[x]--;
        if (cnt[x] == 0) {
            bitSet1[x] = 0;
            bitSet2[MAXV - x] = 0;
        }
    }

    static bool calc(int op, int x) {
        if (op == 1) {
            return (bitSet1 & (bitSet1 >> x)).any();
        } else if (op == 2) {
            return (bitSet1 & (bitSet2 >> (MAXV - x))).any();
        } else if (op == 3) {
            for (int f = 1; f * f <= x; f++) {
                if (x % f == 0 && bitSet1[f] && bitSet1[x / f]) {
                    return true;
                }
            }
            return false;
        } else {
            for (int i = 1; i * x <= MAXV; i++) {
                if (bitSet1[i] && bitSet1[i * x]) {
                    return true;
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

    static void special() {
        for (int x = 1; x < blen; x++) {
            if (headq[x] != 0) {
                memset(pre, 0, sizeof(int) * (MAXV + 1));
                memset(dp, 0, sizeof(int) * (n + 1));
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
                    ans[id] = (l <= dp[r]);
                }
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code08_YnoiCornfield2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m;
    C::blen = (int) sqrt(C::MAXV);
    for (int i = 1; i <= C::n; i++) {
        C::bi[i] = (i - 1) / C::blen + 1;
    }
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1, op, l, r, x; i <= C::m; i++) {
        cin >> op >> l >> r >> x;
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
        cout << (C::ans[i] ? "yuno" : "yumi") << '\n';
    }
    return 0;
}
#endif
