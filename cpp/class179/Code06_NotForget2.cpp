// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code06_NotForget2
// 题目：盼君勿忘（作者提供的 C++ 版本）· 洛谷 P5072
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code06_NotForget1 完全一样，输入输出用 cin / cout。
//   1 <= n、m、arr[i] <= 10^5，1 <= p <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P5072
// 原文件  ：src/class179/Code06_NotForget2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_NotForget2.cpp -o Code06_NotForget2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 盼君勿忘，C++版
// 一个序列中每种数字只保留一个，得到的累加和，叫做去重累加和
// 给定一个长度为n的数组arr，接下来是m条查询，查询格式如下
// 查询 l r p : arr[l..r]范围上，每个子序列的去重累加和，都累加起来 % p 的结果打印
// 1 <= n、m、arr[i] <= 10^5
// 1 <= p <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P5072

// 保留原 Java 类名
struct Code06_NotForget2 {

    struct Query {
        int l, r, p, id;
    };

    static const int MAXN = 100001;

    static const int MAXB = 401;

    inline static int n, m;

    inline static int arr[MAXN];

    inline static Query query[MAXN];

    inline static int bi[MAXN];

    inline static int head;

    inline static int lst[MAXN];

    inline static int nxt[MAXN];

    inline static int cnt[MAXN];

    inline static long long sum[MAXN];

    inline static long long smlPower[MAXB];

    inline static long long bigPower[MAXB];

    inline static long long ans[MAXN];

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

    static void addNode(int x) {
        lst[head] = x;
        nxt[x] = head;
        head = x;
    }

    static void delNode(int x) {
        if (x == head) {
            head = nxt[head];
            lst[head] = 0;
            nxt[x] = 0;
        } else {
            nxt[lst[x]] = nxt[x];
            lst[nxt[x]] = lst[x];
            lst[x] = 0;
            nxt[x] = 0;
        }
    }

    static void add(int num) {
        if (cnt[num] > 0) {
            sum[cnt[num]] -= num;
        }
        if (cnt[num] > 0 && sum[cnt[num]] == 0) {
            delNode(cnt[num]);
        }
        cnt[num]++;
        if (cnt[num] > 0 && sum[cnt[num]] == 0) {
            addNode(cnt[num]);
        }
        if (cnt[num] > 0) {
            sum[cnt[num]] += num;
        }
    }

    static void del(int num) {
        if (cnt[num] > 0) {
            sum[cnt[num]] -= num;
        }
        if (cnt[num] > 0 && sum[cnt[num]] == 0) {
            delNode(cnt[num]);
        }
        cnt[num]--;
        if (cnt[num] > 0 && sum[cnt[num]] == 0) {
            addNode(cnt[num]);
        }
        if (cnt[num] > 0) {
            sum[cnt[num]] += num;
        }
    }

    static void setAns(int len, int p, int id) {
        int blockLen = (int) sqrt(len);
        int blockNum = (len + blockLen - 1) / blockLen;
        smlPower[0] = 1;
        for (int i = 1; i <= blockLen; i++) {
            smlPower[i] = (smlPower[i - 1] << 1) % p;
        }
        bigPower[0] = 1;
        for (int i = 1; i <= blockNum; i++) {
            bigPower[i] = (bigPower[i - 1] * smlPower[blockLen]) % p;
        }
        long long res = 0, p1, p2, tmp;
        p1 = bigPower[len / blockLen] * smlPower[len % blockLen] % p;
        for (int t = head; t > 0; t = nxt[t]) {
            p2 = bigPower[(len - t) / blockLen] * smlPower[(len - t) % blockLen] % p;
            tmp = (p1 - p2) * sum[t] % p;
            res = ((res + tmp) % p + p) % p;
        }
        ans[id] = res;
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= m; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int jobp = query[i].p;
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
            setAns(jobr - jobl + 1, jobp, id);
        }
    }

    static void prepare() {
        int blen = (int) sqrt(n);
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        sort(query + 1, query + m + 1, QueryCmp);
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code06_NotForget2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1; i <= C::m; i++) {
        cin >> C::query[i].l >> C::query[i].r >> C::query[i].p;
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
