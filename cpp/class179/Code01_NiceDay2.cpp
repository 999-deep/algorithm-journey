// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code01_NiceDay2
// 题目：美好的每一天（作者提供的 C++ 版本）· 洛谷 P3604
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code01_NiceDay1 完全一样，输入输出用 cin / cout。
//   1 <= n、m <= 6 * 10^4
// 题目链接：https://www.luogu.com.cn/problem/P3604
// 原文件  ：src/class179/Code01_NiceDay2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_NiceDay2.cpp -o Code01_NiceDay2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 美好的每一天，C++版
// 给定一个长度为n的字符串str，其中都是小写字母
// 如果一个子串重新排列字符之后能成为回文串，那么该子串叫做达标子串
// 接下来有m条查询，格式为 l r : 打印str[l..r]范围上有多少达标子串
// 1 <= n、m <= 6 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P3604

// 保留原 Java 类名
struct Code01_NiceDay2 {

    struct Query {
        int l, r, id;
    };

    static const int MAXN = 60002;

    static const int MAXV = 1 << 26;

    inline static int n, m;

    inline static int arr[MAXN];

    inline static Query query[MAXN];

    inline static int bi[MAXN];

    inline static int cnt[MAXV];

    inline static long long curAns = 0;

    inline static long long ans[MAXN];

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

    static void add(int s) {
        curAns += cnt[s];
        cnt[s]++;
        for (int i = 0; i < 26; i++) {
            curAns += cnt[s ^ (1 << i)];
        }
    }

    static void del(int s) {
        cnt[s]--;
        curAns -= cnt[s];
        for (int i = 0; i < 26; i++) {
            curAns -= cnt[s ^ (1 << i)];
        }
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= m; i++) {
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
        for (int i = 1; i <= n; i++) {
            arr[i] ^= arr[i - 1];
        }
        for (int i = n; i >= 0; i--) {
            arr[i + 1] = arr[i];
        }
        n++;
        int blen = (int) sqrt(n);
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= m; i++) {
            query[i].r++;
        }
        sort(query + 1, query + m + 1, QueryCmp);
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code01_NiceDay2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m;
    char c;
    for (int i = 1; i <= C::n; i++) {
        cin >> c;
        C::arr[i] = 1 << (c - 'a');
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
