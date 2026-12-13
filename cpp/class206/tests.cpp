// ============================================================
// 第 206 集【挺难】K-D树的删除操作、树套树、优化建图  ·  tests.cpp
// 用法：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe  然后  .\tests.exe
// 内容：5 个 cpp 的暴力对拍（都是随机小数据，独立实现答案）
//   Code01_ShootingGallery1 : 逐发子弹扫靶子模拟（按 z 排序 + 最小编号子弹）
//   Code02_CameraRelocationAndQueries1 : 暴力扫全部摄像头算球面距离
//   Code03_4DPartialOrder1  : O(n^2) dp 求四维最长链
//   Code04_LaoshanBaihua1   : 暴力收集矩形内的点权，排序取第 k 大
//   Code05_Jump1            : 点上直接建边跑朴素 Dijkstra
// 说明：solve() 走的是真程序的输入输出，测试里把 cin/cout 重定向到字符串，
//       每次开跑前手动清掉上一轮残留的静态数组。
// ============================================================
#define NO_MAIN
#include "Code01_ShootingGallery1.cpp"
#include "Code02_CameraRelocationAndQueries1.cpp"
#include "Code03_4DPartialOrder1.cpp"
#include "Code04_LaoshanBaihua1.cpp"
#include "Code05_Jump1.cpp"

static std::mt19937 trng(2060);

static int rnd(int l, int r) {
    return (int) (trng() % (unsigned) (r - l + 1)) + l;
}

static void fail(const char *what, int round) {
    std::cout << "FAIL: " << what << " round = " << round << "\n";
    std::exit(1);
}

// 把 cin/cout 换成字符串，跑一遍真正的 solve()
static std::string runStdin(void (*solve)(), const std::string &in) {
    std::istringstream iss(in);
    std::ostringstream oss;
    std::streambuf *oldIn = std::cin.rdbuf(iss.rdbuf());
    std::streambuf *oldOut = std::cout.rdbuf(oss.rdbuf());
    solve();
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
    return oss.str();
}

// ============================================================
// Code01：射击场
// 暴力：靶子按 (z, 编号) 升序，每个靶子找编号最小的、还在的、落在矩形里的子弹
// ============================================================
static void resetCode01() {
    using S = Code01_ShootingGallery1;
    S::cntkdt = 0;
    S::root = 0;
    std::fill(S::ans, S::ans + S::MAXN, 0);
}

static void testCode01() {
    for (int round = 0; round < 300; round++) {
        int n = rnd(1, 5);
        int m = rnd(1, 6);
        const int W = 5;
        std::vector<std::array<int, 5>> tg(n);
        std::string in = std::to_string(n) + "\n";
        for (int i = 0; i < n; i++) {
            int l = rnd(1, W);
            int r = rnd(l, W);
            int d = rnd(1, W);
            int u = rnd(d, W);
            int z = rnd(1, 50);
            tg[i] = {l, r, d, u, z};
            in += std::to_string(l) + " " + std::to_string(r) + " " + std::to_string(d) + " " +
                  std::to_string(u) + " " + std::to_string(z) + "\n";
        }
        std::vector<std::array<int, 2>> bul(m);
        in += std::to_string(m) + "\n";
        for (int b = 0; b < m; b++) {
            int bx = rnd(1, W);
            int by = rnd(1, W);
            bul[b] = {bx, by};
            in += std::to_string(bx) + " " + std::to_string(by) + "\n";
        }
        std::vector<int> ord(n);
        for (int i = 0; i < n; i++) {
            ord[i] = i;
        }
        std::sort(ord.begin(), ord.end(), [&](int a, int b) {
            return tg[a][4] != tg[b][4] ? tg[a][4] < tg[b][4] : a < b;
        });
        std::vector<char> alive(m, 1);
        std::vector<int> expect(m, 0);
        for (int k : ord) {
            for (int b = 0; b < m; b++) {
                if (!alive[b]) {
                    continue;
                }
                if (tg[k][0] <= bul[b][0] && bul[b][0] <= tg[k][1] &&
                    tg[k][2] <= bul[b][1] && bul[b][1] <= tg[k][3]) {
                    expect[b] = k + 1;
                    alive[b] = 0;
                    break;
                }
            }
        }
        resetCode01();
        std::string out = runStdin(&Code01_ShootingGallery1::solve, in);
        std::istringstream os(out);
        for (int b = 0; b < m; b++) {
            int got;
            if (!(os >> got) || got != expect[b]) {
                fail("Code01_ShootingGallery1", round);
            }
        }
    }
    std::cout << "Code01_ShootingGallery1 : 300 组随机小数据 对拍通过\n";
}

// ============================================================
// Code02：摄像头的修改和查询
// 暴力：扫全部摄像头算到球心的距离，看谁落在球面上；不唯一的用例直接跳过
// ============================================================
static void testCode02() {
    using S = Code02_CameraRelocationAndQueries1;
    int checked = 0;
    for (int round = 0; round < 400; round++) {
        int n = rnd(1, 10);
        int ops = rnd(4, 12);
        S::cntkdt = 0;
        S::root = 0;
        S::xmin[0] = S::ymin[0] = S::zmin[0] = S::INF;
        S::xmax[0] = S::ymax[0] = S::zmax[0] = -S::INF;
        std::vector<std::array<double, 3>> pos(n + 1);
        for (int i = 1; i <= n; i++) {
            pos[i] = {(double) rnd(-6, 6), (double) rnd(-6, 6), (double) rnd(-6, 6)};
            int nd = S::init(pos[i][0], pos[i][1], pos[i][2], i);
            S::cameraToKdt[i] = nd;
            S::arr[i] = nd;
        }
        S::root = S::build(1, n, 0);
        for (int t = 0; t < ops; t++) {
            if (rnd(1, 2) == 1) {
                int cam = rnd(1, n);
                pos[cam] = {(double) rnd(-6, 6), (double) rnd(-6, 6), (double) rnd(-6, 6)};
                S::remove(S::cameraToKdt[cam]);
                S::add(pos[cam][0], pos[cam][1], pos[cam][2], cam);
            } else {
                int cam = rnd(1, n);
                double qx = pos[cam][0] + rnd(-2, 2) * 0.5;
                double qy = pos[cam][1] + rnd(-2, 2) * 0.5;
                double qz = pos[cam][2] + rnd(-2, 2) * 0.5;
                double dx = qx - pos[cam][0];
                double dy = qy - pos[cam][1];
                double dz = qz - pos[cam][2];
                double qr = std::sqrt(dx * dx + dy * dy + dz * dz);
                // 球面附近必须只有一个摄像头，否则这道题的输入就不合法
                int near = 0;
                for (int i = 1; i <= n; i++) {
                    double ex = qx - pos[i][0];
                    double ey = qy - pos[i][1];
                    double ez = qz - pos[i][2];
                    double d = std::sqrt(ex * ex + ey * ey + ez * ez);
                    if (std::fabs(d - qr) <= 1e-6) {
                        near++;
                    }
                }
                if (near != 1) {
                    continue;
                }
                int got = S::query(qx, qy, qz, qr);
                if (got != cam) {
                    fail("Code02_CameraRelocationAndQueries1", round);
                }
                checked++;
            }
        }
    }
    if (checked < 100) {
        fail("Code02_CameraRelocationAndQueries1 用例太少", checked);
    }
    std::cout << "Code02_CameraRelocationAndQueries1 : " << checked << " 次合法球面查询 对拍通过\n";
}

// ============================================================
// Code03：四维偏序最长链
// 暴力：按字典序排好后 O(n^2) dp
// ============================================================
static void resetCode03() {
    using S = Code03_4DPartialOrder1;
    S::cntkdt = 0;
    std::fill(S::rootkdt, S::rootkdt + S::MAXN, 0);
}

static void testCode03() {
    for (int round = 0; round < 300; round++) {
        int n = rnd(1, 8);
        const int W = 4;
        std::vector<std::array<int, 4>> a(n);
        std::string in = std::to_string(n) + "\n";
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < 4; j++) {
                a[i][j] = rnd(1, W);
            }
            in += std::to_string(a[i][0]) + " " + std::to_string(a[i][1]) + " " +
                  std::to_string(a[i][2]) + " " + std::to_string(a[i][3]) + "\n";
        }
        std::vector<std::array<int, 4>> b = a;
        std::sort(b.begin(), b.end());
        std::vector<int> dp(n, 1);
        int expect = 0;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < i; j++) {
                if (b[j][0] <= b[i][0] && b[j][1] <= b[i][1] && b[j][2] <= b[i][2] &&
                    b[j][3] <= b[i][3]) {
                    dp[i] = std::max(dp[i], dp[j] + 1);
                }
            }
            expect = std::max(expect, dp[i]);
        }
        resetCode03();
        std::string out = runStdin(&Code03_4DPartialOrder1::solve, in);
        std::istringstream os(out);
        int got;
        if (!(os >> got) || got != expect) {
            fail("Code03_4DPartialOrder1", round);
        }
    }
    std::cout << "Code03_4DPartialOrder1 : 300 组随机小数据 对拍通过\n";
}

// ============================================================
// Code04：崂山白花蛇草水
// 暴力：每次查询把矩形内点权全部收集、降序排，取第 k 大；不够就是 NAIVE
// 输入要按题目的规则加密（所有参数 xor lastAns）
// ============================================================
static void resetCode04() {
    using S = Code04_LaoshanBaihua1;
    S::cntseg = 0;
    S::cntkdt = 0;
    S::rootseg = 0;
    std::fill(S::lseg, S::lseg + S::MAXT, 0);
    std::fill(S::rseg, S::rseg + S::MAXT, 0);
    std::fill(S::rootkdt, S::rootkdt + S::MAXT, 0);
}

static void testCode04() {
    using S = Code04_LaoshanBaihua1;
    for (int round = 0; round < 60; round++) {
        int n = rnd(1, 5);
        int q = rnd(6, 18);
        std::vector<std::array<int, 3>> pts;
        int lastAns = 0;
        std::string in = std::to_string(n) + " " + std::to_string(q) + "\n";
        std::string expect;
        for (int t = 0; t < q; t++) {
            if (pts.empty() || rnd(1, 2) == 1) {
                int a = rnd(1, 6);
                int b = rnd(1, 6);
                int v = rnd(1, 10);
                in += "1 " + std::to_string(a ^ lastAns) + " " + std::to_string(b ^ lastAns) + " " +
                      std::to_string(v ^ lastAns) + "\n";
                pts.push_back({a, b, v});
            } else {
                int a = rnd(1, 6);
                int c = rnd(a, 6);
                int b = rnd(1, 6);
                int d = rnd(b, 6);
                std::vector<int> vals;
                for (const std::array<int, 3> &p : pts) {
                    if (a <= p[0] && p[0] <= c && b <= p[1] && p[1] <= d) {
                        vals.push_back(p[2]);
                    }
                }
                std::sort(vals.begin(), vals.end(), std::greater<int>());
                int k = rnd(1, (int) vals.size() + 2);
                in += "2 " + std::to_string(a ^ lastAns) + " " + std::to_string(b ^ lastAns) + " " +
                      std::to_string(c ^ lastAns) + " " + std::to_string(d ^ lastAns) + " " +
                      std::to_string(k ^ lastAns) + "\n";
                if (k <= (int) vals.size()) {
                    lastAns = vals[k - 1];
                    expect += std::to_string(lastAns) + "\n";
                } else {
                    lastAns = 0;
                    expect += "NAIVE!ORZzyz.\n";
                }
            }
        }
        resetCode04();
        std::string out = runStdin(&S::solve, in);
        if (out != expect) {
            fail("Code04_LaoshanBaihua1", round);
        }
    }
    std::cout << "Code04_LaoshanBaihua1 : 60 组随机小数据（含加密）对拍通过\n";
}

// ============================================================
// Code05：弹跳
// 暴力：把每个装置的矩形展开成点到点的边，跑朴素 Dijkstra
// ============================================================
struct Dev {
    int p, t, l, r, d, u;
};

static void resetCode05(int n) {
    using S = Code05_Jump1;
    S::cntg = 0;
    S::cntj = 0;
    std::fill(S::headg, S::headg + 2 * n + 2, 0);
    std::fill(S::headj, S::headj + n + 2, 0);
    std::fill(S::vis, S::vis + 2 * n + 2, 0);
    S::heap = decltype(S::heap)();
}

static void testCode05() {
    for (int round = 0; round < 200; round++) {
        int n = rnd(2, 6);
        const int W = 4;
        std::vector<std::array<int, 2>> pt(n + 1);
        std::string in = std::to_string(n) + " ";
        std::string body;
        for (int i = 1; i <= n; i++) {
            pt[i] = {rnd(1, W), rnd(1, W)};
            body += std::to_string(pt[i][0]) + " " + std::to_string(pt[i][1]) + "\n";
        }
        std::vector<Dev> dev;
        // 先保证 1 号点有一个能覆盖全场的装置，题目保证可达
        dev.push_back({1, rnd(1, 8), 1, W, 1, W});
        int m = rnd(1, 4);
        for (int i = 0; i < m; i++) {
            int p = rnd(1, n);
            int t = rnd(1, 8);
            int l = rnd(1, W);
            int r = rnd(l, W);
            int d = rnd(1, W);
            int u = rnd(d, W);
            dev.push_back({p, t, l, r, d, u});
        }
        std::string devs;
        for (const Dev &e : dev) {
            devs += std::to_string(e.p) + " " + std::to_string(e.t) + " " + std::to_string(e.l) +
                    " " + std::to_string(e.r) + " " + std::to_string(e.d) + " " + std::to_string(e.u) +
                    "\n";
        }
        in += std::to_string((int) dev.size()) + " " + std::to_string(W) + " " + std::to_string(W) + "\n" +
              body + devs;
        // 暴力 Dijkstra
        const int BIG = 1 << 29;
        std::vector<int> dist(n + 1, BIG);
        dist[1] = 0;
        std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, std::greater<std::pair<int, int>>> pq;
        pq.push({0, 1});
        while (!pq.empty()) {
            std::pair<int, int> cur = pq.top();
            pq.pop();
            int du = cur.first;
            int u = cur.second;
            if (du != dist[u]) {
                continue;
            }
            for (const Dev &e : dev) {
                if (e.p != u) {
                    continue;
                }
                for (int v = 1; v <= n; v++) {
                    if (e.l <= pt[v][0] && pt[v][0] <= e.r && e.d <= pt[v][1] && pt[v][1] <= e.u) {
                        if (dist[v] > du + e.t) {
                            dist[v] = du + e.t;
                            pq.push({dist[v], v});
                        }
                    }
                }
            }
        }
        resetCode05(n);
        std::string out = runStdin(&Code05_Jump1::solve, in);
        std::istringstream os(out);
        for (int i = 2; i <= n; i++) {
            int got;
            if (!(os >> got) || got != dist[i]) {
                fail("Code05_Jump1", round);
            }
        }
    }
    std::cout << "Code05_Jump1 : 200 组随机小数据 对拍通过\n";
}

int main() {
    std::cout << "===== class206 暴力对拍 =====\n";
    testCode01();
    testCode02();
    testCode03();
    testCode04();
    testCode05();
    std::cout << "===== 全部通过 =====\n";
    return 0;
}