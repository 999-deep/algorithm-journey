// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code02_SimpleQuery2
// 题目：一个简单的询问（作者提供的 C++ 版本）· 洛谷 P5268
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code02_SimpleQuery1 完全一样，输入输出用 cin / cout。
//   1 <= n、q <= 5 * 10^4，1 <= arr[i] <= n
// 题目链接：https://www.luogu.com.cn/problem/P5268
// 原文件  ：src/class179/Code02_SimpleQuery2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SimpleQuery2.cpp -o Code02_SimpleQuery2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 简单的询问，C++版
// 给定一个长度为n的数组arr，下标从1到n
// 函数get(l, r, x) = arr[l..r]范围上，数组x出现的次数
// 接下来有q条查询，格式如下
// 查询 l1 r1 l2 r2 : 每种x都算，打印 get(l1, r1, x) * get(l2, r2, x) 的累加和
// 1 <= n、q <= 5 * 10^4
// 1 <= arr[i] <= n
// 测试链接 : https://www.luogu.com.cn/problem/P5268

// 保留原 Java 类名
struct Code02_SimpleQuery2 {

    struct Query {
        int siz1, siz2, op, id;
    };

    static const int MAXN = 50001;

    inline static int n, q, cntq;

    inline static int arr[MAXN];

    inline static Query query[MAXN << 2];

    inline static int bi[MAXN];

    inline static int cnt1[MAXN];
    inline static int cnt2[MAXN];

    inline static long long curAns = 0;

    inline static long long ans[MAXN];

    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.siz1] != bi[b.siz1]) {
            return bi[a.siz1] < bi[b.siz1];
        }
        if (bi[a.siz1] & 1) {
            return a.siz2 < b.siz2;
        } else {
            return a.siz2 > b.siz2;
        }
    }

    static void addQuery(int siz1, int siz2, int op, int id) {
        query[++cntq].siz1 = siz1;
        query[cntq].siz2 = siz2;
        query[cntq].op = op;
        query[cntq].id = id;
    }

    static void compute() {
        int win1 = 0, win2 = 0;
        for (int i = 1; i <= cntq; i++) {
            int job1 = query[i].siz1;
            int job2 = query[i].siz2;
            int op = query[i].op;
            int id = query[i].id;
            while (win1 < job1) {
                win1++;
                cnt1[arr[win1]]++;
                curAns += cnt2[arr[win1]];
            }
            while (win1 > job1) {
                cnt1[arr[win1]]--;
                curAns -= cnt2[arr[win1]];
                win1--;
            }
            while (win2 < job2) {
                win2++;
                cnt2[arr[win2]]++;
                curAns += cnt1[arr[win2]];
            }
            while (win2 > job2) {
                cnt2[arr[win2]]--;
                curAns -= cnt1[arr[win2]];
                win2--;
            }
            ans[id] += curAns * op;
        }
    }

    static void prepare() {
        int blen = (int) sqrt(n);
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= cntq; i++) {
            if (query[i].siz1 > query[i].siz2) {
                swap(query[i].siz1, query[i].siz2);
            }
        }
        sort(query + 1, query + cntq + 1, QueryCmp);
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code02_SimpleQuery2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    cin >> C::q;
    for (int i = 1; i <= C::q; i++) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        C::addQuery(r1, r2, 1, i);
        C::addQuery(r1, l2 - 1, -1, i);
        C::addQuery(l1 - 1, r2, -1, i);
        C::addQuery(l1 - 1, l2 - 1, 1, i);
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::q; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
