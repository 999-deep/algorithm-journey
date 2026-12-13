// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code04_ZeroQuery2
// 题目：累加和为0的最长子数组（作者提供的 C++ 版本）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code04_ZeroQuery1 完全一样，输入输出用 cin / cout。
//   1 <= n、m <= 5 * 10^4
// 题目链接：https://www.luogu.com.cn/problem/SP20644
//           https://www.spoj.com/problems/ZQUERY/
// 原文件  ：src/class177/Code04_ZeroQuery2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_ZeroQuery2.cpp -o Code04_ZeroQuery2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 累加和为0的最长子数组，C++版
// 给定一个长度为n的数组arr，其中只有1和-1两种值
// 一共有m条查询，格式 l r : 打印arr[l..r]范围上，累加和为0的最长子数组长度
// 1 <= n、m <= 5 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/SP20644
// 测试链接 : https://www.spoj.com/problems/ZQUERY/

struct Code04_ZeroQuery2 {

    struct Query {
        int l, r, id;
    };

    static const int MAXN = 50002;

    static const int MAXB = 301;

    inline static int n, m;

    inline static int arr[MAXN];

    inline static Query query[MAXN];

    inline static int sorted[MAXN];

    inline static int cntv;

    inline static int blen, bnum;

    inline static int bi[MAXN];

    inline static int br[MAXB];

    inline static int first[MAXN];

    inline static int mostRight[MAXN];

    inline static int maxDist;

    inline static int ans[MAXN];

    static bool QueryCmp(Query& a, Query& b) {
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

    static int force(int l, int r) {
        int ret = 0;
        for (int i = l; i <= r; i++) {
            if (first[arr[i]] == 0) {
                first[arr[i]] = i;
            } else {
                ret = max(ret, i - first[arr[i]]);
            }
        }
        for (int i = l; i <= r; i++) {
            first[arr[i]] = 0;
        }
        return ret;
    }

    static void addRight(int idx) {
        int num = arr[idx];
        mostRight[num] = idx;
        if (first[num] == 0) {
            first[num] = idx;
        }
        maxDist = max(maxDist, idx - first[num]);
    }

    static void addLeft(int idx) {
        int num = arr[idx];
        if (mostRight[num] == 0) {
            mostRight[num] = idx;
        } else {
            maxDist = max(maxDist, mostRight[num] - idx);
        }
    }

    static void delLeft(int idx) {
        int num = arr[idx];
        if (mostRight[num] == idx) {
            mostRight[num] = 0;
        }
    }

    static void compute() {
        for (int block = 1, qi = 1; block <= bnum && qi <= m; block++) {
            maxDist = 0;
            fill(first + 1, first + cntv + 1, 0);
            fill(mostRight + 1, mostRight + cntv + 1, 0);
            int winl = br[block] + 1, winr = br[block];
            for (; qi <= m && bi[query[qi].l] == block; qi++) {
                int jobl = query[qi].l;
                int jobr = query[qi].r;
                int id = query[qi].id;
                if (jobr <= br[block]) {
                    ans[id] = force(jobl, jobr);
                } else {
                    while (winr < jobr) {
                        addRight(++winr);
                    }
                    int backup = maxDist;
                    while (winl > jobl) {
                        addLeft(--winl);
                    }
                    ans[id] = maxDist;
                    maxDist = backup;
                    while (winl <= br[block]) {
                        delLeft(winl++);
                    }
                }
            }
        }
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            arr[i] += arr[i - 1];
        }
        for (int i = n; i >= 0; i--) {
            arr[i + 1] = arr[i];
        }
        n++;
        for (int i = 1; i <= m; i++) {
            query[i].r++;
        }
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
    using C = Code04_ZeroQuery2;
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
