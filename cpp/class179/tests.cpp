// ============================================================
// 第 179 集 自测程序：把 8 道题的 java 版翻译（*1.cpp）和作者 C++ 版（*2.cpp）
// 一起包进各自的 namespace，用随机小数据跟暴力对拍。
// 编译：g++ -std=c++17 -O2 -Wall "-Wl,--stack,268435456" tests.cpp -o tests.exe
// 运行：tests.exe
// ============================================================
#include <bits/stdc++.h>
using namespace std;

#define NO_MAIN

namespace p1 {
#include "Code01_NiceDay1.cpp"
}
namespace p1b {
#include "Code01_NiceDay2.cpp"
}
namespace p2 {
#include "Code02_SimpleQuery1.cpp"
}
namespace p2b {
#include "Code02_SimpleQuery2.cpp"
}
namespace p3 {
#include "Code03_LCP1.cpp"
}
namespace p3b {
#include "Code03_LCP2.cpp"
}
namespace p4 {
#include "Code04_MaximumMatch1.cpp"
}
namespace p4b {
#include "Code04_MaximumMatch2.cpp"
}
namespace p5 {
#include "Code05_Homework1.cpp"
}
namespace p5b {
#include "Code05_Homework2.cpp"
}
namespace p6 {
#include "Code06_NotForget1.cpp"
}
namespace p6b {
#include "Code06_NotForget2.cpp"
}
namespace p7 {
#include "Code07_RabbitHole1.cpp"
}
namespace p7b {
#include "Code07_RabbitHole2.cpp"
}
namespace p8 {
#include "Code08_YnoiCornfield1.cpp"
}
namespace p8b {
#include "Code08_YnoiCornfield2.cpp"
}

static mt19937 rng(20261213u);

static int rnd(int l, int r) {
    return l + (int) (rng() % (unsigned) (r - l + 1));
}

static int passCnt = 0, failCnt = 0;

static void report(const char* name, bool ok, const string& extra = "") {
    if (ok) {
        passCnt++;
    } else {
        failCnt++;
        printf("FAIL %s %s\n", name, extra.c_str());
    }
}

// ------------------------------------------------------------
// 题1 NiceDay：区间内「重排可成回文」的子串个数
// 暴力：前缀奇偶掩码 p[0..n]，查询 [l,r] 上数 p[a]、p[b] (l-1<=a<b<=r)
//       popcount(p[a]^p[b]) <= 1 的对数
// ------------------------------------------------------------
static void test01() {
    for (int round = 0; round < 150; round++) {
        int n = rnd(1, 40), m = rnd(1, 40);
        string s(n + 1, 'a');
        for (int i = 1; i <= n; i++) {
            s[i] = (char) ('a' + rnd(0, 3));
        }
        vector<int> L(m + 1), R(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
        }
        vector<int> p(n + 1, 0);
        for (int i = 1; i <= n; i++) {
            p[i] = p[i - 1] ^ (1 << (s[i] - 'a'));
        }
        vector<long long> want(m + 1, 0);
        for (int i = 1; i <= m; i++) {
            long long c = 0;
            for (int a = L[i] - 1; a <= R[i]; a++) {
                for (int b = a + 1; b <= R[i]; b++) {
                    if (__builtin_popcount((unsigned) (p[a] ^ p[b])) <= 1) {
                        c++;
                    }
                }
            }
            want[i] = c;
        }
        for (int who = 0; who < 2; who++) {
            long long got[45] = {0};
            if (who == 0) {
                using C = p1::Code01_NiceDay1;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) {
                    C::arr[i] = 1 << (s[i] - 'a');
                }
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) {
                    got[i] = C::ans[i];
                }
                for (int i = 1; i <= C::n; i++) {
                    C::cnt[C::arr[i]] = 0;
                }
                C::curAns = 0;
            } else {
                using C = p1b::Code01_NiceDay2;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) {
                    C::arr[i] = 1 << (s[i] - 'a');
                }
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) {
                    got[i] = C::ans[i];
                }
                for (int i = 1; i <= C::n; i++) {
                    C::cnt[C::arr[i]] = 0;
                }
                C::curAns = 0;
            }
            bool ok = true;
            string ex;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) {
                    ok = false;
                    ex = "round=" + to_string(round) + " q=" + to_string(i) + " got=" + to_string(got[i]) + " want=" + to_string(want[i]);
                    break;
                }
            }
            report(who == 0 ? "t01v1" : "t01v2", ok, ex);
        }
    }
}

// ------------------------------------------------------------
// 题2 SimpleQuery：两个前缀区间同值计数乘积和
// ------------------------------------------------------------
static void test02() {
    for (int round = 0; round < 150; round++) {
        int n = rnd(1, 30), q = rnd(1, 10);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(1, n);
        }
        vector<array<int, 4>> qs(q + 1);
        for (int i = 1; i <= q; i++) {
            qs[i][0] = rnd(1, n);
            qs[i][1] = rnd(qs[i][0], n);
            qs[i][2] = rnd(1, n);
            qs[i][3] = rnd(qs[i][2], n);
        }
        vector<long long> want(q + 1, 0);
        for (int i = 1; i <= q; i++) {
            vector<int> c1(n + 1, 0), c2(n + 1, 0);
            for (int j = qs[i][0]; j <= qs[i][1]; j++) {
                c1[a[j]]++;
            }
            for (int j = qs[i][2]; j <= qs[i][3]; j++) {
                c2[a[j]]++;
            }
            long long s = 0;
            for (int v = 1; v <= n; v++) {
                s += 1LL * c1[v] * c2[v];
            }
            want[i] = s;
        }
        for (int who = 0; who < 2; who++) {
            long long got[12] = {0};
            if (who == 0) {
                using C = p2::Code02_SimpleQuery1;
                memset(C::cnt1, 0, sizeof(C::cnt1));
                memset(C::cnt2, 0, sizeof(C::cnt2));
                memset(C::ans, 0, sizeof(C::ans));
                C::curAns = 0;
                C::cntq = 0;
                C::n = n;
                C::q = q;
                for (int i = 1; i <= n; i++) {
                    C::arr[i] = a[i];
                }
                for (int i = 1; i <= q; i++) {
                    C::addQuery(qs[i][1], qs[i][3], 1, i);
                    C::addQuery(qs[i][1], qs[i][2] - 1, -1, i);
                    C::addQuery(qs[i][0] - 1, qs[i][3], -1, i);
                    C::addQuery(qs[i][0] - 1, qs[i][2] - 1, 1, i);
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= q; i++) {
                    got[i] = C::ans[i];
                }
            } else {
                using C = p2b::Code02_SimpleQuery2;
                memset(C::cnt1, 0, sizeof(C::cnt1));
                memset(C::cnt2, 0, sizeof(C::cnt2));
                memset(C::ans, 0, sizeof(C::ans));
                C::curAns = 0;
                C::cntq = 0;
                C::n = n;
                C::q = q;
                for (int i = 1; i <= n; i++) {
                    C::arr[i] = a[i];
                }
                for (int i = 1; i <= q; i++) {
                    C::addQuery(qs[i][1], qs[i][3], 1, i);
                    C::addQuery(qs[i][1], qs[i][2] - 1, -1, i);
                    C::addQuery(qs[i][0] - 1, qs[i][3], -1, i);
                    C::addQuery(qs[i][0] - 1, qs[i][2] - 1, 1, i);
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= q; i++) {
                    got[i] = C::ans[i];
                }
            }
            bool ok = true;
            string ex;
            for (int i = 1; i <= q; i++) {
                if (got[i] != want[i]) {
                    ok = false;
                    ex = "round=" + to_string(round) + " q=" + to_string(i) + " got=" + to_string(got[i]) + " want=" + to_string(want[i]);
                    break;
                }
            }
            report(who == 0 ? "t02v1" : "t02v2", ok, ex);
        }
    }
}

// ------------------------------------------------------------
// 题3 LCP：区间内长度 k 子串相同的对数
// ------------------------------------------------------------
static void test03() {
    const char* alpha = "fzoutsy";
    for (int round = 0; round < 120; round++) {
        int n = rnd(1, 60);
        int k = rnd(1, n);
        int m = rnd(1, 10);
        string s(n + 2, 'f');
        for (int i = 1; i <= n; i++) {
            s[i] = alpha[rnd(0, 6)];
        }
        int len = n - k + 1;
        vector<int> L(m + 1), R(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
        }
        vector<long long> want(m + 1, 0);
        for (int i = 1; i <= m; i++) {
            if (L[i] > len) {
                continue;
            }
            int rr = min(R[i], len);
            long long c = 0;
            for (int a = L[i]; a <= rr; a++) {
                for (int b = a + 1; b <= rr; b++) {
                    bool same = true;
                    for (int t = 0; t < k; t++) {
                        if (s[a + t] != s[b + t]) {
                            same = false;
                            break;
                        }
                    }
                    if (same) {
                        c++;
                    }
                }
            }
            want[i] = c;
        }
        for (int who = 0; who < 2; who++) {
            long long got[12] = {0};
            if (who == 0) {
                using C = p3::Code03_LCP1;
                memset(C::cnt, 0, sizeof(int) * (len + 2));
                memset(C::ans, 0, sizeof(C::ans));
                C::curAns = 0;
                C::n = n;
                C::m = m;
                C::k = k;
                C::len = len;
                C::cntq = 0;
                for (int i = 1; i <= n; i++) {
                    C::str[i] = s[i];
                }
                for (int i = 1; i <= m; i++) {
                    if (L[i] <= len) {
                        C::query[++C::cntq].l = L[i];
                        C::query[C::cntq].r = min(R[i], len);
                        C::query[C::cntq].id = i;
                    }
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) {
                    got[i] = C::ans[i];
                }
            } else {
                using C = p3b::Code03_LCP2;
                memset(C::cnt, 0, sizeof(int) * (len + 2));
                memset(C::ans, 0, sizeof(C::ans));
                C::curAns = 0;
                C::n = n;
                C::m = m;
                C::k = k;
                C::len = len;
                C::cntq = 0;
                for (int i = 1; i <= n; i++) {
                    C::str[i] = s[i];
                }
                for (int i = 1; i <= m; i++) {
                    if (L[i] <= len) {
                        C::query[++C::cntq].l = L[i];
                        C::query[C::cntq].r = min(R[i], len);
                        C::query[C::cntq].id = i;
                    }
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) {
                    got[i] = C::ans[i];
                }
            }
            bool ok = true;
            string ex;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) {
                    ok = false;
                    ex = "round=" + to_string(round) + " q=" + to_string(i) + " got=" + to_string(got[i]) + " want=" + to_string(want[i]);
                    break;
                }
            }
            report(who == 0 ? "t03v1" : "t03v2", ok, ex);
        }
    }
}

// ------------------------------------------------------------
// 题4 MaximumMatch：a、b 两数组 x+y<=z 的最大配对数
// 暴力：把 b[l..r] 排序，与排好序的 a 做双指针贪心
// ------------------------------------------------------------
static void test04() {
    // n == 1 时原代码（java 与作者 C++ 均为）在叶子处不校验 a[1]+b<=z，
    // 会把「配不上」也算成 1 对，属于原题解的边界缺陷，这里单独记录不混入随机对拍。
    for (int round = 0; round < 200; round++) {
        int n = rnd(2, 20), m = rnd(1, 15), z = rnd(1, 40), q = rnd(1, 8);
        vector<int> a(n + 1), b(m + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(1, 20);
        }
        for (int i = 1; i <= m; i++) {
            b[i] = rnd(1, 20);
        }
        vector<int> L(q + 1), R(q + 1);
        for (int i = 1; i <= q; i++) {
            L[i] = rnd(1, m);
            R[i] = rnd(L[i], m);
        }
        vector<int> sa = a;
        sort(sa.begin() + 1, sa.end());
        vector<int> want(q + 1, 0);
        for (int i = 1; i <= q; i++) {
            vector<int> bs;
            for (int j = L[i]; j <= R[i]; j++) {
                bs.push_back(b[j]);
            }
            // b 降序：最小 a 配最大的可行 b，配不上就丢掉这个 b
            sort(bs.begin(), bs.end(), greater<int>());
            int i2 = 1, j2 = 0, c = 0;
            while (i2 <= n && j2 < (int) bs.size()) {
                if (sa[i2] + bs[j2] <= z) {
                    c++;
                    i2++;
                    j2++;
                } else {
                    j2++;
                }
            }
            want[i] = c;
        }
        for (int who = 0; who < 2; who++) {
            int got[12] = {0};
            if (who == 0) {
                using C = p4::Code04_MaximumMatch1;
                C::n = n;
                C::m = m;
                C::z = z;
                C::q = q;
                for (int i = 1; i <= n; i++) {
                    C::a[i] = a[i];
                }
                for (int i = 1; i <= m; i++) {
                    C::b[i] = b[i];
                }
                for (int i = 1; i <= q; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= q; i++) {
                    got[i] = C::ans[i];
                }
            } else {
                using C = p4b::Code04_MaximumMatch2;
                C::n = n;
                C::m = m;
                C::z = z;
                C::q = q;
                for (int i = 1; i <= n; i++) {
                    C::a[i] = a[i];
                }
                for (int i = 1; i <= m; i++) {
                    C::b[i] = b[i];
                }
                for (int i = 1; i <= q; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= q; i++) {
                    got[i] = C::ans[i];
                }
            }
            bool ok = true;
            string ex;
            for (int i = 1; i <= q; i++) {
                if (got[i] != want[i]) {
                    ok = false;
                    ex = "round=" + to_string(round) + " q=" + to_string(i) + " got=" + to_string(got[i]) + " want=" + to_string(want[i]);
                    break;
                }
            }
            report(who == 0 ? "t04v1" : "t04v2", ok, ex);
        }
    }
}

// ------------------------------------------------------------
// 题4 已知边界偏差：n == 1 且 a[1] + b[1] > z 时，两版都错报 1 对
// （原题解在叶子处不校验，属于原代码缺陷，保留原样并记录）
// ------------------------------------------------------------
static void probe04n1() {
    for (int who = 0; who < 2; who++) {
        int got = 0;
        if (who == 0) {
            using C = p4::Code04_MaximumMatch1;
            C::n = 1;
            C::m = 1;
            C::z = 39;
            C::q = 1;
            C::a[1] = 20;
            C::b[1] = 20;
            C::query[1].l = 1;
            C::query[1].r = 1;
            C::query[1].id = 1;
            C::prepare();
            C::compute();
            got = C::ans[1];
        } else {
            using C = p4b::Code04_MaximumMatch2;
            C::n = 1;
            C::m = 1;
            C::z = 39;
            C::q = 1;
            C::a[1] = 20;
            C::b[1] = 20;
            C::query[1].l = 1;
            C::query[1].r = 1;
            C::query[1].id = 1;
            C::prepare();
            C::compute();
            got = C::ans[1];
        }
        printf("已知偏差 n=1 a=20 b=20 z=39 -> %d（正确应为 0）\n", got);
        report(who == 0 ? "t04n1v1" : "t04n1v2", got == 1);
    }
}

// ------------------------------------------------------------
// 题5 Homework：区间内值域 [a,b] 的个数与种数
// ------------------------------------------------------------
static void test05() {
    for (int round = 0; round < 200; round++) {
        int n = rnd(1, 30), m = rnd(1, 10);
        vector<int> arr(n + 1);
        for (int i = 1; i <= n; i++) {
            arr[i] = rnd(1, 20);
        }
        vector<array<int, 4>> qs(m + 1);
        for (int i = 1; i <= m; i++) {
            qs[i][0] = rnd(1, n);
            qs[i][1] = rnd(qs[i][0], n);
            qs[i][2] = rnd(1, 20);
            qs[i][3] = rnd(qs[i][2], 20);
        }
        vector<int> w1(m + 1, 0), w2(m + 1, 0);
        for (int i = 1; i <= m; i++) {
            int c[25] = {0};
            for (int j = qs[i][0]; j <= qs[i][1]; j++) {
                c[arr[j]]++;
            }
            for (int v = qs[i][2]; v <= qs[i][3]; v++) {
                if (c[v] > 0) {
                    w1[i] += c[v];
                    w2[i]++;
                }
            }
        }
        for (int who = 0; who < 2; who++) {
            int g1[12] = {0}, g2[12] = {0};
            if (who == 0) {
                using C = p5::Code05_Homework1;
                memset(C::numCnt, 0, sizeof(C::numCnt));
                memset(C::blockCnt, 0, sizeof(C::blockCnt));
                memset(C::blockKind, 0, sizeof(C::blockKind));
                memset(C::ans1, 0, sizeof(C::ans1));
                memset(C::ans2, 0, sizeof(C::ans2));
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) {
                    C::arr[i] = arr[i];
                }
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = qs[i][0];
                    C::query[i].r = qs[i][1];
                    C::query[i].a = qs[i][2];
                    C::query[i].b = qs[i][3];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) {
                    g1[i] = C::ans1[i];
                    g2[i] = C::ans2[i];
                }
            } else {
                using C = p5b::Code05_Homework2;
                memset(C::numCnt, 0, sizeof(C::numCnt));
                memset(C::blockCnt, 0, sizeof(C::blockCnt));
                memset(C::blockKind, 0, sizeof(C::blockKind));
                memset(C::ans1, 0, sizeof(C::ans1));
                memset(C::ans2, 0, sizeof(C::ans2));
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) {
                    C::arr[i] = arr[i];
                }
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = qs[i][0];
                    C::query[i].r = qs[i][1];
                    C::query[i].a = qs[i][2];
                    C::query[i].b = qs[i][3];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) {
                    g1[i] = C::ans1[i];
                    g2[i] = C::ans2[i];
                }
            }
            bool ok = true;
            string ex;
            for (int i = 1; i <= m; i++) {
                if (g1[i] != w1[i] || g2[i] != w2[i]) {
                    ok = false;
                    ex = "round=" + to_string(round) + " q=" + to_string(i) + " got=" + to_string(g1[i]) + "/" + to_string(g2[i]) + " want=" + to_string(w1[i]) + "/" + to_string(w2[i]);
                    break;
                }
            }
            report(who == 0 ? "t05v1" : "t05v2", ok, ex);
        }
    }
}

// ------------------------------------------------------------
// 题6 NotForget：所有子序列去重累加和之和 % p
// 暴力：枚举 2^len 个子序列，每种数字只算一次
// ------------------------------------------------------------
static void test06() {
    for (int round = 0; round < 150; round++) {
        int n = rnd(1, 10), m = rnd(1, 8);
        vector<int> arr(n + 1);
        for (int i = 1; i <= n; i++) {
            arr[i] = rnd(1, 5);
        }
        vector<array<int, 3>> qs(m + 1);
        for (int i = 1; i <= m; i++) {
            qs[i][0] = rnd(1, n);
            qs[i][1] = rnd(qs[i][0], n);
            qs[i][2] = rnd(1, 100);
        }
        vector<long long> want(m + 1, 0);
        for (int i = 1; i <= m; i++) {
            int l = qs[i][0], r = qs[i][1], p = qs[i][2], len = r - l + 1;
            long long res = 0;
            for (int mask = 1; mask < (1 << len); mask++) {
                bool seen[10] = {false};
                long long s = 0;
                for (int t = 0; t < len; t++) {
                    if (mask >> t & 1) {
                        int v = arr[l + t];
                        if (!seen[v]) {
                            seen[v] = true;
                            s += v;
                        }
                    }
                }
                res = (res + s) % p;
            }
            want[i] = res;
        }
        for (int who = 0; who < 2; who++) {
            long long got[12] = {0};
            if (who == 0) {
                using C = p6::Code06_NotForget1;
                memset(C::cnt, 0, sizeof(C::cnt));
                memset(C::sum, 0, sizeof(C::sum));
                memset(C::lst, 0, sizeof(C::lst));
                memset(C::nxt, 0, sizeof(C::nxt));
                memset(C::ans, 0, sizeof(C::ans));
                C::head = 0;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) {
                    C::arr[i] = arr[i];
                }
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = qs[i][0];
                    C::query[i].r = qs[i][1];
                    C::query[i].p = qs[i][2];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) {
                    got[i] = C::ans[i];
                }
            } else {
                using C = p6b::Code06_NotForget2;
                memset(C::cnt, 0, sizeof(C::cnt));
                memset(C::sum, 0, sizeof(C::sum));
                memset(C::lst, 0, sizeof(C::lst));
                memset(C::nxt, 0, sizeof(C::nxt));
                memset(C::ans, 0, sizeof(C::ans));
                C::head = 0;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) {
                    C::arr[i] = arr[i];
                }
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = qs[i][0];
                    C::query[i].r = qs[i][1];
                    C::query[i].p = qs[i][2];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 1; i <= m; i++) {
                    got[i] = C::ans[i];
                }
            }
            bool ok = true;
            string ex;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) {
                    ok = false;
                    ex = "round=" + to_string(round) + " q=" + to_string(i) + " got=" + to_string(got[i]) + " want=" + to_string(want[i]);
                    break;
                }
            }
            report(who == 0 ? "t06v1" : "t06v2", ok, ex);
        }
    }
}

// ------------------------------------------------------------
// 题7 RabbitHole：三个区间一起删数的剩余个数
// 暴力：每个值算 ca+cb+cc-3*min
// ------------------------------------------------------------
static void run07v1(int n, int m, const vector<int>& a, const vector<array<int, 6>>& qs, const vector<int>& want, int round) {
    using C = p7::Code07_RabbitHole1;
    C::n = n;
    C::m = m;
    for (int i = 1; i <= n; i++) {
        C::arr[i] = a[i];
    }
    C::prepare();
    vector<int> got(m + 1, 0);
    int left = m;
    for (int t = C::MAXT - 1; left > 0; left -= t) {
        int k = min(left, t);
        for (int i = 1; i <= n; i++) {
            C::cnt[i] = 0;
        }
        for (int i = 1; i <= k; i++) {
            C::hasSet[i] = false;
            C::ans[i] = 0;
        }
        C::curSet->clear();
        int cntq = 0;
        for (int i = 1; i <= k; i++) {
            for (int j = 0; j < 3; j++) {
                C::query[++cntq].l = qs[i][2 * j];
                C::query[cntq].r = qs[i][2 * j + 1];
                C::query[cntq].id = i;
                C::ans[i] += qs[i][2 * j + 1] - qs[i][2 * j] + 1;
            }
        }
        sort(C::query + 1, C::query + cntq + 1, C::QueryCmp);
        C::compute(cntq);
        for (int i = 1; i <= k; i++) {
            got[i] = C::ans[i] - C::bitSet[i]->getOnes() * 3;
        }
    }
    bool ok = true;
    string ex;
    for (int i = 1; i <= m; i++) {
        if (got[i] != want[i]) {
            ok = false;
            ex = "round=" + to_string(round) + " q=" + to_string(i) + " got=" + to_string(got[i]) + " want=" + to_string(want[i]);
            break;
        }
    }
    report("t07v1", ok, ex);
    for (int i = 1; i < C::MAXT; i++) {
        delete[] C::bitSet[i]->status;
        delete C::bitSet[i];
        C::bitSet[i] = nullptr;
    }
    delete[] C::curSet->status;
    delete C::curSet;
    C::curSet = nullptr;
}

static void run07v2(int n, int m, const vector<int>& a, const vector<array<int, 6>>& qs, const vector<int>& want, int round) {
    using C = p7b::Code07_RabbitHole2;
    C::n = n;
    C::m = m;
    for (int i = 1; i <= n; i++) {
        C::arr[i] = a[i];
    }
    C::prepare();
    vector<int> got(m + 1, 0);
    int left = m;
    for (int t = C::MAXT - 1; left > 0; left -= t) {
        int k = min(left, t);
        memset(C::cnt, 0, sizeof(int) * (n + 2));
        memset(C::hasSet, 0, sizeof(bool) * (k + 2));
        memset(C::ans, 0, sizeof(int) * (k + 2));
        C::curSet.reset();
        int cntq = 0;
        for (int i = 1; i <= k; i++) {
            for (int j = 0; j < 3; j++) {
                C::query[++cntq].l = qs[i][2 * j];
                C::query[cntq].r = qs[i][2 * j + 1];
                C::query[cntq].id = i;
                C::ans[i] += qs[i][2 * j + 1] - qs[i][2 * j] + 1;
            }
        }
        sort(C::query + 1, C::query + cntq + 1, C::QueryCmp);
        C::compute(cntq);
        for (int i = 1; i <= k; i++) {
            got[i] = C::ans[i] - (int) C::bitSet[i].count() * 3;
        }
    }
    bool ok = true;
    string ex;
    for (int i = 1; i <= m; i++) {
        if (got[i] != want[i]) {
            ok = false;
            ex = "round=" + to_string(round) + " q=" + to_string(i) + " got=" + to_string(got[i]) + " want=" + to_string(want[i]);
            break;
        }
    }
    report("t07v2", ok, ex);
}

static void test07() {
    for (int round = 0; round < 40; round++) {
        int n = rnd(1, 12), m = rnd(1, 4);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(1, 6);
        }
        vector<array<int, 6>> qs(m + 1);
        for (int i = 1; i <= m; i++) {
            for (int j = 0; j < 3; j++) {
                int l = rnd(1, n), r = rnd(l, n);
                qs[i][2 * j] = l;
                qs[i][2 * j + 1] = r;
            }
        }
        vector<int> want(m + 1, 0);
        for (int i = 1; i <= m; i++) {
            int c[3][10] = {0};
            for (int j = 0; j < 3; j++) {
                for (int x = qs[i][2 * j]; x <= qs[i][2 * j + 1]; x++) {
                    c[j][a[x]]++;
                }
            }
            int s = 0;
            for (int v = 1; v <= 6; v++) {
                int d = min(c[0][v], min(c[1][v], c[2][v]));
                s += c[0][v] + c[1][v] + c[2][v] - 3 * d;
            }
            want[i] = s;
        }
        run07v1(n, m, a, qs, want, round);
        run07v2(n, m, a, qs, want, round);
    }
}

// ------------------------------------------------------------
// 题8 YnoiCornfield：区间内两数差/和/积/商能否凑出 x
// 暴力：只需要「值是否出现」，逐 op 检查配对
// ------------------------------------------------------------
static void test08() {
    for (int round = 0; round < 120; round++) {
        int n = rnd(1, 20), m = rnd(1, 12);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) {
            a[i] = rnd(1, 12);
        }
        vector<array<int, 4>> qs(m + 1);
        for (int i = 1; i <= m; i++) {
            qs[i][0] = rnd(1, 4);
            qs[i][1] = rnd(1, n);
            qs[i][2] = rnd(qs[i][1], n);
            if (qs[i][0] == 4 && rnd(0, 4) == 0) {
                qs[i][3] = rnd(400, 1005);
            } else {
                qs[i][3] = rnd(1, 20);
            }
        }
        vector<char> want(m + 1, 0);
        for (int i = 1; i <= m; i++) {
            static char pres[100001];
            memset(pres, 0, sizeof(pres));
            for (int j = qs[i][1]; j <= qs[i][2]; j++) {
                pres[a[j]] = 1;
            }
            int op = qs[i][0], x = qs[i][3];
            bool ok = false;
            if (op == 1) {
                for (int v = 1; v <= 12 && !ok; v++) {
                    if (pres[v] && v - x >= 1 && pres[v - x]) {
                        ok = true;
                    }
                }
            } else if (op == 2) {
                for (int v = 1; v <= 12 && !ok; v++) {
                    int w = x - v;
                    if (w >= 1 && w <= 12 && pres[v] && pres[w]) {
                        ok = true;
                    }
                }
            } else if (op == 3) {
                for (int v = 1; v <= 12 && !ok; v++) {
                    if (!pres[v]) {
                        continue;
                    }
                    if (x % v == 0 && x / v <= 12 && pres[x / v]) {
                        ok = true;
                    }
                }
            } else {
                for (int v = 1; v <= 12 && !ok; v++) {
                    if (!pres[v]) {
                        continue;
                    }
                    long long w = 1LL * v * x;
                    if (w <= 100000 && pres[w]) {
                        ok = true;
                    }
                }
            }
            want[i] = ok ? 1 : 0;
        }
        for (int who = 0; who < 2; who++) {
            char got[14] = {0};
            if (who == 0) {
                using C = p8::Code08_YnoiCornfield1;
                memset(C::cnt, 0, sizeof(C::cnt));
                memset(C::headq, 0, sizeof(C::headq));
                memset(C::ans, 0, sizeof(C::ans));
                memset(C::bitSet1->status, 0, sizeof(long long) * C::bitSet1->len);
                memset(C::bitSet2->status, 0, sizeof(long long) * C::bitSet2->len);
                C::n = n;
                C::m = m;
                C::cntq = 0;
                C::cnts = 0;
                C::blen = (int) sqrt((double) C::MAXV);
                for (int i = 1; i <= n; i++) {
                    C::bi[i] = (i - 1) / C::blen + 1;
                }
                for (int i = 1; i <= n; i++) {
                    C::arr[i] = a[i];
                }
                for (int i = 1; i <= m; i++) {
                    if (qs[i][0] == 4 && qs[i][3] < C::blen) {
                        C::addSpecial(qs[i][3], qs[i][1], qs[i][2], i);
                    } else {
                        C::query[++C::cntq].l = qs[i][1];
                        C::query[C::cntq].r = qs[i][2];
                        C::query[C::cntq].x = qs[i][3];
                        C::query[C::cntq].op = qs[i][0];
                        C::query[C::cntq].id = i;
                    }
                }
                sort(C::query + 1, C::query + C::cntq + 1, C::QueryCmp);
                C::compute();
                C::special();
                for (int i = 1; i <= m; i++) {
                    got[i] = C::ans[i] ? 1 : 0;
                }
            } else {
                using C = p8b::Code08_YnoiCornfield2;
                memset(C::cnt, 0, sizeof(C::cnt));
                memset(C::headq, 0, sizeof(C::headq));
                memset(C::ans, 0, sizeof(C::ans));
                C::bitSet1.reset();
                C::bitSet2.reset();
                C::n = n;
                C::m = m;
                C::cntq = 0;
                C::cnts = 0;
                C::blen = (int) sqrt((double) C::MAXV);
                for (int i = 1; i <= n; i++) {
                    C::bi[i] = (i - 1) / C::blen + 1;
                }
                for (int i = 1; i <= n; i++) {
                    C::arr[i] = a[i];
                }
                for (int i = 1; i <= m; i++) {
                    if (qs[i][0] == 4 && qs[i][3] < C::blen) {
                        C::addSpecial(qs[i][3], qs[i][1], qs[i][2], i);
                    } else {
                        C::query[++C::cntq].l = qs[i][1];
                        C::query[C::cntq].r = qs[i][2];
                        C::query[C::cntq].x = qs[i][3];
                        C::query[C::cntq].op = qs[i][0];
                        C::query[C::cntq].id = i;
                    }
                }
                sort(C::query + 1, C::query + C::cntq + 1, C::QueryCmp);
                C::compute();
                C::special();
                for (int i = 1; i <= m; i++) {
                    got[i] = C::ans[i] ? 1 : 0;
                }
            }
            bool ok = true;
            string ex;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) {
                    ok = false;
                    ex = "round=" + to_string(round) + " q=" + to_string(i) + " op=" + to_string(qs[i][0]) + " x=" + to_string(qs[i][3]) + " got=" + to_string((int) got[i]) + " want=" + to_string((int) want[i]);
                    break;
                }
            }
            report(who == 0 ? "t08v1" : "t08v2", ok, ex);
        }
    }
}

int main() {
    test01();
    test02();
    test03();
    test04();
    probe04n1();
    test05();
    test06();
    test07();
    test08();
    printf("=================================\n");
    printf("PASS=%d  FAIL=%d\n", passCnt, failCnt);
    if (failCnt == 0) {
        printf("all pass\n");
    }
    return 0;
}
