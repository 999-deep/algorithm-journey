// 德丽莎世界第一可爱 —— C++ 版（把 Java 文件里被注释掉的 C++ 放开后整理）
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code05_Cute2.java
// 题目：四维偏序上的最大权链，n <= 5e4，坐标 |1e5|，收益 |1e9|
// 测试链接：https://www.luogu.com.cn/problem/P5621
// 与 Code05_Cute1.cpp 逻辑完全一样，只是写法更 C++ 一些。

#include <algorithm>
#include <iostream>

using namespace std;

const int MAXN = 50001;
const long long INF = (long long)1e18 + 1;

int n, s;

struct Node {
    int a, b, c, d;
    long long v;
    int i;
    bool left;
};

Node arr[MAXN], tmp1[MAXN], tmp2[MAXN];
int sortd[MAXN];
long long tree[MAXN];
long long dp[MAXN];

inline int lowbit(int i) { return i & -i; }

void more(int i, long long num) {
    for (; i <= s; i += lowbit(i)) tree[i] = max(tree[i], num);
}

long long query(int i) {
    long long ret = -INF;
    for (; i > 0; i -= lowbit(i)) ret = max(ret, tree[i]);
    return ret;
}

void clear(int i) {
    for (; i <= s; i += lowbit(i)) tree[i] = -INF;
}

bool cmpC(const Node& x, const Node& y) { return x.c < y.c; }

void mergeC(int l, int mid, int r) {
    for (int i = l; i <= r; i++) tmp2[i] = tmp1[i];
    sort(tmp2 + l, tmp2 + mid + 1, cmpC);
    sort(tmp2 + mid + 1, tmp2 + r + 1, cmpC);

    int p = l - 1;
    for (int q = mid + 1; q <= r; q++) {
        while (p + 1 <= mid && tmp2[p + 1].c <= tmp2[q].c) {
            ++p;
            if (tmp2[p].left) more(tmp2[p].d, dp[tmp2[p].i]);
        }
        if (!tmp2[q].left) {
            dp[tmp2[q].i] = max(dp[tmp2[q].i], query(tmp2[q].d) + tmp2[q].v);
        }
    }
    for (int i = l; i <= p; i++)
        if (tmp2[i].left) clear(tmp2[i].d);
}

void cdq2(int l, int r) {
    if (l == r) return;
    int mid = (l + r) >> 1;
    cdq2(l, mid);
    mergeC(l, mid, r);
    cdq2(mid + 1, r);
}

void cdq1(int l, int r) {
    if (l == r) return;
    int mid = (l + r) >> 1;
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

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; i++) cin >> arr[i].a >> arr[i].b >> arr[i].c >> arr[i].d >> arr[i].v;

    // d 离散化
    for (int i = 1; i <= n; i++) sortd[i] = arr[i].d;
    sort(sortd + 1, sortd + n + 1);
    s = 1;
    for (int i = 2; i <= n; i++)
        if (sortd[s] != sortd[i]) sortd[++s] = sortd[i];
    for (int i = 1; i <= n; i++) arr[i].d = (int)(lower_bound(sortd + 1, sortd + s + 1, arr[i].d) - sortd);

    sort(arr + 1, arr + n + 1, [](const Node& x, const Node& y) {
        if (x.a != y.a) return x.a < y.a;
        if (x.b != y.b) return x.b < y.b;
        if (x.c != y.c) return x.c < y.c;
        if (x.d != y.d) return x.d < y.d;
        return x.v > y.v;
    });

    // 四维全同的合并，只累加正收益
    int m = 1;
    for (int i = 2; i <= n; i++) {
        if (arr[m].a == arr[i].a && arr[m].b == arr[i].b && arr[m].c == arr[i].c && arr[m].d == arr[i].d) {
            if (arr[i].v > 0) arr[m].v += arr[i].v;
        } else {
            arr[++m] = arr[i];
        }
    }
    n = m;

    for (int i = 1; i <= n; i++) {
        arr[i].i = i;
        dp[i] = arr[i].v;
    }
    for (int i = 1; i <= s; i++) tree[i] = -INF;

    cdq1(1, n);

    long long ans = -INF;
    for (int i = 1; i <= n; i++) ans = max(ans, dp[i]);
    cout << ans << '\n';
    return 0;
}