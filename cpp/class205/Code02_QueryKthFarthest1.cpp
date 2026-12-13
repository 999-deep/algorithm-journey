// ============================================================
// 第 205 集【挺难】K-D树  ·  Code02_QueryKthFarthest1
// 题目：查询第 k 远的点
//   n 个点（编号 1~n），m 条查询 qx qy qk，打印距离 (qx,qy) 第 qk 远的点编号。
//   距离相同则编号小的更远。1<=n<=10^5，1<=m<=10^4，1<=qk<=20。
// 题目链接：https://www.luogu.com.cn/problem/P2093
// 原文件  ：src/class205/Code02_QueryKthFarthest1.java（java 版，randomized-select 建树）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_QueryKthFarthest1.cpp -o Code02
// ============================================================
#include <bits/stdc++.h>
using namespace std;

struct Code02_QueryKthFarthest1 {

    inline static const int MAXN = 100001;
    inline static const long long INF = 1LL << 60;
    inline static int n, m;

    inline static long long x[MAXN];
    inline static long long y[MAXN];
    inline static int arr[MAXN];

    inline static int root;
    inline static int ls[MAXN];
    inline static int rs[MAXN];
    inline static long long xmin[MAXN];
    inline static long long xmax[MAXN];
    inline static long long ymin[MAXN];
    inline static long long ymax[MAXN];

    // 堆中数据 = (距离、点的编号)
    // 距离一样时，题目规定点的编号越小越远
    // 所以小根堆先看距离，距离小的点先淘汰，距离一样，编号大的点先淘汰
    struct HeapNode {
        long long d;
        int id;
    };

    struct HeapCmp {
        bool operator()(const HeapNode& a, const HeapNode& b) const {
            if (a.d != b.d) {
                return a.d > b.d;
            }
            return a.id < b.id;
        }
    };

    inline static priority_queue<HeapNode, vector<HeapNode>, HeapCmp> heap;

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

    static long long dist(long long x1, long long y1, long long x2, long long y2) {
        long long dx = x1 - x2;
        long long dy = y1 - y2;
        return dx * dx + dy * dy;
    }

    // 估计函数，估计查询点到i子树中所有点的最大距离平方
    static long long guess(long long qx, long long qy, int i) {
        if (i == 0) {
            return 0;
        }
        long long dx = max(abs(qx - xmin[i]), abs(qx - xmax[i]));
        long long dy = max(abs(qy - ymin[i]), abs(qy - ymax[i]));
        return dx * dx + dy * dy;
    }

    static void updateAns(long long qx, long long qy, int qk, int i) {
        if (i == 0) {
            return;
        }
        heap.push({ dist(qx, qy, x[i], y[i]), i });
        if ((int) heap.size() > qk) {
            heap.pop();
        }
        long long gl = guess(qx, qy, ls[i]);
        long long gr = guess(qx, qy, rs[i]);
        if (gl > gr) {
            // 注意判断必须是 >=
            // 因为距离相同，依然可能存在编号更小的点
            if ((int) heap.size() < qk || gl >= heap.top().d) {
                updateAns(qx, qy, qk, ls[i]);
            }
            if ((int) heap.size() < qk || gr >= heap.top().d) {
                updateAns(qx, qy, qk, rs[i]);
            }
        } else {
            if ((int) heap.size() < qk || gr >= heap.top().d) {
                updateAns(qx, qy, qk, rs[i]);
            }
            if ((int) heap.size() < qk || gl >= heap.top().d) {
                updateAns(qx, qy, qk, ls[i]);
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    using C = Code02_QueryKthFarthest1;
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> C::n;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::x[i] >> C::y[i];
        C::arr[i] = i;
    }
    C::xmin[0] = C::ymin[0] = C::INF;
    C::xmax[0] = C::ymax[0] = -C::INF;
    C::root = C::build(1, C::n, 0);
    cin >> C::m;
    for (int i = 1, qx, qy, qk; i <= C::m; i++) {
        cin >> qx >> qy >> qk;
        while (!C::heap.empty()) {
            C::heap.pop();
        }
        C::updateAns(qx, qy, qk, C::root);
        cout << C::heap.top().id << "\n";
    }
    return 0;
}
#endif
