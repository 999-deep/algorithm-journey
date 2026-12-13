// ============================================================
// 第 141 集【【扩展】中国剩余定理及其扩展】 · 对拍 / 边界测试
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests.exe
// 运行：.\tests.exe  ->  必须打印 all pass
// 覆盖：
//   1) Code01_CRT      vs 枚举暴力（模数互质）
//   2) Code02_EXCRT    vs 枚举暴力（模数不互质，含无解返回 -1）
//   3) Code03_GuessNumber（crt / excrt 两版）vs 枚举暴力，含负数余数
//   4) Code04_DragonSlayer vs 独立模拟暴力（正解 + 无解）
//   5) 龟速乘 vs __int128 乘法、lcm 逼近 10^18 的大边界
// ============================================================
#define NO_MAIN
#include "Code01_CRT.cpp"
#include "Code02_EXCRT.cpp"
#include "Code03_GuessNumber.cpp"
#include "Code04_DragonSlayer.cpp"

typedef long long ll;
typedef unsigned long long ull;

static mt19937_64 rng(20261211ULL);

ll rnd(ll lo, ll hi) {
    return lo + (ll)(rng() % (ull)(hi - lo + 1));
}

// 最小正数解暴力：枚举 x ∈ [1, limit]，无解返回 -1
ll bruteCon(ll r, ll m) {
    // 单条同余 x ≡ r (mod m) 的最小正数解
    return ((r % m) + m) % m;
}

ll bruteSystem(const vector<ll>& r, const vector<ll>& m, ll limit) {
    int n = (int)r.size();
    for (ll x = 1; x <= limit; x++) {
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            if (((x % m[i]) - (bruteCon(r[i], m[i])) % m[i] + m[i]) % m[i] != 0) {
                ok = false;
            }
        }
        if (ok) return x;
    }
    return -1;
}

ll lcmAll(const vector<ll>& m) {
    ll l = 1;
    for (ll v : m) l = l / __gcd(l, v) * v;
    return l;
}

// ---------------- 1) 中国剩余定理（模数互质） ----------------
void testCRT() {
    const int primes[] = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29};
    for (int iter = 0; iter < 3000; iter++) {
        int n = (int)rnd(1, 4);
        vector<ll> m, r;
        // 从互质的小素数里不重复地挑
        vector<int> pool(primes, primes + 10);
        shuffle(pool.begin(), pool.end(), rng);
        for (int i = 0; i < n; i++) m.push_back(pool[i]);
        for (int i = 0; i < n; i++) r.push_back(rnd(0, m[i] - 1));
        ll L = lcmAll(m);
        // 实例化到 Code01
        for (int i = 1; i <= n; i++) {
            Code01_CRT::m[i] = m[i - 1];
            Code01_CRT::r[i] = r[i - 1];
        }
        ll got = Code01_CRT::crt(n);
        ll want = bruteSystem(r, m, L);
        // crt 返回的是 [0, lcm) 的余数，0 与 lcm 同解
        if (want == -1) { cout << "FAIL crt 无解却有解\n"; exit(1); }
        if ((got % L + L) % L != want % L) {
            cout << "FAIL crt got=" << got << " want=" << want << " n=" << n << "\n";
            exit(1);
        }
        // 返回值本身必须是合法解
        for (int i = 0; i < n; i++) {
            if (got % m[i] != r[i] % m[i]) { cout << "FAIL crt 解不满足方程\n"; exit(1); }
        }
    }
    cout << "crt ok\n";
}

// ---------------- 2) 扩展中国剩余定理（模数不互质） ----------------
void testEXCRT() {
    for (int iter = 0; iter < 3000; iter++) {
        int n = (int)rnd(1, 4);
        vector<ll> m, r;
        ll L = 1;
        for (int i = 0; i < n; i++) {
            ll v = rnd(1, 12);
            L = L / __gcd(L, v) * v;
            if (L > 200000) { // 控制暴力规模
                L = L / v * __gcd(L, v);
                v = 1;
            }
            m.push_back(v);
            r.push_back(rnd(0, 3 * v)); // 余数允许大于模数，测一般化处理
        }
        for (int i = 1; i <= n; i++) {
            Code02_EXCRT::m[i] = m[i - 1];
            Code02_EXCRT::r[i] = r[i - 1];
        }
        ll got = Code02_EXCRT::excrt(n);
        ll want = bruteSystem(r, m, L);
        if (want == -1) {
            if (got != -1) { cout << "FAIL excrt 应无解 got=" << got << "\n"; exit(1); }
        } else {
            // 通解是 want + k*L，最小非负解应在 [0, L)
            ll norm = want % L;
            if (got != norm) {
                cout << "FAIL excrt got=" << got << " want=" << norm << "\n";
                exit(1);
            }
        }
    }
    cout << "excrt ok\n";
}

// ---------------- 3) 猜数字（负数余数） ----------------
void testGuessNumber() {
    for (int iter = 0; iter < 3000; iter++) {
        int n = (int)rnd(1, 4);
        vector<ll> m, r;
        ll L = 1;
        for (int i = 0; i < n; i++) {
            ll v = rnd(1, 12);
            L = L / __gcd(L, v) * v;
            if (L > 200000) {
                L = L / v * __gcd(L, v);
                v = 1;
            }
            m.push_back(v);
        }
        for (int i = 0; i < n; i++) r.push_back(rnd(-30, 30));
        // 模仿 main 的预处理
        vector<ll> rn(n);
        for (int i = 0; i < n; i++) rn[i] = (r[i] % m[i] + m[i]) % m[i];
        for (int i = 1; i <= n; i++) {
            Code03_GuessNumber::m[i] = m[i - 1];
            Code03_GuessNumber::r[i] = rn[i - 1];
        }
        ll gotE = Code03_GuessNumber::excrt(n);
        ll want = bruteSystem(rn, m, L);
        if (want == -1) {
            // 方程组本身矛盾（非互质模数下可能发生），此时必须返回 -1
            if (gotE != -1) {
                cout << "FAIL guess excrt 应无解 got=" << gotE << "\n";
                exit(1);
            }
            continue;
        }
        if (gotE != want % L) {
            cout << "FAIL guess excrt got=" << gotE << " want=" << want << "\n";
            exit(1);
        }
        // 模数互质时 crt 版本也必须一致
        bool coprime = true;
        for (int i = 0; i < n; i++)
            for (int j = i + 1; j < n; j++)
                if (__gcd(m[i], m[j]) != 1) coprime = false;
        if (coprime) {
            ll gotC = Code03_GuessNumber::crt(n);
            if ((gotC % L + L) % L != want % L) {
                cout << "FAIL guess crt got=" << gotC << " want=" << want << "\n";
                exit(1);
            }
        }
    }
    cout << "guessnumber ok\n";
}

// ---------------- 4) 屠龙勇士 ----------------
// 独立实现：multiset 选剑 + 直接从 ans=1 开始模拟
ll bruteDragon(int n, int m, vector<ll> hp0, const vector<ll>& rec,
               const vector<ll>& rew, const vector<ll>& ini) {
    multiset<ll> sword(ini.begin(), ini.end());
    vector<ll> atk(n, 0);
    ll mx = 0;
    for (int i = 0; i < n; i++) {
        auto it = sword.upper_bound(hp0[i]);
        ll pick;
        if (it == sword.begin()) {
            pick = *sword.begin();
        } else {
            --it;
            pick = *it;
        }
        atk[i] = pick;
        sword.erase(sword.find(pick));
        sword.insert(rew[i]);
        mx = max(mx, (hp0[i] + pick - 1) / pick);
    }
    ll L = 1;
    for (ll v : rec) L = L / __gcd(L, v) * v;
    if (L > 4000000) L = 4000000; // 测试里控制规模，正常不会触发
    for (ll ans = 1; ans <= mx + L; ans++) {
        bool ok = true;
        for (int i = 0; i < n && ok; i++) {
            __int128 dmg = (__int128)ans * atk[i];
            if (dmg < (__int128)hp0[i]) { ok = false; break; }
            if ((dmg - (__int128)hp0[i]) % rec[i] != 0) ok = false;
        }
        if (ok) return ans;
    }
    return -1;
}

void testDragon() {
    int solvable = 0, unsolvable = 0;
    for (int iter = 0; iter < 4000; iter++) {
        int n = (int)rnd(1, 4);
        int m = (int)rnd(1, 3);
        vector<ll> hp0(n), rec(n), rew(n), ini(m);
        for (int i = 0; i < n; i++) {
            hp0[i] = rnd(1, 40);
            rec[i] = rnd(1, 8);
            rew[i] = rnd(1, 8);
        }
        for (int i = 0; i < m; i++) ini[i] = rnd(1, 12);
        for (int i = 1; i <= n; i++) {
            Code04_DragonSlayer::hp[i] = hp0[i - 1];
            Code04_DragonSlayer::recovery[i] = rec[i - 1];
            Code04_DragonSlayer::reward[i] = rew[i - 1];
        }
        for (int i = 1; i <= m; i++) Code04_DragonSlayer::init[i] = ini[i - 1];
        ll got = Code04_DragonSlayer::compute(n, m);
        ll want = bruteDragon(n, m, hp0, rec, rew, ini);
        if (got != want) {
            cout << "FAIL dragon got=" << got << " want=" << want << " n=" << n << " m=" << m << "\n";
            for (int i = 0; i < n; i++)
                cout << "  hp=" << hp0[i] << " rec=" << rec[i] << " rew=" << rew[i] << "\n";
            for (int i = 0; i < m; i++) cout << "  init=" << ini[i] << "\n";
            exit(1);
        }
        if (got == -1) unsolvable++; else solvable++;
    }
    cout << "dragon ok (solvable=" << solvable << ", unsolvable=" << unsolvable << ")\n";
}

// ---------------- 5) 龟速乘 / 大边界 ----------------
void testMultiplyAndBig() {
    for (int iter = 0; iter < 2000; iter++) {
        ll mod = rnd(1, 1000000000000000000LL);
        ll a = rnd(-1000000000000000000LL, 1000000000000000000LL);
        ll b = rnd(-1000000000000000000LL, 1000000000000000000LL);
        ll got = Code01_CRT::multiply(a, b, mod);
        ll want = (ll)(((__int128)a * b % mod + mod) % mod);
        if (got != want) {
            cout << "FAIL multiply a=" << a << " b=" << b << " mod=" << mod
                 << " got=" << got << " want=" << want << "\n";
            exit(1);
        }
    }
    cout << "multiply ok\n";

    // lcm 逼近 10^18：两个大素数 + 小模数，CRT 与 EXCRT 互相验证
    {
        vector<ll> m = {999999937LL, 999999929LL, 2LL}; // 前两个为素数，乘积 ≈ 1e18
        vector<ll> r = {123456789LL, 987654321LL, 1LL};
        ll L = 1;
        for (ll v : m) L = L / __gcd(L, v) * v;
        for (int i = 1; i <= 3; i++) {
            Code01_CRT::m[i] = m[i - 1];
            Code01_CRT::r[i] = r[i - 1];
            Code02_EXCRT::m[i] = m[i - 1];
            Code02_EXCRT::r[i] = r[i - 1];
        }
        ll a1 = Code01_CRT::crt(3);
        ll a2 = Code02_EXCRT::excrt(3);
        if (a1 != a2) {
            cout << "FAIL big crt=" << a1 << " excrt=" << a2 << "\n";
            exit(1);
        }
        for (int i = 0; i < 3; i++) {
            if (a1 % m[i] != r[i] % m[i]) { cout << "FAIL big 解不满足方程\n"; exit(1); }
        }
        if (a1 < 0 || a1 >= L) { cout << "FAIL big 解不在 [0,lcm)\n"; exit(1); }
        // 再验最小性：a1 - L 必须为负（即 [0,L) 内唯一）
        if (a1 - L >= 0) { cout << "FAIL big 不是最小非负解\n"; exit(1); }
        cout << "big-lcm ok (" << L << ")\n";
    }

    // 非互质 + 大数：由同一个 x0 反推余数，保证方程组一致，再验证解满足所有方程
    {
        vector<ll> m = {1000000007LL * 2, 1000000007LL * 3, 5LL};
        ll x0 = 123456789012345LL;
        vector<ll> r;
        for (ll v : m) r.push_back(x0 % v);
        int n = 3;
        for (int i = 1; i <= n; i++) {
            Code02_EXCRT::m[i] = m[i - 1];
            Code02_EXCRT::r[i] = r[i - 1];
        }
        ll got = Code02_EXCRT::excrt(n);
        if (got == -1) { cout << "FAIL 非互质大数应可解\n"; exit(1); }
        for (int i = 0; i < n; i++)
            if (got % m[i] != r[i] % m[i]) { cout << "FAIL 非互质大数解错\n"; exit(1); }
        // 解的周期 L = lcm(m)，枚举一个周期内的可达性由同余保证，这里只查最小性上界
        ll L = 1;
        for (ll v : m) L = L / __gcd(L, v) * v;
        if (got >= L) { cout << "FAIL 非互质大数解不在 [0,lcm)\n"; exit(1); }
        cout << "big-excrt ok\n";
    }

    // n = 1e5 的规模边界（大部分模数为 1，保证 lcm <= 1e18）
    {
        int n = 100000;
        for (int i = 1; i <= n; i++) {
            Code02_EXCRT::m[i] = (i <= 40 ? 3 : 1);
            Code02_EXCRT::r[i] = 2;
        }
        ll got = Code02_EXCRT::excrt(n);
        if (got != 2) { cout << "FAIL 大规模 n=1e5 got=" << got << "\n"; exit(1); }
        cout << "scale ok\n";
    }
}

// 附加：Code01 与 Code02 在互质随机数据上一致性（两套独立流程）
void testCrossCRTEXCRT() {
    for (int iter = 0; iter < 1000; iter++) {
        int n = (int)rnd(1, 5);
        vector<ll> m, r;
        vector<int> cand = {2, 3, 4, 5, 7, 9, 11, 13, 25, 31};
        vector<int> pool;
        for (int v : cand) {
            bool ok = true;
            for (int u : pool) if (__gcd(u, v) != 1) ok = false;
            if (ok) pool.push_back(v);
        }
        shuffle(pool.begin(), pool.end(), rng);
        for (int i = 0; i < n; i++) {
            m.push_back(pool[i]);
            r.push_back(rnd(0, pool[i] - 1));
        }
        for (int i = 1; i <= n; i++) {
            Code01_CRT::m[i] = Code02_EXCRT::m[i] = m[i - 1];
            Code01_CRT::r[i] = Code02_EXCRT::r[i] = r[i - 1];
        }
        ll a = Code01_CRT::crt(n);
        ll b = Code02_EXCRT::excrt(n);
        if (a != b) {
            cout << "FAIL cross crt=" << a << " excrt=" << b << "\n";
            exit(1);
        }
    }
    cout << "cross ok\n";
}

int main() {
    testCRT();
    testEXCRT();
    testGuessNumber();
    testDragon();
    testMultiplyAndBig();
    testCrossCRTEXCRT();
    cout << "all pass\n";
    return 0;
}