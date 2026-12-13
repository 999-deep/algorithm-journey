// 德丽莎世界第一可爱 —— Java 版直译
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code05_Cute1.java
// 题目：n 只怪兽，每只有 a,b,c,d 四个能力值，打败的收益 v。可以任意顺序打，
//       每次打的四维都不得小于上一只。求最大收益（至少要打一只，收益可能全为负）。
//       1 <= n <= 5*10^4，|a|,|b|,|c|,|d| <= 1e5，|v| <= 1e9
// 测试链接：https://www.luogu.com.cn/problem/P5621
// 做法：这就是「四维偏序上的最大权链」，CDQ 套 CDQ：
//   外层 cdq1 按 a（先排好序的下标）分治，把左半的贡献推给右半；
//   外层 merge 时 tmp1 整段按 b 稳定排序，再交给内层 cdq2 —— 内层按 b 的次序分治，
//   于是 b 维由分治的左右归属保证，c 维靠双指针扫，d 维靠树状数组查前缀最大值。
//   注意 Java 版会被两个点卡超时（题目只按 C++ 的时间限设计），C++ 版 Code05_Cute2 能过。

#include <bits/stdc++.h>

using namespace std;

const int MAXN = 50001;
const long long INF = (long long)(1e18 + 1);

int n, s;

struct Node {
    int a, b, c, d;
    int i;
    long long v;
    bool left; // 是否是原左组的对象
};

Node arr[MAXN];
int sortd[MAXN];
Node tmp1[MAXN];
Node tmp2[MAXN];
long long tree[MAXN];
long long dp[MAXN];

void more(int i, long long num) {
    while (i <= s) {
        tree[i] = max(tree[i], num);
        i += i & -i;
    }
}

long long query(int i) {
    long long ret = -INF;
    while (i > 0) {
        ret = max(ret, tree[i]);
        i -= i & -i;
    }
    return ret;
}

void clear(int i) {
    while (i <= s) {
        tree[i] = -INF;
        i += i & -i;
    }
}

void mergeC(int l, int m, int r) {
    for (int i = l; i <= r; i++) {
        tmp2[i] = tmp1[i];
    }
    sort(tmp2 + l, tmp2 + m + 1, [](const Node& x, const Node& y) { return x.c < y.c; });
    sort(tmp2 + m + 1, tmp2 + r + 1, [](const Node& x, const Node& y) { return x.c < y.c; });

    int p1 = l - 1;
    for (int p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && tmp2[p1 + 1].c <= tmp2[p2].c) {
            p1++;
            if (tmp2[p1].left) {
                more(tmp2[p1].d, dp[tmp2[p1].i]);
            }
        }
        if (!tmp2[p2].left) {
            dp[tmp2[p2].i] = max(dp[tmp2[p2].i], query(tmp2[p2].d) + tmp2[p2].v);
        }
    }
    for (int i = l; i <= p1; i++) {
        if (tmp2[i].left) {
            clear(tmp2[i].d);
        }
    }
}

// tmp1[l..r] 中所有对象已经按 b 稳定排序，让每个原左组对象影响后面每个原右组对象
void cdq2(int l, int r) {
    if (l == r) return;
    int mid = (l + r) / 2;
    cdq2(l, mid);
    mergeC(l, mid, r);
    cdq2(mid + 1, r);
}

void cdq1(int l, int r) {
    if (l == r) return;
    int mid = (l + r) / 2;
    cdq1(l, mid);
    for (int i = l; i <= r; i++) {
        tmp1[i] = arr[i];
        tmp1[i].left = i <= mid;
    }
    sort(tmp1 + l, tmp1 + r + 1, [](const Node& x, const Node& y) {
        if (x.b != y.b) return x.b < y.b;
        return x.i < y.i;
    });
    cdq2(l, r);
    cdq1(mid + 1, r);
}

int lower(int num) {
    int l = 1, r = s, m, ans = 1;
    while (l <= r) {
        m = (l + r) / 2;
        if (sortd[m] >= num) {
            ans = m;
            r = m - 1;
        } else {
            l = m + 1;
        }
    }
    return ans;
}

void prepare() {
    for (int i = 1; i <= n; i++) {
        sortd[i] = arr[i].d;
    }
    sort(sortd + 1, sortd + n + 1);
    s = 1;
    for (int i = 2; i <= n; i++) {
        if (sortd[s] != sortd[i]) {
            sortd[++s] = sortd[i];
        }
    }
    for (int i = 1; i <= n; i++) {
        arr[i].d = lower(arr[i].d);
    }
    // 四维升序，四维相同则收益大的在前
    sort(arr + 1, arr + n + 1, [](const Node& x, const Node& y) {
        if (x.a != y.a) return x.a < y.a;
        if (x.b != y.b) return x.b < y.b;
        if (x.c != y.c) return x.c < y.c;
        if (x.d != y.d) return x.d < y.d;
        return x.v > y.v;
    });
    // 四维完全相同的合并：正收益才值得加
    int m = 1;
    for (int i = 2; i <= n; i++) {
        if (arr[m].a == arr[i].a && arr[m].b == arr[i].b && arr[m].c == arr[i].c && arr[m].d == arr[i].d) {
            if (arr[i].v > 0) {
                arr[m].v += arr[i].v;
            }
        } else {
            arr[++m] = arr[i];
        }
    }
    n = m;
    for (int i = 1; i <= n; i++) {
        arr[i].i = i;
        dp[i] = arr[i].v;
    }
    for (int i = 1; i <= s; i++) {
        tree[i] = -INF;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i].a >> arr[i].b >> arr[i].c >> arr[i].d >> arr[i].v;
    }
    prepare();
    cdq1(1, n);

    long long ans = -INF;
    for (int i = 1; i <= n; i++) {
        ans = max(ans, dp[i]);
    }
    cout << ans << '\n';
    return 0;
}