// 机器人聊天对 —— C++ 版（把 Java 文件里被注释掉的 C++ 放开后整理）
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code02_AiRobots2.java
// 题目：n 个机器人给 (x, y, q)，互相看得见且智商差 <= k 就能聊天，求对数
// 测试链接：https://www.luogu.com.cn/problem/CF1045G
// 与 Code02_AiRobots1.cpp 逻辑完全一样：按 y 降序 + CDQ，merge 里用智商滑动窗口 + 树状数组按坐标计数。

#include <algorithm>
#include <iostream>

using namespace std;

const int MAXN = 100001;

struct Node {
    int x, y, q, l, r;
};

int n, k, s;
Node arr[MAXN];
int xv[MAXN];
int tree[MAXN];

inline int lowbit(int i) { return i & -i; }

void add(int i, int v) {
    for (; i <= s; i += lowbit(i)) tree[i] += v;
}

int sum(int i) {
    int ret = 0;
    for (; i > 0; i -= lowbit(i)) ret += tree[i];
    return ret;
}

long long cross(int l, int m, int r) {
    int winl = l, winr = l - 1;
    long long ans = 0;
    for (int i = m + 1; i <= r; i++) {
        const int lo = arr[i].q - k, hi = arr[i].q + k;
        while (winl <= m && arr[winl].q < lo) add(arr[winl++].x, -1);
        while (winr + 1 <= m && arr[winr + 1].q <= hi) add(arr[++winr].x, 1);
        ans += sum(arr[i].r) - sum(arr[i].l - 1);
    }
    for (int i = winl; i <= winr; i++) add(arr[i].x, -1);
    stable_sort(arr + l, arr + r + 1, [](const Node& a, const Node& b) { return a.q < b.q; });
    return ans;
}

long long cdq(int l, int r) {
    if (l == r) return 0;
    int m = (l + r) >> 1;
    return cdq(l, m) + cdq(m + 1, r) + cross(l, m, r);
}

int firstGE(int num) {
    int l = 1, r = s, ans = 1;
    while (l <= r) {
        int m = (l + r) >> 1;
        if (xv[m] >= num) {
            ans = m;
            r = m - 1;
        } else {
            l = m + 1;
        }
    }
    return ans;
}

int firstGT(int num) {
    int l = 1, r = s, ans = s + 1;
    while (l <= r) {
        int m = (l + r) >> 1;
        if (xv[m] > num) {
            ans = m;
            r = m - 1;
        } else {
            l = m + 1;
        }
    }
    return ans;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    for (int i = 1; i <= n; i++) cin >> arr[i].x >> arr[i].y >> arr[i].q;

    for (int i = 1; i <= n; i++) xv[i] = arr[i].x;
    sort(xv + 1, xv + n + 1);
    s = 1;
    for (int i = 2; i <= n; i++)
        if (xv[s] != xv[i]) xv[++s] = xv[i];

    for (int i = 1; i <= n; i++) {
        arr[i].l = firstGE(arr[i].x - arr[i].y);
        arr[i].r = firstGT(arr[i].x + arr[i].y) - 1;
        arr[i].x = firstGE(arr[i].x);
    }
    stable_sort(arr + 1, arr + n + 1, [](const Node& a, const Node& b) { return a.y > b.y; });

    cout << cdq(1, n) << '\n';
    return 0;
}