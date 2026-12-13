// ============================================================
// 第 097 集【必备】质数判断、质因子分解、质数筛  ·  Code02_LargeNumberIsPrime3
// 题目：判断较大的数字是否是质数（Miller-Rabin，C++ 128 位版）
// 题目链接：https://www.luogu.com.cn/problem/U148828
// 原文件  ：src/class097/Code02_LargeNumberIsPrime3.java
//   注意：原 java 文件里其实没有 Java 代码，整个文件就是一段 C++ 代码（放在块注释里），
//   作者用它说明「C++ 同学把整型换成 128 位就能过全部测试」。下面先把那段代码原样保留，
//   再写成可编译的结构体版本，逻辑一字不改。
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_LargeNumberIsPrime3.cpp -o Code02_3
// ============================================================
/*
// 判断较大的数字是否是质数(Miller-Rabin测试)
// C++同学可以提交如下代码
// 可以通过所有测试用例，核心在于第11行，整型成了128位
// 测试链接 : https://www.luogu.com.cn/problem/U148828

#include <bits/stdc++.h>
using namespace std;

typedef __int128 ll;
typedef pair<int, int> pii;

template<typename T> inline T read() {
    T x = 0, f = 1; char ch = 0;
    for(; !isdigit(ch); ch = getchar()) if(ch == '-') f = -1;
    for(; isdigit(ch); ch = getchar()) x = (x << 3) + (x << 1) + (ch - '0');
    return x * f;
}

template<typename T> inline void write(T x) {
    if(x < 0) putchar('-'), x = -x;
    if(x > 9) write(x / 10);
    putchar(x % 10 + '0');
}

template<typename T> inline void print(T x, char ed = '\n') {
    write(x), putchar(ed);
}

ll t, n;

ll qpow(ll a, ll b, ll mod) {
    ll ret = 1;
    while(b) {
        if(b & 1) ret = (ret * a) % mod;
        a = (a * a) % mod;
        b >>= 1;
    }
    return ret % mod;
}

vector<ll> p = {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37};

bool miller_rabin(ll n) {
    if(n < 3 || n % 2 == 0) return n == 2;
    ll u = n - 1, t = 0;
    while(u % 2 == 0) u /= 2, ++ t;
    for(auto a : p) {
        if(n == a) return 1;
        if(n % a == 0) return 0;
        ll v = qpow(a, u, n);
        if(v == 1) continue;
        ll s = 1;
        for(; s <= t; ++ s) {
            if(v == n - 1) break;
            v = v * v % n;
        }
        if(s > t) return 0;
    }
    return 1;
}

int main() {
    t = read<ll>();
    while(t --) {
        n = read<ll>();
        if(miller_rabin(n)) puts("Yes");
        else puts("No");
    }
    return 0;
}
*/
#include <bits/stdc++.h>
using namespace std;

// 原代码没有类名，这里用文件名当结构体名，方法名、变量名全部照抄
struct Code02_LargeNumberIsPrime3 {

    // 原代码第 11 行：typedef __int128 ll; —— 整型成了 128 位，乘法同余不再溢出
    using ll = __int128;

    template<typename T> static T read() {
        T x = 0, f = 1; char ch = 0;
        for (; !isdigit((unsigned char) ch); ch = getchar()) if (ch == '-') f = -1;
        for (; isdigit((unsigned char) ch); ch = getchar()) x = (x << 3) + (x << 1) + (ch - '0');
        return x * f;
    }

    template<typename T> static void write(T x) {
        if (x < 0) putchar('-'), x = -x;
        if (x > 9) write(x / 10);
        putchar((int) (x % 10) + '0');
    }

    template<typename T> static void print(T x, char ed = '\n') {
        write(x), putchar(ed);
    }

    inline static vector<ll> p = { 2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37 };

    static ll qpow(ll a, ll b, ll mod) {
        ll ret = 1;
        while (b) {
            if (b & 1) ret = (ret * a) % mod;
            a = (a * a) % mod;
            b >>= 1;
        }
        return ret % mod;
    }

    static bool miller_rabin(ll n) {
        if (n < 3 || n % 2 == 0) return n == 2;
        ll u = n - 1, t = 0;
        while (u % 2 == 0) u /= 2, ++t;
        for (auto a : p) {
            if (n == a) return true;
            if (n % a == 0) return false;
            ll v = qpow(a, u, n);
            if (v == 1) continue;
            ll s = 1;
            for (; s <= t; ++s) {
                if (v == n - 1) break;
                v = v * v % n;
            }
            if (s > t) return false;
        }
        return true;
    }

};

#ifndef NO_MAIN
int main() {
    using ll = Code02_LargeNumberIsPrime3::ll;
    ll t = Code02_LargeNumberIsPrime3::read<ll>();
    while (t--) {
        ll n = Code02_LargeNumberIsPrime3::read<ll>();
        if (Code02_LargeNumberIsPrime3::miller_rabin(n)) puts("Yes");
        else puts("No");
    }
    return 0;
}
#endif