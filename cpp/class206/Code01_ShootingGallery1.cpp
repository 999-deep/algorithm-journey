// ============================================================
// 第 206 集【挺难】K-D树的删除操作、树套树、优化建图  ·  Code01_ShootingGallery1
// 题目：射击场 · 洛谷 CF44G / Codeforces 44G
//   每个靶子是 x 范围 [l, r]、y 范围 [d, u] 的矩形，另有 z 值（深度）。
//   n 个靶子、m 发子弹，子弹给出 (x, y)，沿 z 轴前进，击中它路上
//   第一个还活着的靶子，然后子弹和靶子一起消失。
//   按子弹编号输出它打掉的靶子编号，没打到输出 0。
// 题目链接：https://www.luogu.com.cn/problem/CF44G
//          https://codeforces.com/problemset/problem/44/G
// 原文件  ：src/class206/Code01_ShootingGallery1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_ShootingGallery1.cpp -o Code01_1
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
//           这版是原 java 的忠实翻译：替罪羊式重构 + 手写随机选择。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 射击场，java 版翻译
// 思路：把子弹建成「可删点的 K-D 树」，按 z 从小到大枚举靶子，
// 在 K-D 树里查矩形内最小编号的存活子弹（idmin 剪枝），
// 查到就配对、把这个子弹从 K-D 树里删掉（alive 置 false + 重构）。
struct Code01_ShootingGallery1 {

    static const int MAXN = 100001;
    static const int INF = 1 << 30;
    inline static int n, m;

    // l、r、d、u、z、id
    inline static int target[MAXN][6];

    // 子弹的K-D树
    inline static int x[MAXN];
    inline static int y[MAXN];
    inline static int cntkdt;
    inline static int root;
    inline static int ls[MAXN];
    inline static int rs[MAXN];

    // 节点是否存活
    inline static bool alive[MAXN];

    // 子树的存活节点数量，平衡性只用aliveSiz判断
    inline static int aliveSiz[MAXN];

    inline static int xmin[MAXN];
    inline static int xmax[MAXN];
    inline static int ymin[MAXN];
    inline static int ymax[MAXN];

    // 区域内的子弹最小编号
    inline static int idmin[MAXN];

    // 替罪羊树的重构
    static constexpr double ALPHA = 0.7;
    inline static int top;
    inline static int topFather;
    inline static int topSide;
    inline static int topDimension;
    inline static int arr[MAXN];
    inline static int treeSiz;

    // 答案的查询和收集
    inline static int bullet;
    inline static int ans[MAXN];

    // 原 java 用 Math.random()，这里换成固定种子的 mt19937
    inline static mt19937 rng{206};

    static int init(int qx, int qy) {
        cntkdt++;
        x[cntkdt] = qx;
        y[cntkdt] = qy;
        ls[cntkdt] = rs[cntkdt] = 0;
        alive[cntkdt] = true;
        aliveSiz[cntkdt] = 1;
        xmin[cntkdt] = xmax[cntkdt] = qx;
        ymin[cntkdt] = ymax[cntkdt] = qy;
        idmin[cntkdt] = cntkdt;
        return cntkdt;
    }

    static void maintain(int i) {
        int l = ls[i];
        int r = rs[i];
        if (alive[i]) {
            aliveSiz[i] = 1 + aliveSiz[l] + aliveSiz[r];
            xmin[i] = xmax[i] = x[i];
            ymin[i] = ymax[i] = y[i];
            idmin[i] = i;
        } else {
            aliveSiz[i] = aliveSiz[l] + aliveSiz[r];
            xmin[i] = ymin[i] = INF;
            xmax[i] = ymax[i] = -INF;
            idmin[i] = INF;
        }
        if (aliveSiz[l] != 0) {
            xmin[i] = min(xmin[i], xmin[l]);
            xmax[i] = max(xmax[i], xmax[l]);
            ymin[i] = min(ymin[i], ymin[l]);
            ymax[i] = max(ymax[i], ymax[l]);
            idmin[i] = min(idmin[i], idmin[l]);
        }
        if (aliveSiz[r] != 0) {
            xmin[i] = min(xmin[i], xmin[r]);
            xmax[i] = max(xmax[i], xmax[r]);
            ymin[i] = min(ymin[i], ymin[r]);
            ymax[i] = max(ymax[i], ymax[r]);
            idmin[i] = min(idmin[i], idmin[r]);
        }
    }

    // 先按照维度坐标比较，坐标相同时按kdt节点编号比较
    // 建树、插入、删除使用相同的比较规则
    // 即便发生重构，根据比较规则，删除时也能确定唯一的方向
    static int compareNode(int i, int j, int dimension) {
        int v1 = dimension == 0 ? x[i] : y[i];
        int v2 = dimension == 0 ? x[j] : y[j];
        return v1 != v2 ? (v1 < v2 ? -1 : 1) : (i - j);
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

    static void randSelect(int l, int r, int k, int dimension) {
        while (l <= r) {
            int pidx = arr[l + (int) (rng() % (unsigned) (r - l + 1))];
            partition(l, r, pidx, dimension);
            if (k < first) {
                r = first - 1;
            } else if (k > last) {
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

    static bool balance(int i) {
        return ALPHA * aliveSiz[i] >= max(aliveSiz[ls[i]], aliveSiz[rs[i]]);
    }

    // 重构时只收集还活着的节点，死节点直接丢掉
    static void dfs(int i) {
        if (i != 0 && aliveSiz[i] != 0) {
            if (alive[i]) {
                arr[++treeSiz] = i;
            }
            dfs(ls[i]);
            dfs(rs[i]);
        }
    }

    static void rebuild() {
        if (top != 0) {
            treeSiz = 0;
            dfs(top);
            int newRoot = build(1, treeSiz, topDimension);
            if (topFather == 0) {
                root = newRoot;
            } else if (topSide == 1) {
                ls[topFather] = newRoot;
            } else {
                rs[topFather] = newRoot;
            }
        }
    }

    static int add(int insertNode, int u, int fa, int side, int dimension) {
        if (u == 0 || aliveSiz[u] == 0) {
            return insertNode;
        }
        if (compareNode(insertNode, u, dimension) <= 0) {
            ls[u] = add(insertNode, ls[u], u, 1, dimension ^ 1);
        } else {
            rs[u] = add(insertNode, rs[u], u, 2, dimension ^ 1);
        }
        maintain(u);
        if (!balance(u)) {
            top = u;
            topFather = fa;
            topSide = side;
            topDimension = dimension;
        }
        return u;
    }

    static void add(int qx, int qy) {
        top = topFather = topSide = topDimension = 0;
        int insertNode = init(qx, qy);
        root = add(insertNode, root, 0, 0, 0);
        rebuild();
    }

    static void remove(int removeNode, int u, int fa, int side, int dimension) {
        if (u == removeNode) {
            alive[u] = false;
        } else if (compareNode(removeNode, u, dimension) <= 0) {
            remove(removeNode, ls[u], u, 1, dimension ^ 1);
        } else {
            remove(removeNode, rs[u], u, 2, dimension ^ 1);
        }
        maintain(u);
        if (!balance(u)) {
            top = u;
            topFather = fa;
            topSide = side;
            topDimension = dimension;
        }
    }

    static void remove(int removeNode) {
        top = topFather = topSide = topDimension = 0;
        remove(removeNode, root, 0, 0, 0);
        rebuild();
    }

    // 查矩形里编号最小的存活子弹，编号够大就剪枝
    static void query(int ql, int qr, int qd, int qu, int i) {
        if (i == 0 || aliveSiz[i] == 0 || idmin[i] >= bullet) {
            return;
        }
        if (xmax[i] < ql || qr < xmin[i] || ymax[i] < qd || qu < ymin[i]) {
            return;
        }
        if (ql <= xmin[i] && xmax[i] <= qr && qd <= ymin[i] && ymax[i] <= qu) {
            bullet = min(bullet, idmin[i]);
            return;
        }
        if (alive[i] && ql <= x[i] && x[i] <= qr && qd <= y[i] && y[i] <= qu) {
            bullet = min(bullet, i);
        }
        int l = ls[i];
        int r = rs[i];
        // 先走 idmin 更小的那棵子树，剪枝更狠
        if (idmin[l] < idmin[r]) {
            query(ql, qr, qd, qu, l);
            query(ql, qr, qd, qu, r);
        } else {
            query(ql, qr, qd, qu, r);
            query(ql, qr, qd, qu, l);
        }
    }

    // 靶子按 z 升序；z 相同按编号，效果和 java 的稳定排序一致
    // std::sort 无法排 int[6] 这种数组元素，所以用 qsort 按字节搬整行
    static int cmpTargetZ(const void *a, const void *b) {
        const int *p = (const int *) a;
        const int *q = (const int *) b;
        if (p[4] != q[4]) {
            return p[4] < q[4] ? -1 : 1;
        }
        return p[5] < q[5] ? -1 : (p[5] > q[5] ? 1 : 0);
    }

    // 原 java 的 FastReader 在这里用关同步的 cin 代替，读写量级等价
    static void solve() {
        cin >> n;
        for (int i = 1; i <= n; i++) {
            cin >> target[i][0] >> target[i][1] >> target[i][2] >> target[i][3] >> target[i][4];
            target[i][5] = i;
        }
        xmin[0] = ymin[0] = INF;
        xmax[0] = ymax[0] = -INF;
        idmin[0] = INF;
        cin >> m;
        for (int i = 1, qx, qy; i <= m; i++) {
            cin >> qx >> qy;
            add(qx, qy);
        }
        // 按 z 从小到大（离镜头最近）处理靶子
        qsort(target + 1, n, sizeof(target[0]), cmpTargetZ);
        for (int k = 1; k <= n; k++) {
            bullet = INF;
            query(target[k][0], target[k][1], target[k][2], target[k][3], root);
            if (bullet != INF) {
                ans[bullet] = target[k][5];
                remove(bullet);
            }
        }
        for (int i = 1; i <= m; i++) {
            cout << ans[i] << '\n';
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code01_ShootingGallery1::solve();
    return 0;
}
#endif
