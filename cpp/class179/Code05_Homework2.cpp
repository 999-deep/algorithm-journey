// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code05_Homework2
// 题目：作业（作者提供的 C++ 版本）· 洛谷 P4396
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code05_Homework1 完全一样，输入输出用 cin / cout。
//   1 <= 所有数据 <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P4396
// 原文件  ：src/class179/Code05_Homework2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Homework2.cpp -o Code05_Homework2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 作业，C++版
// 给定一个长度为n的数组arr，接下来有m条查询，格式如下
// 查询 l r a b : 打印arr[l..r]范围上的两个答案
//                答案1，数值范围在[a, b]的数字个数
//                答案2，数值范围在[a, b]的数字种数
// 1 <= 所有数据 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4396

// 保留原 Java 类名
struct Code05_Homework2 {

    struct Query {
        int l, r, a, b, id;
    };

    static const int MAXN = 100001;

    static const int MAXV = 100000;

    static const int MAXB = 401;

    inline static int n, m;

    inline static int arr[MAXN];

    inline static Query query[MAXN];

    inline static int bi[MAXN];

    inline static int bl[MAXB];

    inline static int br[MAXB];

    inline static int numCnt[MAXN];

    inline static int blockCnt[MAXB];

    inline static int blockKind[MAXB];

    inline static int ans1[MAXN];

    inline static int ans2[MAXN];

    static bool QueryCmp(const Query& x, const Query& y) {
        if (bi[x.l] != bi[y.l]) {
            return bi[x.l] < bi[y.l];
        }
        if (bi[x.l] & 1) {
            return x.r < y.r;
        } else {
            return x.r > y.r;
        }
    }

    static void add(int x) {
        numCnt[x]++;
        blockCnt[bi[x]]++;
        if (numCnt[x] == 1) {
            blockKind[bi[x]]++;
        }
    }

    static void del(int x) {
        numCnt[x]--;
        blockCnt[bi[x]]--;
        if (numCnt[x] == 0) {
            blockKind[bi[x]]--;
        }
    }

    static void setAns(int a, int b, int id) {
        if (bi[a] == bi[b]) {
            for (int i = a; i <= b; i++) {
                if (numCnt[i] > 0) {
                    ans1[id] += numCnt[i];
                    ans2[id]++;
                }
            }
        } else {
            for (int i = a; i <= br[bi[a]]; i++) {
                if (numCnt[i] > 0) {
                    ans1[id] += numCnt[i];
                    ans2[id]++;
                }
            }
            for (int i = bl[bi[b]]; i <= b; i++) {
                if (numCnt[i] > 0) {
                    ans1[id] += numCnt[i];
                    ans2[id]++;
                }
            }
            for (int i = bi[a] + 1; i <= bi[b] - 1; i++) {
                ans1[id] += blockCnt[i];
                ans2[id] += blockKind[i];
            }
        }
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= m; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int joba = query[i].a;
            int jobb = query[i].b;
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
            setAns(joba, jobb, id);
        }
    }

    static void prepare() {
        int blen = (int) sqrt(MAXV);
        int bnum = (MAXV + blen - 1) / blen;
        for (int i = 1; i <= MAXV; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= bnum; i++) {
            bl[i] = (i - 1) * blen + 1;
            br[i] = min(i * blen, MAXV);
        }
        sort(query + 1, query + m + 1, QueryCmp);
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code05_Homework2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1; i <= C::m; i++) {
        cin >> C::query[i].l >> C::query[i].r >> C::query[i].a >> C::query[i].b;
        C::query[i].id = i;
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        cout << C::ans1[i] << ' ' << C::ans2[i] << '\n';
    }
    return 0;
}
#endif
