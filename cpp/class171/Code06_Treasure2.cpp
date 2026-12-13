// 寻找宝藏 —— C++ 版（把 Java 文件里被注释掉的 C++ 放开后整理）
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code06_Treasure2.java
// 题目：四维偏序最大权链 + 方案数，n <= 8e4，模 998244353
// 测试链接：https://www.luogu.com.cn/problem/P4849
// 与 Code06_Treasure1.cpp 逻辑完全一样。

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 80001;
const long long INF = (long long)1e18 + 1;
const int MOD = 998244353;

int n, s;

struct Node {
    int a, b, c, d;
    long long v;
    int i;
    bool left;
};

Node arr[MAXN], tmp1[MAXN], tmp2[MAXN];
int sortd[MAXN];
long long treeVal[MAXN];
int treeCnt[MAXN];
long long dp[MAXN];
int ways[MAXN];

long long qVal;
int qCnt;

inline int lowbit(int i) { return i & -i; }

void more(int i, long long v, int c) {
    for (; i <= s; i += lowbit(i)) {
        if (v > treeVal[i]) {
            treeVal[i] = v;
            treeCnt[i] = c;
        } else if (v == treeVal[i]) {
            treeCnt[i] += c;
            if (treeCnt[i] >= MOD) treeCnt[i] -= MOD;
        }
    }
}

void query(int i) {
    qVal = -INF;
    qCnt = 0;
    for (; i > 0; i -= lowbit(i)) {
        if (treeVal[i] > qVal) {
            qVal = treeVal[i];
            qCnt = treeCnt[i];
        } else if (treeVal[i] == qVal) {
            qCnt += treeCnt[i];
            if (qCnt >= MOD) qCnt -= MOD;
        }
    }
}

void clear(int i) {
    for (; i <= s; i += lowbit(i)) treeVal[i] = -INF, treeCnt[i] = 0;
}

void cross(int l, int mid, int r) {
    for (int i = l; i <= r; i++) tmp2[i] = tmp1[i];
    sort(tmp2 + l, tmp2 + mid + 1, [](const Node& x, const Node& y) { return x.c < y.c; });
    sort(tmp2 + mid + 1, tmp2 + r + 1, [](const Node& x, const Node& y) { return x.c < y.c; });

    int p = l - 1;
    for (int q = mid + 1; q <= r; q++) {
        while (p + 1 <= mid && tmp2[p + 1].c <= tmp2[q].c) {
            ++p;
            if (tmp2[p].left) more(tmp2[p].d, dp[tmp2[p].i], ways[tmp2[p].i]);
        }
        if (!tmp2[q].left) {
            query(tmp2[q].d);
            int id = tmp2[q].i;
            long long cand = qVal + tmp2[q].v;
            if (cand > dp[id]) {
                dp[id] = cand;
                ways[id] = qCnt;
            } else if (cand == dp[id]) {
                ways[id] += qCnt;
                if (ways[id] >= MOD) ways[id] -= MOD;
            }
        }
    }
    for (int i = l; i <= p; i++)
        if (tmp2[i].left) clear(tmp2[i].d);
}

void cdq2(int l, int r) {
    if (l == r) return;
    int mid = (l + r) >> 1;
    cdq2(l, mid);
    cross(l, mid, r);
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

    int m;
    cin >> n >> m;
    (void)m;
    for (int i = 1; i <= n; i++) cin >> arr[i].a >> arr[i].b >> arr[i].c >> arr[i].d >> arr[i].v;

    for (int i = 1; i <= n; i++) sortd[i] = arr[i].d;
    sort(sortd + 1, sortd + n + 1);
    s = 1;
    for (int i = 2; i <= n; i++)
        if (sortd[s] != sortd[i]) sortd[++s] = sortd[i];
    for (int i = 1; i <= n; i++) arr[i].d = (int)(lower_bound(sortd + 1, sortd + s + 1, arr[i].d) - sortd);

    stable_sort(arr + 1, arr + n + 1, [](const Node& x, const Node& y) {
        if (x.a != y.a) return x.a < y.a;
        if (x.b != y.b) return x.b < y.b;
        if (x.c != y.c) return x.c < y.c;
        return x.d < y.d;
    });

    int k = 1;
    for (int i = 2; i <= n; i++) {
        if (arr[k].a == arr[i].a && arr[k].b == arr[i].b && arr[k].c == arr[i].c && arr[k].d == arr[i].d) {
            arr[k].v += arr[i].v;
        } else {
            arr[++k] = arr[i];
        }
    }
    n = k;

    for (int i = 1; i <= n; i++) {
        arr[i].i = i;
        dp[i] = arr[i].v;
        ways[i] = 1;
    }
    for (int i = 1; i <= s; i++) treeVal[i] = -INF, treeCnt[i] = 0;

    cdq1(1, n);

    long long best = 0;
    int total = 0;
    for (int i = 1; i <= n; i++) best = max(best, dp[i]);
    for (int i = 1; i <= n; i++)
        if (dp[i] == best) {
            total += ways[i];
            if (total >= MOD) total -= MOD;
        }

    cout << best << '\n' << total % MOD << '\n';
    return 0;
}