// ============================================================
// 第 205 集【挺难】K-D树  ·  Code04_SimpleProblem3
// 题目：简单的题（动态加点 + 矩形内点权和，强制在线）
//   1 x y v 加点；2 x1 y1 x2 y2 矩形求和；op=3 结束；全部异或 lastAns。
// 题目链接：https://www.luogu.com.cn/problem/P4148
// 原文件  ：src/class205/Code04_SimpleProblem3.java（java 版，二进制分组代替替罪羊重建）
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SimpleProblem3.cpp -o Code04c
// 说明    ：P4148 卡空间，java 版过不去，思路以 C++ 版为准。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 动态 K-D 树，二进制分组：第 p 组恰好装 2^p 个点，装满了就往下游进位合并
struct Code04_SimpleProblem3 {

    inline static const int MAXN = 200001;
    inline static const int MAXP = 19;
    inline static const int INF = 1 << 30;

    inline static int n;

    inline static int x[MAXN];
    inline static int y[MAXN];
    inline static int v[MAXN];
    inline static int cntkdt;

    // root[p] 是第 p 组的根，p 组装 2^p 个点
    inline static int root[MAXP];

    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static int sum[MAXN];
    inline static int xmin[MAXN];
    inline static int xmax[MAXN];
    inline static int ymin[MAXN];
    inline static int ymax[MAXN];

    inline static int arr[MAXN];

    inline static mt19937 rng{(unsigned) chrono::steady_clock::now().time_since_epoch().count()};

    static void init(int qx, int qy, int qv) {
        cntkdt++;
        x[cntkdt] = qx;
        y[cntkdt] = qy;
        v[cntkdt] = qv;
        ls[cntkdt] = 0;
        rs[cntkdt] = 0;
        sum[cntkdt] = qv;
        xmin[cntkdt] = xmax[cntkdt] = qx;
        ymin[cntkdt] = ymax[cntkdt] = qy;
    }

    static void maintain(int i) {
        sum[i] = v[i] + sum[ls[i]] + sum[rs[i]];
        xmin[i] = min(x[i], min(xmin[ls[i]], xmin[rs[i]]));
        xmax[i] = max(x[i], max(xmax[ls[i]], xmax[rs[i]]));
        ymin[i] = min(y[i], min(ymin[ls[i]], ymin[rs[i]]));
        ymax[i] = max(y[i], max(ymax[ls[i]], ymax[rs[i]]));
    }

    static int compareNode(int i, int j, int dimension) {
        int v1 = dimension == 0 ? x[i] : y[i];
        int v2 = dimension == 0 ? x[j] : y[j];
        return v1 == v2 ? 0 : v1 < v2 ? -1 : 1;
    }

    static void swap(int i, int j) {
        int tmp = arr[i];
        arr[i] = arr[j];
        arr[j] = tmp;
    }

    inline static int first, last;

    static void partition(int l, int r, int pidx, int dimension) {
        first = l;
        last = r;
        int i = l;
        while (i <= last) {
            int cmp = compareNode(arr[i], pidx, dimension);
            if (cmp == 0) {
                i++;
            } else if (cmp < 0) {
                swap(first++, i++);
            } else {
                swap(i, last--);
            }
        }
    }

    static void randSelect(int l, int r, int i, int dimension) {
        while (l <= r) {
            int pidx = arr[l + (int) (rng() % (unsigned) (r - l + 1))];
            partition(l, r, pidx, dimension);
            if (i < first) {
                r = first - 1;
            } else if (i > last) {
                l = last + 1;
            } else {
                break;
            }
        }
    }

    static int build(int l, int r, int dimension) {
        if (l > r) {
            return 0;
        }
        int mid = (l + r) >> 1;
        randSelect(l, r, mid, dimension);
        int rt = arr[mid];
        ls[rt] = build(l, mid - 1, dimension ^ 1);
        rs[rt] = build(mid + 1, r, dimension ^ 1);
        maintain(rt);
        return rt;
    }

    static void add(int qx, int qy, int qv) {
        init(qx, qy, qv);
        // 新点自己是一个大小为 1 = 2^0 的组
        arr[cntkdt] = cntkdt;
        // 从第 0 组开始进位，把装满了的组清空，最后整体重建到第一个空组里
        int p = 0;
        while (root[p] != 0) {
            root[p++] = 0;
        }
        root[p] = build(cntkdt - (1 << p) + 1, cntkdt, 0);
    }

    static int query(int x1, int y1, int x2, int y2, int i) {
        if (i == 0) {
            return 0;
        }
        if (xmax[i] < x1 || x2 < xmin[i] || ymax[i] < y1 || y2 < ymin[i]) {
            return 0;
        }
        if (x1 <= xmin[i] && xmax[i] <= x2 && y1 <= ymin[i] && ymax[i] <= y2) {
            return sum[i];
        }
        int ans = 0;
        if (x1 <= x[i] && x[i] <= x2 && y1 <= y[i] && y[i] <= y2) {
            ans += v[i];
        }
        ans += query(x1, y1, x2, y2, ls[i]);
        ans += query(x1, y1, x2, y2, rs[i]);
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    using C = Code04_SimpleProblem3;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, op, a, b, c, d, lastAns = 0;
    cin >> n;
    C::xmin[0] = C::ymin[0] = C::INF;
    C::xmax[0] = C::ymax[0] = -C::INF;
    cin >> op;
    while (op != 3) {
        cin >> a >> b >> c;
        a ^= lastAns;
        b ^= lastAns;
        c ^= lastAns;
        if (op == 1) {
            C::add(a, b, c);
        } else {
            cin >> d;
            d ^= lastAns;
            lastAns = 0;
            for (int p = 0; p < C::MAXP; p++) {
                lastAns += C::query(a, b, c, d, C::root[p]);
            }
            cout << lastAns << "\n";
        }
        cin >> op;
    }
    return 0;
}
#endif