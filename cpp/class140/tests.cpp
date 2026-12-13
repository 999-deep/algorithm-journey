// ============================================================
// 第 140 集 测试：扩展欧几里得与二元一次不定方程
//   1) Code01_DiophantineEquation1 / 2：a,b,c <= 12 全枚举对拍（含无解 /
//      无正整数解 / 有正整数解三种情形），大规模随机用不变量交叉验证，
//      两个版本逐字节比对
//   2) Code02_FrogsMeeting：小环全枚举对拍（同余方程暴力扫描），
//      大边界用 (x1+m*t)%l == (x2+n*t)%l 与周期上界独立验证
//   3) Code03_HowManyPoints：坐标 [-5,5] 全部整点暴力 + 大边界
//   4) Code04_Area：矩形 / 直角三角形 / 正八边形，边界与内部格点逐点暴力，
//      再验证 Pick 定理 I + B/2 - 1 == A
//   5) Code05_LargestUnattainable：a,b <= 40 互质时 DP 求最大不可表示数
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// ============================================================
#define NO_MAIN
#include "Code01_DiophantineEquation1.cpp"
#include "Code01_DiophantineEquation2.cpp"
#include "Code02_FrogsMeeting.cpp"
#include "Code03_HowManyPoints.cpp"
#include "Code04_Area.cpp"
#include "Code05_LargestUnattainable.cpp"

static std::mt19937 rng(20261211u);

static long long rndLong(long long lo, long long hi) {
    std::uniform_int_distribution<long long> d(lo, hi);
    return d(rng);
}

static int checks = 0;

static void check(bool ok, const string& what) {
    checks++;
    if (!ok) {
        cout << "FAIL: " << what << "\n";
        exit(1);
    }
}

static long long modNorm(long long v, long long m) {
    long long r = v % m;
    return r < 0 ? r + m : r;
}

// ------------------------------------------------------------
// 1) 二元一次不定方程
// ------------------------------------------------------------

// 暴力：a,b,c 都很小时直接按定义扫。
// 整数解存在的充要条件是 gcd(a,b) | c。
// x 的最小正值只需在 [1,b] 内找（解 x 的周期是 b/gcd），y 同理在 [1,a] 内找。
static string bruteDio(long long a, long long b, long long c) {
    if (modNorm(c, std::gcd(a, b)) != 0) {
        return "-1";
    }
    long long xmin = -1, ymin = -1;
    for (long long x = 1; x <= b; x++) {
        if (modNorm(c - a * x, b) == 0) {
            xmin = x;
            break;
        }
    }
    for (long long y = 1; y <= a; y++) {
        if (modNorm(c - b * y, a) == 0) {
            ymin = y;
            break;
        }
    }
    // x 最小正值对应的 y，若它 <= 0，则所有正整数解都不存在
    long long yAtXmin = (c - a * xmin) / b;
    if (yAtXmin <= 0) {
        return to_string(xmin) + " " + to_string(ymin);
    }
    long long cnt = 0, mnx = 0, mxx = 0, mny = 0, mxy = 0;
    for (long long x = 1; a * x <= c; x++) {
        long long rem = c - a * x;
        if (rem % b == 0 && rem / b >= 1) {
            long long y = rem / b;
            if (cnt == 0) {
                mnx = x;
                mxy = y;
            }
            cnt++;
            mxx = x;
            mny = y;
        }
    }
    if (cnt == 0) {
        return to_string(xmin) + " " + to_string(ymin);
    }
    return to_string(cnt) + " " + to_string(mnx) + " " + to_string(mny) + " "
        + to_string(mxx) + " " + to_string(mxy);
}

static void checkDioLarge(long long a, long long b, long long c) {
    string s1 = Code01_DiophantineEquation1::solve(a, b, c);
    string s2 = Code01_DiophantineEquation2::solve(a, b, c);
    check(s1 == s2, "两个版本的输出不一致: a=" + to_string(a) + " b=" + to_string(b) + " c=" + to_string(c)
        + "\n  v1=" + s1 + "  v2=" + s2);

    istringstream iss(s1);
    vector<long long> v;
    long long z;
    while (iss >> z) {
        v.push_back(z);
    }
    long long g = std::gcd(a, b);
    long long xd = b / g;
    long long yd = a / g;
    string ctx = " a=" + to_string(a) + " b=" + to_string(b) + " c=" + to_string(c) + " out=" + s1;

    if (v.size() == 1) {
        check(v[0] == -1, "单值只能是 -1" + ctx);
        check(c % g != 0, "输出 -1 但 c 能被 gcd 整除" + ctx);
    } else if (v.size() == 2) {
        check(c % g == 0, "输出两个值但无整数解" + ctx);
        long long x = v[0], y = v[1];
        check(x >= 1 && x <= xd, "最小正 x 不在 [1, b/g]" + ctx);
        check(y >= 1 && y <= yd, "最小正 y 不在 [1, a/g]" + ctx);
        check(((long long) ((__int128) c - (__int128) a * x) % b) == 0, "x 不是解" + ctx);
        check(((long long) ((__int128) c - (__int128) b * y) % a) == 0, "y 不是解" + ctx);
        __int128 yAtXmin = ((__int128) c - (__int128) a * x) / b;
        check(yAtXmin <= 0, "x 最小那组的 y 应 <= 0" + ctx);
    } else {
        check(v.size() == 5, "输出个数只能是 1/2/5" + ctx);
        long long cnt = v[0], xmin = v[1], ymin = v[2], xmax = v[3], ymax = v[4];
        check(cnt >= 1, "正整数解个数应 >= 1" + ctx);
        check((__int128) a * xmin + (__int128) b * ymax == (__int128) c, "a*xmin+b*ymax != c" + ctx);
        check((__int128) a * xmax + (__int128) b * ymin == (__int128) c, "a*xmax+b*ymin != c" + ctx);
        check((__int128) (xmax - xmin) == (__int128) (cnt - 1) * xd, "x 的跨度与个数不匹配" + ctx);
        check((__int128) (ymax - ymin) == (__int128) (cnt - 1) * yd, "y 的跨度与个数不匹配" + ctx);
        check(cnt == (ymax - 1) / yd + 1, "个数公式不成立" + ctx);
        check(xmin >= 1 && xmin <= xd && ymin >= 1 && ymin <= yd, "最值越界" + ctx);
        check(xmax >= xmin && ymax >= ymin, "最值顺序反了" + ctx);
    }
}

static void testDiophantine() {
    // 小数据全枚举对拍
    for (long long a = 1; a <= 12; a++) {
        for (long long b = 1; b <= 12; b++) {
            for (long long c = 1; c <= 12; c++) {
                string want = bruteDio(a, b, c) + "\n";
                string got1 = Code01_DiophantineEquation1::solve(a, b, c);
                string got2 = Code01_DiophantineEquation2::solve(a, b, c);
                check(got1 == want, "小数据对拍失败 v1 a=" + to_string(a) + " b=" + to_string(b)
                    + " c=" + to_string(c) + " want=" + want + " got=" + got1);
                check(got2 == want, "小数据对拍失败 v2 a=" + to_string(a) + " b=" + to_string(b)
                    + " c=" + to_string(c) + " want=" + want + " got=" + got2);
            }
        }
    }
    // 中等规模：c 取到 5000，仍可暴力
    for (int it = 0; it < 2000; it++) {
        long long a = rndLong(1, 60);
        long long b = rndLong(1, 60);
        long long c = rndLong(1, 5000);
        string want = bruteDio(a, b, c) + "\n";
        check(Code01_DiophantineEquation1::solve(a, b, c) == want, "中等规模对拍失败");
        check(Code01_DiophantineEquation2::solve(a, b, c) == want, "中等规模对拍失败(v2)");
    }
    // 最大边界 1e9：用不变量验证
    long long edges[][3] = {
        {1, 1, 1},
        {1, 1000000000LL, 1000000000LL},
        {1000000000LL, 999999999LL, 1000000000LL},
        {1000000000LL, 1000000000LL, 1000000000LL},
        {1000000000LL, 1000000000LL, 999999999LL},
        {1, 1, 1000000000LL},
        {2, 4, 999999999LL},
        {999999937LL, 1000000000LL, 1000000000LL},
        {1000000000LL, 1, 1},
        {999999999LL, 999999937LL, 1000000000LL}
    };
    for (auto& e : edges) {
        checkDioLarge(e[0], e[1], e[2]);
    }
    for (int it = 0; it < 3000; it++) {
        long long a = rndLong(1, 1000000000LL);
        long long b = rndLong(1, 1000000000LL);
        long long c = rndLong(1, 1000000000LL);
        checkDioLarge(a, b, c);
    }
    // 特殊构造：gcd 恰好等于 c / 等于 a / b
    for (int it = 0; it < 500; it++) {
        long long g = rndLong(1, 1000);
        long long a = g * rndLong(1, 1000000000LL / g);
        long long b = g * rndLong(1, 1000000000LL / g);
        long long c = g * rndLong(1, 1000000000LL / g);
        checkDioLarge(a, b, c);
    }
    cout << "[1/5] DiophantineEquation OK\n";
}

// ------------------------------------------------------------
// 2) 青蛙的约会
// ------------------------------------------------------------

static string bruteFrogs(long long x1, long long x2, long long m, long long n, long long l) {
    for (long long t = 0; t <= l; t++) {
        if (modNorm(x1 + m * t, l) == modNorm(x2 + n * t, l)) {
            return to_string(t);
        }
    }
    return "Impossible";
}

static void checkFrogsLarge(long long x1, long long x2, long long m, long long n, long long l) {
    string s = Code02_FrogsMeeting::solve(x1, x2, m, n, l);
    long long d = m - n;
    long long g = std::gcd(std::llabs(d), l);
    bool solvable = modNorm(x2 - x1, g) == 0;
    string ctx = " x1=" + to_string(x1) + " x2=" + to_string(x2) + " m=" + to_string(m)
        + " n=" + to_string(n) + " l=" + to_string(l) + " out=" + s;
    if (s == "Impossible\n") {
        check(!solvable, "无解判定错误" + ctx);
        return;
    }
    check(solvable, "误判无解" + ctx);
    long long t = stoll(s);
    check(t >= 1, "相遇时间应为正" + ctx);
    long long p = l / g;   // 相对位置变化的周期
    check(t <= p, "t 超过周期上界" + ctx);
    __int128 posA = (__int128) x1 + (__int128) m * t;
    __int128 posB = (__int128) x2 + (__int128) n * t;
    check((long long) ((posA - posB) % l) == 0, "输出的 t 不相遇" + ctx);
}

static void testFrogs() {
    for (long long l = 2; l <= 24; l++) {
        for (long long x1 = 0; x1 < l; x1++) {
            for (long long x2 = 0; x2 < l; x2++) {
                if (x1 == x2) {
                    continue;
                }
                for (long long m = 1; m <= 8; m++) {
                    for (long long n = 1; n <= 8; n++) {
                        string want = bruteFrogs(x1, x2, m, n, l);
                        string got = Code02_FrogsMeeting::solve(x1, x2, m, n, l);
                        check(got == want + "\n", "小环对拍失败 x1=" + to_string(x1) + " x2=" + to_string(x2)
                            + " m=" + to_string(m) + " n=" + to_string(n) + " l=" + to_string(l)
                            + " want=" + want + " got=" + got);
                    }
                }
            }
        }
    }
    // 中等规模随机暴力
    for (int it = 0; it < 1000; it++) {
        long long l = rndLong(2, 400);
        long long x1 = rndLong(0, l - 1);
        long long x2 = rndLong(0, l - 1);
        if (x1 == x2) {
            x2 = (x2 + 1) % l;
        }
        long long m = rndLong(1, 400);
        long long n = rndLong(1, 400);
        string want = bruteFrogs(x1, x2, m, n, l);
        string got = Code02_FrogsMeeting::solve(x1, x2, m, n, l);
        check(got == want + "\n", "中等规模对拍失败");
    }
    // 最大边界
    long long edges[][5] = {
        {123456789LL, 987654321LL, 2000000000LL, 1LL, 3000000000LL},
        {0, 1, 1, 2, 3000000000LL},
        {1, 2999999999LL, 2999999999LL, 1, 3000000000LL},
        {1000000000LL, 1, 1999999999LL, 999999999LL, 3000000000LL},
        {0, 2999999999LL, 1, 1, 3000000000LL},
        {7, 1000000007LL, 2000000000LL, 1000000000LL, 2999999999LL},
        {1, 2, 3, 3, 1000000000LL}
    };
    for (auto& e : edges) {
        checkFrogsLarge(e[0], e[1], e[2], e[3], e[4]);
    }
    for (int it = 0; it < 2000; it++) {
        long long l = rndLong(2, 3000000000LL);
        long long x1 = rndLong(0, l - 1);
        long long x2 = rndLong(0, l - 1);
        if (x1 == x2) {
            x2 = (x2 + 1) % l;
        }
        long long m = rndLong(1, 2000000000LL);
        long long n = rndLong(1, 2000000000LL);
        checkFrogsLarge(x1, x2, m, n, l);
    }
    cout << "[2/5] FrogsMeeting OK\n";
}

// ------------------------------------------------------------
// 3) 格点连线上的格点数
// ------------------------------------------------------------

static long long brutePoints(long long x1, long long y1, long long x2, long long y2) {
    long long cnt = 0;
    for (long long x = min(x1, x2); x <= max(x1, x2); x++) {
        for (long long y = min(y1, y2); y <= max(y1, y2); y++) {
            long long cross = (x2 - x1) * (y - y1) - (y2 - y1) * (x - x1);
            if (cross != 0) {
                continue;
            }
            // 共线后判断是否落在线段内（叉积为 0 时用包围盒即可）
            if (x >= min(x1, x2) && x <= max(x1, x2) && y >= min(y1, y2) && y <= max(y1, y2)) {
                cnt++;
            }
        }
    }
    return cnt;
}

static void testHowManyPoints() {
    for (long long x1 = -5; x1 <= 5; x1++) {
        for (long long y1 = -5; y1 <= 5; y1++) {
            for (long long x2 = -5; x2 <= 5; x2++) {
                for (long long y2 = -5; y2 <= 5; y2++) {
                    long long want = brutePoints(x1, y1, x2, y2);
                    long long got = Code03_HowManyPoints::solve(x1, y1, x2, y2);
                    check(got == want, "格点对拍失败 (" + to_string(x1) + "," + to_string(y1) + ")-("
                        + to_string(x2) + "," + to_string(y2) + ") want=" + to_string(want)
                        + " got=" + to_string(got));
                }
            }
        }
    }
    // 大边界
    check(Code03_HowManyPoints::solve(-1000000000LL, -1000000000LL, 1000000000LL, 1000000000LL) == 2000000001LL,
        "对角大边界");
    check(Code03_HowManyPoints::solve(0, 0, 1000000000LL, 999999999LL) == 2, "互质大边界");
    check(Code03_HowManyPoints::solve(-1000000000LL, 5, -1000000000LL, 5) == 1, "重合点");
    check(Code03_HowManyPoints::solve(-1000000000LL, 0, 1000000000LL, 0) == 2000000001LL, "水平大边界");
    check(Code03_HowManyPoints::solve(0, -1000000000LL, 0, 1000000000LL) == 2000000001LL, "垂直大边界");
    for (int it = 0; it < 2000; it++) {
        long long x1 = rndLong(-1000000000LL, 1000000000LL);
        long long y1 = rndLong(-1000000000LL, 1000000000LL);
        long long x2 = rndLong(-1000000000LL, 1000000000LL);
        long long y2 = rndLong(-1000000000LL, 1000000000LL);
        long long got = Code03_HowManyPoints::solve(x1, y1, x2, y2);
        long long g = std::gcd(std::llabs(x1 - x2), std::llabs(y1 - y2));
        check(got == g + 1, "gcd 公式交叉验证失败");
        check(got >= 1, "格点数至少 1");
    }
    cout << "[3/5] HowManyPoints OK\n";
}

// ------------------------------------------------------------
// 4) 多边形：内部格点、边上格点、面积
// ------------------------------------------------------------

struct BruteAreaRes {
    long long inners;
    long long edges;
    double area;
};

static bool onSegment(long long px, long long py, long long x1, long long y1, long long x2, long long y2) {
    long long cross = (x2 - x1) * (py - y1) - (y2 - y1) * (px - x1);
    if (cross != 0) {
        return false;
    }
    return min(x1, x2) <= px && px <= max(x1, x2) && min(y1, y2) <= py && py <= max(y1, y2);
}

static BruteAreaRes bruteArea(const vector<pair<int, int>>& moves) {
    vector<pair<long long, long long>> pts;
    pts.push_back({0, 0});
    for (auto& mv : moves) {
        pts.push_back({pts.back().first + mv.first, pts.back().second + mv.second});
    }
    check(pts.back().first == 0 && pts.back().second == 0, "测试多边形的位移没有闭合");

    int n = (int) pts.size() - 1;
    long long edges = 0;
    double cross2 = 0;
    long long minx = 0, maxx = 0, miny = 0, maxy = 0;
    for (int i = 0; i < n; i++) {
        long long x1 = pts[i].first, y1 = pts[i].second;
        long long x2 = pts[i + 1].first, y2 = pts[i + 1].second;
        edges += std::gcd(std::llabs(x2 - x1), std::llabs(y2 - y1));
        cross2 += (double) (x1 * y2 - x2 * y1);
        minx = min(minx, x2);
        maxx = max(maxx, x2);
        miny = min(miny, y2);
        maxy = max(maxy, y2);
    }
    BruteAreaRes res;
    res.edges = edges;
    res.area = cross2 / 2;
    res.inners = 0;
    long long boundary = 0;
    for (long long x = minx; x <= maxx; x++) {
        for (long long y = miny; y <= maxy; y++) {
            bool on = false;
            for (int i = 0; i < n && !on; i++) {
                if (onSegment(x, y, pts[i].first, pts[i].second, pts[i + 1].first, pts[i + 1].second)) {
                    on = true;
                }
            }
            if (on) {
                boundary++;
                continue;
            }
            // 射线法：向 +x 方向发射水平射线，统计穿越次数
            bool inside = false;
            for (int i = 0; i < n; i++) {
                long long x1 = pts[i].first, y1 = pts[i].second;
                long long x2 = pts[i + 1].first, y2 = pts[i + 1].second;
                if ((y1 > y) != (y2 > y)) {
                    double xCross = (double) x1 + (double) (y - y1) * (double) (x2 - x1) / (double) (y2 - y1);
                    if ((double) x < xCross) {
                        inside = !inside;
                    }
                }
            }
            if (inside) {
                res.inners++;
            }
        }
    }
    // 逐点扫描出的边界数必须和 gcd 求出的边界数一致
    check(boundary == edges, "边界格点扫描值与 gcd 公式不一致: " + to_string(boundary)
        + " vs " + to_string(edges));
    return res;
}

static void checkArea(int t, const vector<pair<int, int>>& moves) {
    BruteAreaRes want = bruteArea(moves);
    string s = Code04_Area::solve(t, moves);
    istringstream iss(s);
    string tag, id;
    long long inners, edges;
    double area;
    iss >> tag >> id >> inners >> edges >> area;
    check(tag == "Scenario" && id == "#" + to_string(t) + ":", "题头格式错误: " + s);
    check(inners == want.inners, "内部格点数错误 t=" + to_string(t) + " want=" + to_string(want.inners)
        + " got=" + to_string(inners) + "\n" + s);
    check(edges == want.edges, "边界格点数错误 t=" + to_string(t) + " want=" + to_string(want.edges)
        + " got=" + to_string(edges) + "\n" + s);
    check(std::fabs(area - want.area) < 1e-9, "面积错误 t=" + to_string(t) + " want=" + to_string(want.area)
        + " got=" + to_string(area) + "\n" + s);
    // Pick 定理：A = I + B/2 - 1
    check(std::fabs(want.area - (want.inners + want.edges / 2.0 - 1)) < 1e-9, "Pick 定理不成立");
}

static void testArea() {
    int t = 1;
    for (int w = 1; w <= 10; w++) {
        for (int h = 1; h <= 10; h++) {
            // 矩形 (0,0)->(w,0)->(w,h)->(0,h)，逆时针
            checkArea(t++, {{w, 0}, {0, h}, {-w, 0}, {0, -h}});
            // 直角三角形 (0,0)->(w,0)->(0,h)，逆时针
            checkArea(t++, {{w, 0}, {-w, h}, {0, -h}});
        }
    }
    // 正八边形 (0,0),(1,0),(2,1),(2,2),(1,3),(0,3),(-1,2),(-1,1)
    checkArea(t++, {{1, 0}, {1, 1}, {0, 1}, {-1, 1}, {-1, 0}, {-1, -1}, {0, -1}, {1, -1}});
    // 放大两倍的正八边形
    checkArea(t++, {{2, 0}, {2, 2}, {0, 2}, {-2, 2}, {-2, 0}, {-2, -2}, {0, -2}, {2, -2}});
    // 题目规模上限：100 段位移，每段 ±100，用大矩形逼近
    checkArea(t++, {{100, 0}, {0, 100}, {-100, 0}, {0, -100}});
    cout << "[4/5] Area OK\n";
}

// ------------------------------------------------------------
// 5) 无法组成的最大值
// ------------------------------------------------------------

static long long bruteLargest(long long a, long long b) {
    int lim = (int) (a * b);
    vector<char> ok(lim + 1, 0);
    ok[0] = 1;
    for (int i = (int) a; i <= lim; i++) {
        if (ok[i - a]) {
            ok[i] = 1;
        }
    }
    for (int i = (int) b; i <= lim; i++) {
        if (ok[i - b]) {
            ok[i] = 1;
        }
    }
    long long last = -1;
    for (int i = 1; i <= lim; i++) {
        if (!ok[i]) {
            last = i;
        }
    }
    // 超过 a*b-a-b 的数必须全部可以表示（用两轮 DP 已覆盖到 a*b）
    for (int i = (int) (a * b - a - b) + 1; i <= lim; i++) {
        check(ok[i], "a=" + to_string(a) + " b=" + to_string(b) + " 的数 " + to_string(i) + " 应可表示");
    }
    return last;
}

static void testLargestUnattainable() {
    for (long long a = 2; a <= 40; a++) {
        for (long long b = a + 1; b <= 40; b++) {
            if (std::gcd(a, b) != 1) {
                continue;
            }
            long long want = bruteLargest(a, b);
            long long got = Code05_LargestUnattainable::solve(a, b);
            check(got == want, "a=" + to_string(a) + " b=" + to_string(b) + " want=" + to_string(want)
                + " got=" + to_string(got));
            check(got == a * b - a - b, "公式不成立");
        }
    }
    // 大边界
    check(Code05_LargestUnattainable::solve(999999999LL, 1000000000LL)
        == 999999999LL * 1000000000LL - 999999999LL - 1000000000LL, "1e9 边界");
    check(Code05_LargestUnattainable::solve(1, 1) == -1, "a=b=1 边界（题面保证互质且通常 >1）");
    for (int it = 0; it < 1000; it++) {
        long long a = rndLong(1, 1000000000LL);
        long long b = rndLong(1, 1000000000LL);
        if (std::gcd(a, b) != 1) {
            continue;
        }
        check(Code05_LargestUnattainable::solve(a, b) == (__int128) a * b - a - b, "随机公式验证");
    }
    cout << "[5/5] LargestUnattainable OK\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    testDiophantine();
    testFrogs();
    testHowManyPoints();
    testArea();
    testLargestUnattainable();

    cout << "checks = " << checks << "\n";
    cout << "all pass\n";
    return 0;
}