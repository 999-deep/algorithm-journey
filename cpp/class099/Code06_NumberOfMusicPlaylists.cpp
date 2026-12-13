// ============================================================
// 第 099 集【扩展】逆元和除法同余、容斥原理  ·  Code06_NumberOfMusicPlaylists
// 题目：播放列表的数量（LeetCode 920）
//   有 n 首不同的歌，要排一个长度 l 的播放列表：
//   1) 每首歌至少播放一次；2) 同一首歌再次播放前，必须已经播过其他 k 首歌。
//   返回方案数 % 1000000007。
// 题目链接：https://leetcode.cn/problems/number-of-music-playlists/
// 原文件  ：src/class099/Code06_NumberOfMusicPlaylists.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_NumberOfMusicPlaylists.cpp -o Code06
//   提交 LeetCode 时把类名改成 Solution（去掉 struct，方法保持 public）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_NumberOfMusicPlaylists {

    static const int MOD = 1000000007;

    static const int LIMIT = 100;

    inline static long long fac[LIMIT + 1];

    inline static long long inv[LIMIT + 1];

    static long long power(long long x, int n) {
        long long ans = 1;
        while (n > 0) {
            if ((n & 1) == 1) {
                ans = (ans * x) % MOD;
            }
            x = (x * x) % MOD;
            n >>= 1;
        }
        return ans;
    }

    // 原 Java 是 static { } 静态初始化块，C++ 里用「内联静态成员 + 初始化函数」等价实现
    static bool init() {
        fac[0] = 1;
        for (int i = 1; i <= LIMIT; i++) {
            fac[i] = ((long long) i * fac[i - 1]) % MOD;
        }
        inv[LIMIT] = power(fac[LIMIT], MOD - 2);
        for (int i = LIMIT - 1; i >= 0; i--) {
            inv[i] = ((long long) (i + 1) * inv[i + 1]) % MOD;
        }
        return true;
    }

    inline static bool inited = init();

    // 容斥直接化简成公式：枚举「有 i 首歌一次都没播」的坏集合，
    // 剩下 n-i 首里可用的其实是 n-i-k 首（规则 2 卡住最后 k 首），
    // 长度 l 的列表有 (n-i-k)^(l-k) 种排法，再乘上选出这 i 首的方案数。
    static int numMusicPlaylists(int n, int l, int k) {
        long long cur, ans = 0, sign = 1;
        for (int i = 0; i < n - k; i++, sign = sign == 1 ? (MOD - 1) : 1) {
            cur = (sign * power(n - i - k, l - k)) % MOD;
            cur = (cur * fac[n]) % MOD;
            cur = (cur * inv[i]) % MOD;
            cur = (cur * inv[n - i - k]) % MOD;
            ans = (ans + cur) % MOD;
        }
        return (int) ans;
    }

};

#ifndef NO_MAIN
int main() {
    int n, l, k;
    while (cin >> n >> l >> k) {
        cout << Code06_NumberOfMusicPlaylists::numMusicPlaylists(n, l, k) << "\n";
    }
    return 0;
}
#endif