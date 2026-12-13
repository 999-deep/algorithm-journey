// 序列 —— C++ 版（把 Java 文件里被注释掉的 C++ 放开后整理）
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code03_Sequence2.java
// 题目：只能执行至多一条修改 (x -> v)，求无论如何选择都非降的最长子序列长度
// 测试链接：https://www.luogu.com.cn/problem/P4093
// 与 Code03_Sequence1.cpp 逻辑完全一样：位置 + (v, lv, rv) 三维偏序上的最长链，
// CDQ 分治，左半按 v 排、右半按 lv 排，树状数组下标用 rv 存 dp 的前缀最大值。

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

const int MAXN = 100001;
const int VM = 100000; // 值域上界，代替原版误用的 n

struct Node {
    int i, v, lv, rv;
};

int n, m;
vector<int> v(MAXN), lv(MAXN), rv(MAXN), dp(MAXN);
Node arr[MAXN];
int tree[MAXN];

int lowbit(int i) { return i & -i; }

void more(int i, int num) {
    for (; i <= VM; i += lowbit(i)) tree[i] = max(tree[i], num);
}

int query(int i) {
    int ret = 0;
    for (; i > 0; i -= lowbit(i)) ret = max(ret, tree[i]);
    return ret;
}

void clear(int i) {
    for (; i <= VM; i += lowbit(i)) tree[i] = 0;
}

void cross(int l, int mid, int r) {
    for (int i = l; i <= r; i++) arr[i] = {i, v[i], lv[i], rv[i]};

    sort(arr + l, arr + mid + 1, [](const Node& a, const Node& b) { return a.v < b.v; });
    sort(arr + mid + 1, arr + r + 1, [](const Node& a, const Node& b) { return a.lv < b.lv; });

    int p = l - 1;
    for (int q = mid + 1; q <= r; q++) {
        while (p + 1 <= mid && arr[p + 1].v <= arr[q].lv) {
            ++p;
            more(arr[p].rv, dp[arr[p].i]);
        }
        dp[arr[q].i] = max(dp[arr[q].i], query(arr[q].v) + 1);
    }
    for (int i = l; i <= p; i++) clear(arr[i].rv);
}

void cdq(int l, int r) {
    if (l == r) return;
    int mid = (l + r) >> 1;
    cdq(l, mid);
    cross(l, mid, r);
    cdq(mid + 1, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> v[i];
        lv[i] = rv[i] = v[i];
    }
    for (int i = 1; i <= m; i++) {
        int idx, val;
        cin >> idx >> val;
        lv[idx] = min(lv[idx], val);
        rv[idx] = max(rv[idx], val);
    }
    for (int i = 1; i <= n; i++) dp[i] = 1;

    cdq(1, n);

    int ans = 0;
    for (int i = 1; i <= n; i++) ans = max(ans, dp[i]);
    cout << ans << '\n';
    return 0;
}
