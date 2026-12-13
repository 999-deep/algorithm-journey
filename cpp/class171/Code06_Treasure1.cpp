// 寻找宝藏 —— Java 版直译
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code06_Treasure1.java
// 题目：n 个宝藏，每个有 a,b,c,d 四个属性值和收益 v。任意顺序拿，每次拿的四维都不得小于上一次。
//       求最大收益，以及有多少种最佳拿取方法（对 998244353 取余）。1 <= n <= 8*10^4，全为正数
// 测试链接：https://www.luogu.com.cn/problem/P4849
// 做法：和 Code05 一样的「CDQ 套 CDQ」四维偏序，只是树状数组同时维护
//       前缀最大值 + 取得该最大值的方案数，dp/cnt 一起转移。

#include <bits/stdc++.h>

using namespace std;

const int MAXN = 80001;
const long long INF = (long long)(1e18 + 1);
const int MOD = 998244353;

int n, s;

struct Node {
    int a, b, c, d;
    int i;
    long long v;
    bool left;
};

Node arr[MAXN];
Node tmp1[MAXN];
Node tmp2[MAXN];
int sortd[MAXN];

long long treeVal[MAXN];
int treeCnt[MAXN];

long long dp[MAXN];
int cnt[MAXN];

void more(int i, long long v, int c) {
    while (i <= s) {
        if (v > treeVal[i]) {
            treeVal[i] = v;
            treeCnt[i] = c % MOD;
        } else if (v == treeVal[i]) {
            treeCnt[i] = (int)((treeCnt[i] + c) % MOD);
        }
        i += i & -i;
    }
}

long long queryVal;
int queryCnt;

void query(int i) {
    queryVal = -INF;
    queryCnt = 0;
    while (i > 0) {
        if (treeVal[i] > queryVal) {
            queryVal = treeVal[i];
            queryCnt = treeCnt[i];
        } else if (treeVal[i] == queryVal) {
            queryCnt = (int)((queryCnt + treeCnt[i]) % MOD);
        }
        i -= i & -i;
    }
}

void clear(int i) {
    while (i <= s) {
        treeVal[i] = -INF;
        treeCnt[i] = 0;
        i += i & -i;
    }
}

void mergeC(int l, int mid, int r) {
    for (int i = l; i <= r; i++) {
        tmp2[i] = tmp1[i];
    }
    sort(tmp2 + l, tmp2 + mid + 1, [](const Node& x, const Node& y) { return x.c < y.c; });
    sort(tmp2 + mid + 1, tmp2 + r + 1, [](const Node& x, const Node& y) { return x.c < y.c; });

    int p1 = l - 1;
    for (int p2 = mid + 1; p2 <= r; p2++) {
        while (p1 + 1 <= mid && tmp2[p1 + 1].c <= tmp2[p2].c) {
            p1++;
            if (tmp2[p1].left) {
                more(tmp2[p1].d, dp[tmp2[p1].i], cnt[tmp2[p1].i]);
            }
        }
        if (!tmp2[p2].left) {
            query(tmp2[p2].d);
            int id = tmp2[p2].i;
            if (queryVal + tmp2[p2].v > dp[id]) {
                dp[id] = queryVal + tmp2[p2].v;
                cnt[id] = queryCnt;
            } else if (queryVal + tmp2[p2].v == dp[id]) {
                cnt[id] = (int)((cnt[id] + queryCnt) % MOD);
            }
        }
    }
    for (int i = l; i <= p1; i++) {
        if (tmp2[i].left) {
            clear(tmp2[i].d);
        }
    }
}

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

int lower(int x) {
    int l = 1, r = s, ans = 1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (sortd[mid] >= x) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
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
    // 四维升序；四维相同的保持原有次序（Java 的对象排序是稳定的）
    stable_sort(arr + 1, arr + n + 1, [](const Node& x, const Node& y) {
        if (x.a != y.a) return x.a < y.a;
        if (x.b != y.b) return x.b < y.b;
        if (x.c != y.c) return x.c < y.c;
        return x.d < y.d;
    });
    int m = 1;
    for (int i = 2; i <= n; i++) {
        if (arr[m].a == arr[i].a && arr[m].b == arr[i].b && arr[m].c == arr[i].c && arr[m].d == arr[i].d) {
            arr[m].v += arr[i].v;
        } else {
            arr[++m] = arr[i];
        }
    }
    n = m;
    for (int i = 1; i <= n; i++) {
        arr[i].i = i;
        dp[i] = arr[i].v;
        cnt[i] = 1;
    }
    for (int i = 1; i <= s; i++) {
        treeVal[i] = -INF;
        treeCnt[i] = 0;
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    {
        int m;
        cin >> m; // 这题的 m 没有用处，读掉即可
        (void)m;
    }
    for (int i = 1; i <= n; i++) {
        cin >> arr[i].a >> arr[i].b >> arr[i].c >> arr[i].d >> arr[i].v;
    }
    prepare();
    cdq1(1, n);

    long long best = 0;
    int ways = 0;
    for (int i = 1; i <= n; i++) {
        best = max(best, dp[i]);
    }
    for (int i = 1; i <= n; i++) {
        if (dp[i] == best) {
            ways = (int)((ways + cnt[i]) % MOD);
        }
    }
    cout << best << '\n' << ways % MOD << '\n';
    return 0;
}