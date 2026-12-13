// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code01_MoAddUndo2
// 题目：只增回滚莫队入门题（区间最大重要度，作者提供的 C++ 版本）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code01_MoAddUndo1 完全一样，输入输出用 cin / cout。
//   1 <= n、m <= 10^5，1 <= arr[i] <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/AT_joisc2014_c
// 原文件  ：src/class177/Code01_MoAddUndo2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MoAddUndo2.cpp -o Code01_MoAddUndo2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 只增回滚莫队入门题，C++版
// 给定一个长度为n的数组arr，下面定义重要度的概念
// 如果一段范围上，数字x出现c次，那么这个数字的重要度为x * c
// 范围上的最大重要度，就是该范围上，每种数字的重要度，取最大值
// 一共有m条查询，格式 l r : 打印arr[l..r]范围上的最大重要度
// 1 <= n、m <= 10^5
// 1 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/AT_joisc2014_c

struct Code01_MoAddUndo2 {

    struct Query {
        int l, r, id;
    };

    static const int MAXN = 100001;

    static const int MAXB = 401;

    inline static int n, m;

    inline static int arr[MAXN];

    inline static Query query[MAXN];

    inline static int sorted[MAXN];

    inline static int cntv;

    inline static int blen, bnum;

    inline static int bi[MAXN];

    inline static int br[MAXB];

    inline static int cnt[MAXN];

    inline static long long curAns = 0;

    inline static long long ans[MAXN];

    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        return a.r < b.r;
    }

    static int kth(int num) {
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

    static long long force(int l, int r) {
        long long ret = 0;
        for (int i = l; i <= r; i++) {
            cnt[arr[i]]++;
        }
        for (int i = l; i <= r; i++) {
            ret = max(ret, 1LL * cnt[arr[i]] * sorted[arr[i]]);
        }
        for (int i = l; i <= r; i++) {
            cnt[arr[i]]--;
        }
        return ret;
    }

    static void add(int num) {
        cnt[num]++;
        curAns = max(curAns, 1LL * cnt[num] * sorted[num]);
    }

    static void del(int num) {
        cnt[num]--;
    }

    static void compute() {
        for (int block = 1, qi = 1; block <= bnum && qi <= m; block++) {
            curAns = 0;
            fill(cnt + 1, cnt + cntv + 1, 0);
            int winl = br[block] + 1, winr = br[block];
            for (; qi <= m && bi[query[qi].l] == block; qi++) {
                int jobl = query[qi].l;
                int jobr = query[qi].r;
                int id = query[qi].id;
                if (jobr <= br[block]) {
                    ans[id] = force(jobl, jobr);
                } else {
                    while (winr < jobr) {
                        add(arr[++winr]);
                    }
                    long long backup = curAns;
                    while (winl > jobl) {
                        add(arr[--winl]);
                    }
                    ans[id] = curAns;
                    curAns = backup;
                    while (winl <= br[block]) {
                        del(arr[winl++]);
                    }
                }
            }
        }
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
        blen = (int) sqrt(n);
        bnum = (n + blen - 1) / blen;
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= bnum; i++) {
            br[i] = min(i * blen, n);
        }
        sort(query + 1, query + m + 1, QueryCmp);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code01_MoAddUndo2;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1; i <= C::m; i++) {
        cin >> C::query[i].l >> C::query[i].r;
        C::query[i].id = i;
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
