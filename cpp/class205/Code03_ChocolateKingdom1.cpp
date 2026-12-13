// ============================================================
// 第 205 集【挺难】K-D树  ·  Code03_ChocolateKingdom1
// 题目：巧克力王国
//   n 个点，每个点坐标 (x,y) 和点权 v；m 条查询 a b c，
//   求满足 a*x + b*y < c 的所有点的点权之和（半平面查询）。
//   1<=n、m<=5*10^4，-10^9 <= a、b、x、y <= +10^9
// 题目链接：https://www.luogu.com.cn/problem/P4475
// 原文件  ：src/class205/Code03_ChocolateKingdom1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_ChocolateKingdom1.cpp -o Code03
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code03_ChocolateKingdom1 {

    inline static const int MAXN = 50001;
    inline static const long long INF = 1LL << 60;
    inline static int n, m;

    inline static long long x[MAXN];
    inline static long long y[MAXN];
    inline static long long v[MAXN];
    inline static int arr[MAXN];

    inline static int root;
    inline static int ls[MAXN];
    inline static int rs[MAXN];

    // 区域点权和
    inline static long long sum[MAXN];
    inline static long long xmin[MAXN];
    inline static long long xmax[MAXN];
    inline static long long ymin[MAXN];
    inline static long long ymax[MAXN];

    static int compareNode(int i, int j, int dimension) {
        long long v1 = dimension == 0 ? x[i] : y[i];
        long long v2 = dimension == 0 ? x[j] : y[j];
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

    inline static mt19937 rng{(unsigned) chrono::steady_clock::now().time_since_epoch().count()};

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

    static void maintain(int i) {
        sum[i] = v[i] + sum[ls[i]] + sum[rs[i]];
        xmin[i] = min(x[i], min(xmin[ls[i]], xmin[rs[i]]));
        xmax[i] = max(x[i], max(xmax[ls[i]], xmax[rs[i]]));
        ymin[i] = min(y[i], min(ymin[ls[i]], ymin[rs[i]]));
        ymax[i] = max(y[i], max(ymax[ls[i]], ymax[rs[i]]));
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

    static long long query(long long a, long long b, long long c, int i) {
        if (i == 0) {
            return 0;
        }
        // a、b、x、y，可能是正或者负，最值的可能性要考虑完整
        long long ax1 = xmin[i] * a;
        long long ax2 = xmax[i] * a;
        long long by1 = ymin[i] * b;
        long long by2 = ymax[i] * b;
        long long minv = min(ax1, ax2) + min(by1, by2);
        long long maxv = max(ax1, ax2) + max(by1, by2);
        if (minv >= c) {
            return 0;
        }
        if (maxv < c) {
            return sum[i];
        }
        long long ans = 0;
        if (a * x[i] + b * y[i] < c) {
            ans += v[i];
        }
        ans += query(a, b, c, ls[i]);
        ans += query(a, b, c, rs[i]);
        return ans;
    }

};

#ifndef NO_MAIN
int main() {
    using C = Code03_ChocolateKingdom1;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::x[i] >> C::y[i] >> C::v[i];
        C::arr[i] = i;
    }
    C::xmin[0] = C::ymin[0] = C::INF;
    C::xmax[0] = C::ymax[0] = -C::INF;
    C::root = C::build(1, C::n, 0);
    long long a, b, c;
    for (int i = 1; i <= C::m; i++) {
        cin >> a >> b >> c;
        cout << C::query(a, b, c, C::root) << "\n";
    }
    return 0;
}
#endif