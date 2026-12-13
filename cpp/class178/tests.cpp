// ============================================================
// 第 178 集 自测程序：把 4 道题的 java 版翻译（*1.cpp）和还原的 C++ 版（*2.cpp）
// 一起包进各自的 namespace，用随机小数据跟暴力对拍。
// 编译：g++ -std=c++17 -O2 -Wall -Wl,--stack,268435456 tests.cpp -o tests.exe
// 运行：tests.exe
// ============================================================
#include <bits/stdc++.h>
using namespace std;

#define NO_MAIN

namespace p1 {
#include "Code01_MoOfflineTwice1.cpp"
}
namespace p1b {
#include "Code01_MoOfflineTwice2.cpp"
}
namespace p2 {
#include "Code02_OfflineInversion1.cpp"
}
namespace p2b {
#include "Code02_OfflineInversion2.cpp"
}
namespace p3 {
#include "Code03_Abbi1.cpp"
}
namespace p3b {
#include "Code03_Abbi2.cpp"
}
namespace p4 {
#include "Code04_Gosick1.cpp"
}
namespace p4b {
#include "Code04_Gosick2.cpp"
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
// 题1 区间 k1 二元组（P4887）
// ------------------------------------------------------------
static long long brute01(const vector<int>& a, int l, int r, int k) {
    long long ret = 0;
    for (int i = l; i <= r; i++) {
        for (int j = i + 1; j <= r; j++) {
            if (__builtin_popcount((unsigned) (a[i] ^ a[j])) == k) {
                ret++;
            }
        }
    }
    return ret;
}

static void test01() {
    for (int round = 0; round < 60; round++) {
        int n = rnd(1, 30), m = rnd(1, 30), k = rnd(0, 3);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) a[i] = rnd(0, 31);
        vector<int> L(m + 1), R(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
        }
        vector<long long> want(m + 1);
        for (int i = 1; i <= m; i++) want[i] = brute01(a, L[i], R[i], k);
        for (int who = 0; who < 2; who++) {
            vector<long long> got(m + 1);
            if (who == 0) {
                using C = p1::Code01_MoOfflineTwice1;
                memset(C::headl, 0, sizeof(C::headl));
                memset(C::headr, 0, sizeof(C::headr));
                memset(C::cnt, 0, sizeof(C::cnt));
                memset(C::pre, 0, sizeof(C::pre));
                memset(C::suf, 0, sizeof(C::suf));
                memset(C::ans, 0, sizeof(C::ans));
                C::cntq = C::cntk = 0;
                C::n = n;
                C::m = m;
                C::k = k;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 2; i <= m; i++) {
                    C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
                }
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            } else {
                using C = p1b::Code01_MoOfflineTwice2;
                memset(C::headl, 0, sizeof(C::headl));
                memset(C::headr, 0, sizeof(C::headr));
                memset(C::cnt, 0, sizeof(C::cnt));
                memset(C::pre, 0, sizeof(C::pre));
                memset(C::suf, 0, sizeof(C::suf));
                memset(C::ans, 0, sizeof(C::ans));
                C::cntq = C::cntk = 0;
                C::n = n;
                C::m = m;
                C::k = k;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 2; i <= m; i++) {
                    C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
                }
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            }
            bool ok = true;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) ok = false;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d k=%d", round, who + 1, n, m, k);
            report("T1-MoOfflineTwice", ok, buf);
            if (!ok) return;
        }
    }
}

// ------------------------------------------------------------
// 题2 区间逆序对（P5047）
// ------------------------------------------------------------
static long long brute02(const vector<int>& a, int l, int r) {
    long long ret = 0;
    for (int i = l; i <= r; i++) {
        for (int j = i + 1; j <= r; j++) {
            if (a[i] > a[j]) ret++;
        }
    }
    return ret;
}

static void test02() {
    for (int round = 0; round < 60; round++) {
        int n = rnd(1, 30), m = rnd(1, 30);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) a[i] = rnd(0, 6);
        vector<int> L(m + 1), R(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
        }
        vector<long long> want(m + 1);
        for (int i = 1; i <= m; i++) want[i] = brute02(a, L[i], R[i]);
        for (int who = 0; who < 2; who++) {
            vector<long long> got(m + 1);
            if (who == 0) {
                using C = p2::Code02_OfflineInversion1;
                memset(C::headl, 0, sizeof(C::headl));
                memset(C::headr, 0, sizeof(C::headr));
                memset(C::tree, 0, sizeof(C::tree));
                memset(C::pre, 0, sizeof(C::pre));
                memset(C::suf, 0, sizeof(C::suf));
                memset(C::blockCnt, 0, sizeof(C::blockCnt));
                memset(C::numCnt, 0, sizeof(C::numCnt));
                memset(C::ans, 0, sizeof(C::ans));
                C::cntq = 0;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 2; i <= m; i++) {
                    C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
                }
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            } else {
                using C = p2b::Code02_OfflineInversion2;
                memset(C::headl, 0, sizeof(C::headl));
                memset(C::headr, 0, sizeof(C::headr));
                memset(C::tree, 0, sizeof(C::tree));
                memset(C::pre, 0, sizeof(C::pre));
                memset(C::suf, 0, sizeof(C::suf));
                memset(C::blockCnt, 0, sizeof(C::blockCnt));
                memset(C::numCnt, 0, sizeof(C::numCnt));
                memset(C::ans, 0, sizeof(C::ans));
                C::cntq = 0;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 2; i <= m; i++) {
                    C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
                }
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            }
            bool ok = true;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) ok = false;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d", round, who + 1, n, m);
            report("T2-OfflineInversion", ok, buf);
            if (!ok) return;
        }
    }
}

// ------------------------------------------------------------
// 题3 区间 Abbi 值（P5501）
// 定义：位置值 v 的 k = 区间内严格小于 v 的个数 + 1（并列元素同名次），
// 该位置 Abbi = v * k，区间 Abbi = 所有位置之和。例 [1,2,2,3] = 21、[2,2] = 4。
// ------------------------------------------------------------
static long long brute03(const vector<int>& a, int l, int r) {
    long long ret = 0;
    for (int j = l; j <= r; j++) {
        long long k = 1;
        for (int i = l; i <= r; i++) {
            if (a[i] < a[j]) k++;
        }
        ret += k * a[j];
    }
    return ret;
}

static void test03() {
    for (int round = 0; round < 40; round++) {
        int n = rnd(1, 25), m = rnd(1, 25);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) a[i] = rnd(1, 20);
        vector<int> L(m + 1), R(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
        }
        vector<long long> want(m + 1);
        for (int i = 1; i <= m; i++) want[i] = brute03(a, L[i], R[i]);
        for (int who = 0; who < 2; who++) {
            vector<long long> got(m + 1);
            if (who == 0) {
                using C = p3::Code03_Abbi1;
                memset(C::headq, 0, sizeof(C::headq));
                memset(C::treeCnt, 0, sizeof(C::treeCnt));
                memset(C::treeSum, 0, sizeof(C::treeSum));
                memset(C::pre, 0, sizeof(C::pre));
                memset(C::blockLessCnt, 0, sizeof(C::blockLessCnt));
                memset(C::numLessCnt, 0, sizeof(C::numLessCnt));
                memset(C::blockMoreSum, 0, sizeof(C::blockMoreSum));
                memset(C::numMoreSum, 0, sizeof(C::numMoreSum));
                memset(C::ans, 0, sizeof(C::ans));
                C::cntq = 0;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 2; i <= m; i++) {
                    C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
                }
                for (int i = 1; i <= m; i++) {
                    C::ans[C::query[i].id] += C::preSum[C::query[i].r] - C::preSum[C::query[i].l - 1];
                }
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            } else {
                using C = p3b::Code03_Abbi2;
                memset(C::headq, 0, sizeof(C::headq));
                memset(C::treeCnt, 0, sizeof(C::treeCnt));
                memset(C::treeSum, 0, sizeof(C::treeSum));
                memset(C::pre, 0, sizeof(C::pre));
                memset(C::blockLessCnt, 0, sizeof(C::blockLessCnt));
                memset(C::numLessCnt, 0, sizeof(C::numLessCnt));
                memset(C::blockMoreSum, 0, sizeof(C::blockMoreSum));
                memset(C::numMoreSum, 0, sizeof(C::numMoreSum));
                memset(C::ans, 0, sizeof(C::ans));
                C::cntq = 0;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 2; i <= m; i++) {
                    C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
                }
                for (int i = 1; i <= m; i++) {
                    C::ans[C::query[i].id] += C::preSum[C::query[i].r] - C::preSum[C::query[i].l - 1];
                }
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            }
            bool ok = true;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) ok = false;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d", round, who + 1, n, m);
            report("T3-Abbi", ok, buf);
            if (!ok) return;
        }
    }
}

// ------------------------------------------------------------
// 题4 区间倍数二元组（P5398）
// ------------------------------------------------------------
static long long brute04(const vector<int>& a, int l, int r) {
    long long ret = 0;
    for (int i = l; i <= r; i++) {
        for (int j = l; j <= r; j++) {
            if (i == j) {
                ret++;
            } else if (a[i] % a[j] == 0) {
                ret++;
            }
        }
    }
    return ret;
}

static void test04() {
    for (int round = 0; round < 40; round++) {
        int n = rnd(1, 30), m = rnd(1, 25);
        vector<int> a(n + 1);
        for (int i = 1; i <= n; i++) {
            // 一半落在 1~20（走 LIMIT 内的因子路径），一半放宽到 400（走 num>LIMIT 的倍数路径）
            a[i] = (rnd(0, 1) == 0) ? rnd(1, 20) : rnd(1, 400);
        }
        vector<int> L(m + 1), R(m + 1);
        for (int i = 1; i <= m; i++) {
            L[i] = rnd(1, n);
            R[i] = rnd(L[i], n);
        }
        vector<long long> want(m + 1);
        for (int i = 1; i <= m; i++) want[i] = brute04(a, L[i], R[i]);
        for (int who = 0; who < 2; who++) {
            vector<long long> got(m + 1);
            if (who == 0) {
                using C = p4::Code04_Gosick1;
                memset(C::headf, 0, sizeof(C::headf));
                memset(C::headq, 0, sizeof(C::headq));
                memset(C::xcnt, 0, sizeof(C::xcnt));
                memset(C::vcnt, 0, sizeof(C::vcnt));
                memset(C::pre, 0, sizeof(C::pre));
                memset(C::ans, 0, sizeof(C::ans));
                C::cntq = C::cntf = 0;
                C::maxv = 0;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 2; i <= m; i++) {
                    C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
                }
                for (int i = 1; i <= m; i++) {
                    C::ans[C::query[i].id] += C::query[i].r - C::query[i].l + 1;
                }
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            } else {
                using C = p4b::Code04_Gosick2;
                memset(C::headf, 0, sizeof(C::headf));
                memset(C::headq, 0, sizeof(C::headq));
                memset(C::xcnt, 0, sizeof(C::xcnt));
                memset(C::vcnt, 0, sizeof(C::vcnt));
                memset(C::pre, 0, sizeof(C::pre));
                memset(C::ans, 0, sizeof(C::ans));
                C::cntq = C::cntf = 0;
                C::maxv = 0;
                C::n = n;
                C::m = m;
                for (int i = 1; i <= n; i++) C::arr[i] = a[i];
                for (int i = 1; i <= m; i++) {
                    C::query[i].l = L[i];
                    C::query[i].r = R[i];
                    C::query[i].id = i;
                }
                C::prepare();
                C::compute();
                for (int i = 2; i <= m; i++) {
                    C::ans[C::query[i].id] += C::ans[C::query[i - 1].id];
                }
                for (int i = 1; i <= m; i++) {
                    C::ans[C::query[i].id] += C::query[i].r - C::query[i].l + 1;
                }
                for (int i = 1; i <= m; i++) got[i] = C::ans[i];
            }
            bool ok = true;
            for (int i = 1; i <= m; i++) {
                if (got[i] != want[i]) ok = false;
            }
            char buf[128];
            snprintf(buf, sizeof(buf), "round=%d ver=%d n=%d m=%d", round, who + 1, n, m);
            report("T4-Gosick", ok, buf);
            if (!ok) return;
        }
    }
}

int main() {
    test01();
    test02();
    test03();
    test04();
    printf("pass=%d fail=%d\n", passCnt, failCnt);
    printf(failCnt == 0 ? "all pass\n" : "some failed\n");
    return 0;
}
