// ============================================================
// 第 206 集【挺难】K-D树的删除操作、树套树、优化建图  ·  Code02_CameraRelocationAndQueries1
// 题目：摄像头的修改和查询 · 洛谷 P11716
//   三维空间里 n 个摄像头，m 条操作：
//     0 i x y z : 把 i 号摄像头挪到 (x, y, z)
//     1 x y z r : 出现一个球心 (x, y, z)、半径 r 的球，
//                 球面恰好碰到一个摄像头（球内部的点不算），输出它的编号
//   本题强制在线：所有参数都要先用 decode 解密（原题给出加密函数）。
// 题目链接：https://www.luogu.com.cn/problem/P11716
// 原文件  ：src/class206/Code02_CameraRelocationAndQueries1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_CameraRelocationAndQueries1.cpp -o Code02_1
// 说明    ：ACM 模式，提交时把类名改成 Main（原 java 注释里也这么写）。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 摄像头的修改和查询，java 版翻译
// 三维 K-D 树：节点存摄像头，子树维护三维包围盒，
// 球面查询 = 找「到球心距离落在 [r-EPS, r+EPS] 平方区间」的点，
// 用「包围盒最近距离 > high」「包围盒最远距离 < low」两个条件剪枝。
struct Code02_CameraRelocationAndQueries1 {

    static const int MAXN = 200001;
    static constexpr double INF = 1e100;
    static constexpr double EPS = 1e-8;
    inline static int n, m;

    // 加密参数
    inline static double a, b;
    inline static double lastAns;

    // 三维坐标
    inline static double x[MAXN];
    inline static double y[MAXN];
    inline static double z[MAXN];

    // kdt节点编号对应的摄像头编号
    inline static int kdtToCamera[MAXN];

    // 摄像头编号对应的kdt节点编号
    inline static int cameraToKdt[MAXN];

    inline static int cntkdt;
    inline static int root;
    inline static int ls[MAXN];
    inline static int rs[MAXN];

    inline static bool alive[MAXN];
    inline static int aliveSiz[MAXN];

    inline static double xmin[MAXN];
    inline static double xmax[MAXN];
    inline static double ymin[MAXN];
    inline static double ymax[MAXN];
    inline static double zmin[MAXN];
    inline static double zmax[MAXN];

    static constexpr double ALPHA = 0.7;
    inline static int top;
    inline static int topFather;
    inline static int topSide;
    inline static int topDimension;
    inline static int arr[MAXN];
    inline static int treeSiz;

    // 原 java 用 Math.random()，这里换成固定种子的 mt19937
    inline static mt19937 rng{206};

    static int init(double qx, double qy, double qz, int camera) {
        cntkdt++;
        x[cntkdt] = qx;
        y[cntkdt] = qy;
        z[cntkdt] = qz;
        kdtToCamera[cntkdt] = camera;
        ls[cntkdt] = rs[cntkdt] = 0;
        alive[cntkdt] = true;
        aliveSiz[cntkdt] = 1;
        xmin[cntkdt] = xmax[cntkdt] = qx;
        ymin[cntkdt] = ymax[cntkdt] = qy;
        zmin[cntkdt] = zmax[cntkdt] = qz;
        return cntkdt;
    }

    static void maintain(int i) {
        int l = ls[i];
        int r = rs[i];
        if (alive[i]) {
            aliveSiz[i] = 1 + aliveSiz[l] + aliveSiz[r];
            xmin[i] = xmax[i] = x[i];
            ymin[i] = ymax[i] = y[i];
            zmin[i] = zmax[i] = z[i];
        } else {
            aliveSiz[i] = aliveSiz[l] + aliveSiz[r];
            xmin[i] = ymin[i] = zmin[i] = INF;
            xmax[i] = ymax[i] = zmax[i] = -INF;
        }
        if (aliveSiz[l] != 0) {
            xmin[i] = min(xmin[i], xmin[l]);
            xmax[i] = max(xmax[i], xmax[l]);
            ymin[i] = min(ymin[i], ymin[l]);
            ymax[i] = max(ymax[i], ymax[l]);
            zmin[i] = min(zmin[i], zmin[l]);
            zmax[i] = max(zmax[i], zmax[l]);
        }
        if (aliveSiz[r] != 0) {
            xmin[i] = min(xmin[i], xmin[r]);
            xmax[i] = max(xmax[i], xmax[r]);
            ymin[i] = min(ymin[i], ymin[r]);
            ymax[i] = max(ymax[i], ymax[r]);
            zmin[i] = min(zmin[i], zmin[r]);
            zmax[i] = max(zmax[i], zmax[r]);
        }
    }

    static int compareNode(int i, int j, int dimension) {
        double v1 = dimension == 0 ? x[i] : (dimension == 1 ? y[i] : z[i]);
        double v2 = dimension == 0 ? x[j] : (dimension == 1 ? y[j] : z[j]);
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
        ls[rt] = build(l, mid - 1, (dimension + 1) % 3);
        rs[rt] = build(mid + 1, r, (dimension + 1) % 3);
        maintain(rt);
        return rt;
    }

    static bool balance(int i) {
        return ALPHA * aliveSiz[i] >= max(aliveSiz[ls[i]], aliveSiz[rs[i]]);
    }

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
            ls[u] = add(insertNode, ls[u], u, 1, (dimension + 1) % 3);
        } else {
            rs[u] = add(insertNode, rs[u], u, 2, (dimension + 1) % 3);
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

    // 挪摄像头 = 先删旧节点，再把新坐标插进去（编号不变）
    static void add(double qx, double qy, double qz, int camera) {
        top = topFather = topSide = topDimension = 0;
        int insertNode = init(qx, qy, qz, camera);
        cameraToKdt[camera] = insertNode;
        root = add(insertNode, root, 0, 0, 0);
        rebuild();
    }

    static void remove(int removeNode, int u, int fa, int side, int dimension) {
        if (u == removeNode) {
            alive[u] = false;
        } else if (compareNode(removeNode, u, dimension) <= 0) {
            remove(removeNode, ls[u], u, 1, (dimension + 1) % 3);
        } else {
            remove(removeNode, rs[u], u, 2, (dimension + 1) % 3);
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

    // 球心到包围盒的最近距离（平方）
    static double mindist(double qx, double qy, double qz, int i) {
        double xd = qx < xmin[i] ? (xmin[i] - qx) : qx > xmax[i] ? (qx - xmax[i]) : 0;
        double yd = qy < ymin[i] ? (ymin[i] - qy) : qy > ymax[i] ? (qy - ymax[i]) : 0;
        double zd = qz < zmin[i] ? (zmin[i] - qz) : qz > zmax[i] ? (qz - zmax[i]) : 0;
        return xd * xd + yd * yd + zd * zd;
    }

    // 球心到包围盒的最远距离（平方）
    static double maxdist(double qx, double qy, double qz, int i) {
        double xd2 = max((qx - xmin[i]) * (qx - xmin[i]), (qx - xmax[i]) * (qx - xmax[i]));
        double yd2 = max((qy - ymin[i]) * (qy - ymin[i]), (qy - ymax[i]) * (qy - ymax[i]));
        double zd2 = max((qz - zmin[i]) * (qz - zmin[i]), (qz - zmax[i]) * (qz - zmax[i]));
        return xd2 + yd2 + zd2;
    }

    static double dist(double qx, double qy, double qz, int i) {
        double xd = qx - x[i];
        double yd = qy - y[i];
        double zd = qz - z[i];
        return xd * xd + yd * yd + zd * zd;
    }

    // low、high 是距离的平方
    static int query(double qx, double qy, double qz, double low, double high, int i) {
        if (i == 0 || aliveSiz[i] == 0) {
            return 0;
        }
        if (mindist(qx, qy, qz, i) > high || maxdist(qx, qy, qz, i) < low) {
            return 0;
        }
        if (alive[i]) {
            double d = dist(qx, qy, qz, i);
            if (low <= d && d <= high) {
                return kdtToCamera[i];
            }
        }
        int ans = query(qx, qy, qz, low, high, ls[i]);
        if (ans != 0) {
            return ans;
        }
        return query(qx, qy, qz, low, high, rs[i]);
    }

    static int query(double qx, double qy, double qz, double qr) {
        double low = max(0.0, qr - EPS);
        double high = qr + EPS;
        low = low * low;
        high = high * high;
        return query(qx, qy, qz, low, high, root);
    }

    // 解密函数，密文encrypt，明文范围 l ~ r，解密得到明文返回
    // 题目给定的加密函数f(x)，该函数是严格单调递增的
    // 所以x在其范围上不断二分，当 f(x) == 密文，x就确定了
    // 关于坐标，题目说了范围 -100 ~ +100
    // 关于摄像头编号，范围明显是 1 ~ n
    // 关于半径，球心到摄像头的每一维差值最多200，三维欧式距离 < 347，取 0 ~ 400
    static double decode(double encrypt, double l, double r) {
        l = lastAns * l + 1;
        r = lastAns * r + 1;
        for (int i = 1; i <= 60; i++) {
            double mid = (l + r) / 2;
            double fx = a * mid - b * sin(mid);
            if (fx <= encrypt) {
                l = mid;
            } else {
                r = mid;
            }
        }
        return (l - 1) / lastAns;
    }

    // 原 java 的 FastReader 在这里用关同步的 cin 代替
    static void solve() {
        cin >> n >> m >> a >> b;
        lastAns = 0.1;
        xmin[0] = ymin[0] = zmin[0] = INF;
        xmax[0] = ymax[0] = zmax[0] = -INF;
        double qx, qy, qz, qr, qid;
        int op, camera, kdtNode, curAns;
        for (int i = 1; i <= n; i++) {
            cin >> qx >> qy >> qz;
            kdtNode = init(qx, qy, qz, i);
            cameraToKdt[i] = kdtNode;
            arr[i] = kdtNode;
        }
        root = build(1, n, 0);
        for (int i = 1; i <= m; i++) {
            cin >> op;
            if (op == 0) {
                cin >> qid >> qx >> qy >> qz;
                qx = decode(qx, -100, 100);
                qy = decode(qy, -100, 100);
                qz = decode(qz, -100, 100);
                // java 的 Math.round(double) 就是 floor(x + 0.5)
                camera = (int) floor(decode(qid, 1, n) + 0.5);
                remove(cameraToKdt[camera]);
                add(qx, qy, qz, camera);
            } else {
                cin >> qx >> qy >> qz >> qr;
                qx = decode(qx, -100, 100);
                qy = decode(qy, -100, 100);
                qz = decode(qz, -100, 100);
                qr = decode(qr, 0, 400);
                curAns = query(qx, qy, qz, qr);
                cout << curAns << '\n';
                lastAns = curAns;
            }
        }
    }

};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    Code02_CameraRelocationAndQueries1::solve();
    return 0;
}
#endif