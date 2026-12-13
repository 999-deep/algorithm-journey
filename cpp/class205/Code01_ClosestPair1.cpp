// ============================================================
// 第 205 集【挺难】K-D树  ·  Code01_ClosestPair1
// 题目：平面最近点对（K-D树解法，非正解，正解是计算几何的分治）
//   n 个点，输出最近两个点的距离，保留四位小数。
//   2 <= n <= 2*10^5，0 <= x、y <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P1429
// 原文件  ：src/class205/Code01_ClosestPair1.java（java 版，randomized-select 建树）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_ClosestPair1.cpp -o Code01
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 平面最近点对，K-D 树 + 替罪羊之外的「静态建树」版本
// 保留原 Java 类名
struct Code01_ClosestPair1 {

    inline static const int MAXN = 200001;
    inline static const long long INF = 1LL << 60;
    inline static int n;

    inline static long long x[MAXN];
    inline static long long y[MAXN];
    inline static int arr[MAXN];

    inline static int root;
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    // 每棵子树掌管的矩形区域
    inline static long long xmin[MAXN];
    inline static long long xmax[MAXN];
    inline static long long ymin[MAXN];
    inline static long long ymax[MAXN];

    inline static long long ans;

    inline static mt19937 rng{(unsigned) chrono::steady_clock::now().time_since_epoch().count()};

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

    // 三路划分：小于 pidx 的甩到左边，大于的甩到右边，等于的留在中间
    // 划分完 [first, last] 就是「等于 pidx」的那一段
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

    // 讲解024，随机选择算法，无序数组中找到第k小的数，时间复杂度O(n)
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

    // 用左右儿子的包围盒 + 自己，重算 i 的包围盒
    static void maintain(int i) {
        xmin[i] = min(x[i], min(xmin[ls[i]], xmin[rs[i]]));
        xmax[i] = max(x[i], max(xmax[ls[i]], xmax[rs[i]]));
        ymin[i] = min(y[i], min(ymin[ls[i]], ymin[rs[i]]));
        ymax[i] = max(y[i], max(ymax[ls[i]], ymax[rs[i]]));
    }

    // 交替选维度
    static int build1(int l, int r, int dimension) {
        if (l > r) {
            return 0;
        }
        int mid = (l + r) >> 1;
        randSelect(l, r, mid, dimension);
        int rt = arr[mid];
        ls[rt] = build1(l, mid - 1, dimension ^ 1);
        rs[rt] = build1(mid + 1, r, dimension ^ 1);
        maintain(rt);
        return rt;
    }

    // 返回dimension维度数据的方差
    static double variance(int l, int r, int dimension) {
        double siz = r - l + 1, sum = 0, avg = 0, dif = 0;
        for (int i = l; i <= r; i++) {
            sum += dimension == 0 ? x[arr[i]] : y[arr[i]];
        }
        avg = sum / siz;
        sum = 0;
        for (int i = l; i <= r; i++) {
            dif = (dimension == 0 ? x[arr[i]] : y[arr[i]]) - avg;
            sum += dif * dif;
        }
        return sum / siz;
    }

    // 方差选维度（方差大的维度更能把点分开）
    static int build2(int l, int r) {
        if (l > r) {
            return 0;
        }
        int mid = (l + r) >> 1;
        int dimension = variance(l, r, 0) >= variance(l, r, 1) ? 0 : 1;
        randSelect(l, r, mid, dimension);
        int rt = arr[mid];
        ls[rt] = build2(l, mid - 1);
        rs[rt] = build2(mid + 1, r);
        maintain(rt);
        return rt;
    }

    static long long dist(int qi, int i) {
        long long dx = x[qi] - x[i];
        long long dy = y[qi] - y[i];
        return dx * dx + dy * dy;
    }

    // 估计函数，估计查询点qi到i子树中所有点的最小距离平方
    static long long guess(int qi, int i) {
        if (i == 0) {
            return INF;
        }
        long long qx = x[qi];
        long long qy = y[qi];
        long long dx = qx < xmin[i] ? (xmin[i] - qx) : (qx > xmax[i] ? (qx - xmax[i]) : 0);
        long long dy = qy < ymin[i] ? (ymin[i] - qy) : (qy > ymax[i] ? (qy - ymax[i]) : 0);
        return dx * dx + dy * dy;
    }

    // 剪枝式搜索：先走「估计更近」的那一侧
    static void updateAns(int qi, int i) {
        if (i == 0) {
            return;
        }
        // 不能算自己到自己的距离
        if (qi != i) {
            ans = min(ans, dist(qi, i));
        }
        long long gl = guess(qi, ls[i]);
        long long gr = guess(qi, rs[i]);
        if (gl < gr) {
            if (gl < ans) {
                updateAns(qi, ls[i]);
            }
            if (gr < ans) {
                updateAns(qi, rs[i]);
            }
        } else {
            if (gr < ans) {
                updateAns(qi, rs[i]);
            }
            if (gl < ans) {
                updateAns(qi, ls[i]);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    using C = Code01_ClosestPair1;
    scanf("%d", &C::n);
    for (int i = 1; i <= C::n; i++) {
        scanf("%lld %lld", &C::x[i], &C::y[i]);
        C::arr[i] = i;
    }
    C::xmin[0] = C::ymin[0] = C::INF;
    C::xmax[0] = C::ymax[0] = -C::INF;
    C::root = C::build1(1, C::n, 0);
    // C::root = C::build2(1, C::n);
    C::ans = C::dist(1, 2);
    for (int i = 1; i <= C::n; i++) {
        C::updateAns(i, C::root);
        if (C::ans == 0) {
            break;
        }
    }
    printf("%.4f\n", sqrt((double) C::ans));
    return 0;
}
#endif
