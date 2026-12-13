// 天使玩偶，C++版，对应 Code06_AngelDoll2.java
// 即原 Java 注释里那段 C++ 代码放开整理后的版本
// 规定(x1, y1)和(x2, y2)之间的距离 = | x1 - x2 | + | y1 - y2 |
// 一开始先给定n个点的位置，接下来有m条操作，每种操作是如下两种类型中的一种
// 操作 1 x y : 在(x, y)位置添加一个点
// 操作 2 x y : 打印已经添加的所有点中，距离(x, y)最近的点有多远
// 1 <= n、m <= 3 * 10^5
// 0 <= x、y <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P4169
//
// 【修正原版越界】原版 MAXV = 1000002：坐标取到 1e6 时 x 自增后 = 1000001，
// v = 1000001，v 再自增 = 1000002，而 tree 合法下标只到 1000001，
// 初始化循环和 more() 都会写 tree[1000002]。这里放大到 1000005。
#include <iostream>
#include <algorithm>

using namespace std;

struct Node {
    int op, x, y, q;
};

bool NodeCmp(Node a, Node b) {
    return a.x < b.x;
}

const int MAXN = 300001;
const int MAXV = 1000005;
const int INF = 1000000001;
int n, m, v;

Node tim[MAXN << 1];
Node arr[MAXN << 1];
int cnte = 0;
int cntq = 0;

int tree[MAXV];

int ans[MAXN];

int lowbit(int i) {
    return i & -i;
}

void more(int i, int num) {
    while (i <= v) {
        tree[i] = max(tree[i], num);
        i += lowbit(i);
    }
}

int query(int i) {
    int ret = -INF;
    while (i > 0) {
        ret = max(ret, tree[i]);
        i -= lowbit(i);
    }
    return ret;
}

void clear(int i) {
    while (i <= v) {
        tree[i] = -INF;
        i += lowbit(i);
    }
}

void merge(int l, int m, int r) {
    int p1, p2;
    for (p1 = l - 1, p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && arr[p1 + 1].x <= arr[p2].x) {
            p1++;
            if (arr[p1].op == 1) {
                more(arr[p1].y, arr[p1].x + arr[p1].y);
            }
        }
        if (arr[p2].op == 2) {
            ans[arr[p2].q] = min(ans[arr[p2].q], arr[p2].x + arr[p2].y - query(arr[p2].y));
        }
    }
    for (int i = l; i <= p1; i++) {
        if (arr[i].op == 1) {
            clear(arr[i].y);
        }
    }
    sort(arr + l, arr + r + 1, NodeCmp);
}

void cdq(int l, int r) {
    if (l == r) {
        return;
    }
    int mid = (l + r) >> 1;
    cdq(l, mid);
    cdq(mid + 1, r);
    merge(l, mid, r);
}

void to1() {
    for (int i = 1; i <= cnte; i++) {
        arr[i] = tim[i];
    }
    cdq(1, cnte);
}

void to2() {
    for (int i = 1; i <= cnte; i++) {
        arr[i] = tim[i];
        arr[i].x = v - arr[i].x;
    }
    cdq(1, cnte);
}

void to3() {
    for (int i = 1; i <= cnte; i++) {
        arr[i] = tim[i];
        arr[i].x = v - arr[i].x;
        arr[i].y = v - arr[i].y;
    }
    cdq(1, cnte);
}

void to4() {
    for (int i = 1; i <= cnte; i++) {
        arr[i] = tim[i];
        arr[i].y = v - arr[i].y;
    }
    cdq(1, cnte);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1, x, y; i <= n; i++) {
        cin >> x >> y;
        tim[++cnte].op = 1;
        tim[cnte].x = ++x;
        tim[cnte].y = ++y;
        v = max(v, max(x, y));
    }
    for (int i = 1, op, x, y; i <= m; i++) {
        cin >> op >> x >> y;
        tim[++cnte].op = op;
        tim[cnte].x = ++x;
        tim[cnte].y = ++y;
        if (op == 2) {
            tim[cnte].q = ++cntq;
        }
        v = max(v, max(x, y));
    }
    v++;
    for (int i = 1; i <= v; i++) {
        tree[i] = -INF;
    }
    for (int i = 1; i <= cntq; i++) {
        ans[i] = INF;
    }
    to1();
    to2();
    to3();
    to4();
    for (int i = 1; i <= cntq; i++) {
        cout << ans[i] << '\n';
    }
    return 0;
}