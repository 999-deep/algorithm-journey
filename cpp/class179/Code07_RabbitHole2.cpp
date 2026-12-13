// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code07_RabbitHole2
// 题目：掉进兔子洞（作者提供的 C++ 版本）· 洛谷 P4688
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code07_RabbitHole1 完全一样，只是位图换成了 std::bitset。
//   1 <= n、m <= 10^5，1 <= arr[i] <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P4688
// 原文件  ：src/class179/Code07_RabbitHole2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_RabbitHole2.cpp -o Code07_RabbitHole2
//           3 万个 bitset<100001> 静态占约 375MB，Windows 下再加
//           "-Wl,--stack,268435456"
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 掉进兔子洞，C++版
// 三个区间同时出现的数，一个一个删掉，直到无法再删，剩下数字的个数叫做 剩余个数
// A = [1 2 2 3 3 3]    B = [1 2 2 3 3 3]    C = [1 1 2 3 3]
// 删除的过程为，一起删掉一个1、一起删掉一个2、一起删掉2个3，然后状况为
// A = [2 3]    B = [2 3]    C = [1]    剩余个数为5
// 给定一个长度为n的数组arr，下来有m条查询，格式如下
// 查询 l1 r1 l2 r2 l3 r3 : 给定了三个区间，打印剩余个数
// 1 <= n、m <= 10^5
// 1 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P4688

// 保留原 Java 类名
struct Code07_RabbitHole2 {

    struct Query {
        int l, r, id;
    };

    static const int MAXN = 100001;

    static const int MAXT = 30001;

    inline static int n, m;

    inline static int arr[MAXN];

    inline static int sorted[MAXN];

    inline static int bi[MAXN];

    inline static int cnt[MAXN];

    inline static bitset<MAXN> curSet;

    inline static bool hasSet[MAXT];

    inline static bitset<MAXN> bitSet[MAXT];

    inline static Query query[MAXT * 3];

    inline static int ans[MAXT];

    static int kth(int num) {
        int left = 1, right = n, ret = -1;
        while (left <= right) {
            int mid = (left + right) >> 1;
            if (sorted[mid] >= num) {
                ret = mid;
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        }
        return ret;
    }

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
        cnt[x]++;
        curSet[x + cnt[x] - 1] = 1;
    }

    static void del(int x) {
        cnt[x]--;
        curSet[x + cnt[x]] = 0;
    }

    static void compute(int q) {
        int winl = 1, winr = 0;
        for (int i = 1; i <= q; i++) {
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
            if (!hasSet[id]) {
                hasSet[id] = true;
                bitSet[id] = curSet;
            } else {
                bitSet[id] &= curSet;
            }
        }
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            sorted[i] = arr[i];
        }
        sort(sorted + 1, sorted + n + 1);
        for (int i = 1; i <= n; i++) {
            arr[i] = kth(arr[i]);
        }
        int blen = (int) sqrt(n);
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
    }
};

#ifndef NO_MAIN
int main() {
    using C = Code07_RabbitHole2;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    C::prepare();
    for (int t = C::MAXT - 1; C::m > 0; C::m -= t) {
        int k = min(C::m, t);
        memset(C::cnt, 0, sizeof(int) * (C::n + 2));
        memset(C::hasSet, 0, sizeof(bool) * (k + 2));
        memset(C::ans, 0, sizeof(int) * (k + 2));
        C::curSet.reset();
        int cntq = 0, l, r;
        for (int i = 1; i <= k; i++) {
            for (int j = 1; j <= 3; j++) {
                cin >> l >> r;
                C::query[++cntq].l = l;
                C::query[cntq].r = r;
                C::query[cntq].id = i;
                C::ans[i] += r - l + 1;
            }
        }
        sort(C::query + 1, C::query + cntq + 1, C::QueryCmp);
        C::compute(cntq);
        for (int i = 1; i <= k; i++) {
            C::ans[i] -= (int) C::bitSet[i].count() * 3;
        }
        for (int i = 1; i <= k; i++) {
            cout << C::ans[i] << '\n';
        }
    }
    return 0;
}
#endif
