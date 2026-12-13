// 机器人聊天对 —— Java 版直译
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code02_AiRobots1.java
// 题目：n 个机器人，第 i 个位置 xi、视野 yi、智商 qi，能看见 [xi-yi, xi+yi]。
//       两个机器人「互相看得见」且智商差 <= k 就能聊天（互相看得见 <=> |xi-xj| <= min(yi,yj)）。
//       求能聊天的对数。n <= 1e5，k <= 20，x,y,q <= 1e9
// 测试链接：https://www.luogu.com.cn/problem/CF1045G
//        https://codeforces.com/problemset/problem/1045/G
// 做法：先按 y 从大到小排，这样跨区时右半区 y 更小，一对能聊天只取决于右端点的可视区间。
//       CDQ 分治，merge 时左右各自已按 q 有序，用双指针维护智商窗口 [qi-k, qi+k]，
//       窗口里的左端点坐标压进树状数组，右端点查自己 [l,r] 区间内的点数。

#include <bits/stdc++.h>

using namespace std;

const int MAXN = 100001;

struct Node {
    int x, y, q, l, r;
};

int n, k, s;
Node arr[MAXN];
int xv[MAXN];   // 所有坐标去重后的表
int tree[MAXN]; // 树状数组，下标是坐标的排名

void add(int i, int v) {
    while (i <= s) {
        tree[i] += v;
        i += i & -i;
    }
}

int sum(int i) {
    int ret = 0;
    while (i > 0) {
        ret += tree[i];
        i -= i & -i;
    }
    return ret;
}

int query(int l, int r) {
    return sum(r) - sum(l - 1);
}

long long mergeC(int l, int m, int r) {
    int winl = l, winr = l - 1;
    long long ans = 0;
    for (int i = m + 1; i <= r; i++) {
        while (winl <= m && arr[winl].q < arr[i].q - k) {
            add(arr[winl].x, -1);
            winl++;
        }
        while (winr + 1 <= m && arr[winr + 1].q <= arr[i].q + k) {
            winr++;
            add(arr[winr].x, 1);
        }
        ans += query(arr[i].l, arr[i].r);
    }
    for (int i = winl; i <= winr; i++) {
        add(arr[i].x, -1);
    }
    // [l,r] 按 q 稳定排序，供上一层使用
    stable_sort(arr + l, arr + r + 1, [](const Node& a, const Node& b) { return a.q < b.q; });
    return ans;
}

long long cdq(int l, int r) {
    if (l == r) return 0;
    int mid = (l + r) / 2;
    return cdq(l, mid) + cdq(mid + 1, r) + mergeC(l, mid, r);
}

// 第一个 >= num 的排名
int lower(int num) {
    int l = 1, r = s, m, ans = 1;
    while (l <= r) {
        m = (l + r) / 2;
        if (xv[m] >= num) {
            ans = m;
            r = m - 1;
        } else {
            l = m + 1;
        }
    }
    return ans;
}

// 第一个 > num 的排名
int upper(int num) {
    int l = 1, r = s, m, ans = s + 1;
    while (l <= r) {
        m = (l + r) / 2;
        if (xv[m] > num) {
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
        xv[i] = arr[i].x;
    }
    sort(xv + 1, xv + n + 1);
    s = 1;
    for (int i = 2; i <= n; i++) {
        if (xv[s] != xv[i]) {
            xv[++s] = xv[i];
        }
    }
    for (int i = 1; i <= n; i++) {
        // 可视区间的坐标排名（含自己，所以 l <= r 一定成立）
        arr[i].l = lower(arr[i].x - arr[i].y);
        arr[i].r = upper(arr[i].x + arr[i].y) - 1;
        arr[i].x = lower(arr[i].x);
    }
    // y 从大到小
    stable_sort(arr + 1, arr + n + 1, [](const Node& a, const Node& b) { return a.y > b.y; });
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> k;
    for (int i = 1; i <= n; i++) {
        cin >> arr[i].x >> arr[i].y >> arr[i].q;
    }
    prepare();
    cout << cdq(1, n) << '\n';
    return 0;
}