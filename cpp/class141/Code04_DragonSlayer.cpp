// ============================================================
// 第 141 集【【扩展】中国剩余定理及其扩展】  ·  Code04_DragonSlayer
// 题目：屠龙勇士（洛谷 P4774 [NOI2018] 屠龙勇士）
//   n 只巨龙，血量 hp[i]，恢复能力 recovery[i]；初始 m 把剑，攻击力 init[i]。
//   每只龙只有血量恰好为 0 才能被杀死，面对某只龙只能用固定的剑：
//   攻击力不高于当前血量且最大的一把；若没有这样的剑，就选攻击力最低的一把。
//   按 1~n 顺序讨伐，杀完第 i 只龙后那把剑消失，并奖励攻击力 reward[i] 的剑。
//   勇士固定打击 ans 下让血量 <= 0，然后在恢复过程中若恰好出现血量 0 即杀死该龙。
//   求能杀死所有巨龙的最小 ans；无法做到返回 -1。
// 题目链接：https://www.luogu.com.cn/problem/P4774
// 原文件  ：src/class141/Code04_DragonSlayer.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_DragonSlayer.cpp -o Code04
// 本文件按原 java main 的朴素读入实现，n、m 的量级与原题一致时请配合 -O2。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_DragonSlayer {

    static const int MAXN = 100001;

    inline static long long hp[MAXN];

    inline static long long recovery[MAXN];

    inline static long long reward[MAXN];

    inline static long long init[MAXN];

    inline static long long attack[MAXN];

    // 原 Java 用 TreeMap<Long, Integer>，这里用 std::map<long long, int> 一一对应
    inline static map<long long, int> sorted;

    // 讲解139 - 扩展欧几里得算法
    inline static long long d, x, y, px, py;

    static void exgcd(long long a, long long b) {
        if (b == 0) {
            d = a;
            x = 1;
            y = 0;
        } else {
            exgcd(b, a % b);
            px = x;
            py = y;
            x = py;
            y = px - py * (a / b);
        }
    }

    // 讲解033 - 位运算实现乘法
    // a*b过程每一步都%mod，这么写是防止溢出，也叫龟速乘
    static long long multiply(long long a, long long b, long long mod) {
        a = (a % mod + mod) % mod;
        b = (b % mod + mod) % mod;
        long long ans = 0;
        while (b != 0) {
            if ((b & 1) != 0) {
                ans = (ans + a) % mod;
            }
            a = (a + a) % mod;
            b >>= 1;
        }
        return ans;
    }

    // 每只怪物根据血量找到攻击的剑
    // 哪只龙需要砍最多次，才能让其血量<=0，返回最多的次数
    static long long allocate(int n, int m) {
        sorted.clear();
        for (int i = 1; i <= m; i++) {
            sorted[init[i]]++;
        }
        long long mx = 0;
        for (int i = 1; i <= n; i++) {
            // TreeMap.floorKey(hp[i])：<= hp[i] 的最大键；不存在则取 firstKey()
            long long sword;
            auto it = sorted.upper_bound(hp[i]);
            if (it == sorted.begin()) {
                sword = sorted.begin()->first;
            } else {
                --it;
                sword = it->first;
            }
            attack[i] = sword;
            sorted[sword]--;
            if (sorted[sword] == 0) {
                sorted.erase(sword);
            }
            sorted[reward[i]]++;
            mx = max(mx, (hp[i] + attack[i] - 1) / attack[i]);
            // 血量 = 血量 % 恢复力，变成余数形式
            hp[i] %= recovery[i];
        }
        return mx;
    }

    // bi * ans ≡ ri(% mi)方程组求解 + 本题对解的特殊处理
    static long long compute(int n, int m) {
        // max变量很关键，最后的逻辑需要用到
        // 哪只龙需要砍最多次，才能让其血量<=0，这个最多的次数就是max
        // 【移植说明】原 java 里这个变量叫 max，C++ 里 max 与 std::max 冲突
        // （局部变量会遮蔽函数模板，Math.max 的对应写法就调不到了），故改名 mx，
        // 语义、所有注释里的含义完全不变。
        long long mx = allocate(n, m);
        long long tail = 0, lcm = 1, tmp, a, b, c, x0;
        // ans = lcm * x + tail
        for (int i = 1; i <= n; i++) {
            // ai * ans = ai * lcm * x + tail * ai  1号方程
            // ai * ans = ri * y + hi               2号方程
            // ai * lcm * x + ri * y = hi - tail * ai
            a = multiply(attack[i], lcm, recovery[i]);
            b = recovery[i];
            // 原 java 直接算 (hp[i] - attack[i] * tail)，在 long 上有溢出风险；
            // 这里用 __int128 取余，数学结果一致且不会溢出
            c = (long long)(((( __int128)hp[i] - (__int128)attack[i] * tail) % b + b) % b);
            exgcd(a, b);
            if (c % d != 0) {
                return -1;
            }
            x0 = multiply(x, c / d, b / d);
            tmp = lcm * (b / d);
            tail = (tail + multiply(x0, lcm, tmp)) % tmp;
            lcm = tmp;
        }
        // 通解 ans = ? * lcm + tail
        // 下面属于本题的特殊处理，注意max变量的含义
        // 上面的大思路是，对每只怪兽，根据如下的公式，整理出同余式
        // ans * a[i] = h[i] + 每只怪兽若干恢复次数 * r[i]
        // 同余式为，ans * a[i] ≡ h[i] (% r[i])
        // 注意！能建立起的同余式，需要默认"每只怪兽若干恢复次数"的范围是整数
        // 最终解出，ans = k * lcm + tail，tail是最小正数解
        // 但实际情况是，"每只怪兽若干恢复次数"毫无疑问是非负的，并不是整个整数域
        // 也就是说，需要确保把每只怪兽的血量砍到<=0，然后才能保证，每只怪兽若干恢复次数>=0
        // 也就是说，ans = k * lcm + tail，需要确保，ans >= max，注意max变量的含义！
        // 如果tail >= max，那么答案就是tail，此时k==0
        // 如果tail < max，想保证ans >= max，其实就是tail + k * lcm >= max
        // k = (max - tail) / lcm，向上取整，也就是k = (max - tail + lcm - 1) / lcm
        // 所以，ans = (max - tail + lcm - 1) / lcm * lcm + tail
        long long ans;
        if (tail >= mx) {
            ans = tail;
        } else {
            ans = (mx - tail + lcm - 1) / lcm * lcm + tail;
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    int cases;
    if (scanf("%d", &cases) != 1) {
        return 0;
    }
    for (int t = 1; t <= cases; t++) {
        int n, m;
        if (scanf("%d %d", &n, &m) != 2) {
            return 0;
        }
        for (int i = 1; i <= n; i++) {
            if (scanf("%lld", &Code04_DragonSlayer::hp[i]) != 1) {
                return 0;
            }
        }
        for (int i = 1; i <= n; i++) {
            if (scanf("%lld", &Code04_DragonSlayer::recovery[i]) != 1) {
                return 0;
            }
        }
        for (int i = 1; i <= n; i++) {
            if (scanf("%lld", &Code04_DragonSlayer::reward[i]) != 1) {
                return 0;
            }
        }
        for (int i = 1; i <= m; i++) {
            if (scanf("%lld", &Code04_DragonSlayer::init[i]) != 1) {
                return 0;
            }
        }
        printf("%lld\n", Code04_DragonSlayer::compute(n, m));
    }
    return 0;
}
#endif