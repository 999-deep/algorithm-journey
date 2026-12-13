// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code05_MoDelUndo2
// 题目：只删回滚莫队入门题（区间 mex，作者提供的 C++ 版本）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code05_MoDelUndo1 完全一样，输入输出用 cin / cout。
//   0 <= n、m、arr[i] <= 2 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P4137
// 原文件  ：src/class177/Code05_MoDelUndo2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_MoDelUndo2.cpp -o Code05_MoDelUndo2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 只删回滚莫队入门题，C++版
// 本题最优解为主席树，讲解158，题目2，已经讲述
// 给定一个长度为n的数组arr，一共有m条查询，格式如下
// 查询 l r : 打印arr[l..r]内没有出现过的最小自然数，注意0是自然数
// 0 <= n、m、arr[i] <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4137

struct Code05_MoDelUndo2 {

    struct Query {
        int l, r, id;
    };

    static const int MAXN = 200001;

    static const int MAXB = 501;

    inline static int n, m;

    inline static int arr[MAXN];

    inline static Query query[MAXN];

    inline static int blen, bnum;

    inline static int bi[MAXN];

    inline static int bl[MAXB];

    inline static int cnt[MAXN];

    inline static int mex;

    inline static int ans[MAXN];

    static bool QueryCmp(Query& a, Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        return b.r < a.r;
    }

    static void del(int num) {
        if (--cnt[num] == 0) {
            mex = min(mex, num);
        }
    }

    static void add(int num) {
        cnt[num]++;
    }

    static void compute() {
        for (int i = 1; i <= n; i++) {
            cnt[arr[i]]++;
        }
        mex = 0;
        while (cnt[mex] != 0) {
            mex++;
        }
        int winl = 1, winr = n;
        for (int block = 1, qi = 1; block <= bnum && qi <= m; block++) {
            while (winl < bl[block]) {
                del(arr[winl++]);
            }
            int beforeJob = mex;
            for (; qi <= m && bi[query[qi].l] == block; qi++) {
                int jobl = query[qi].l;
                int jobr = query[qi].r;
                int id = query[qi].id;
                while (winr > jobr) {
                    del(arr[winr--]);
                }
                int backup = mex;
                while (winl < jobl) {
                    del(arr[winl++]);
                }
                ans[id] = mex;
                mex = backup;
                while (winl > bl[block]) {
                    add(arr[--winl]);
                }
            }
            while (winr < n) {
                add(arr[++winr]);
            }
            mex = beforeJob;
        }
    }

    static void prepare() {
        blen = (int) sqrt(n);
        bnum = (n + blen - 1) / blen;
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= bnum; i++) {
            bl[i] = (i - 1) * blen + 1;
        }
        sort(query + 1, query + m + 1, QueryCmp);
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code05_MoDelUndo2;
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
