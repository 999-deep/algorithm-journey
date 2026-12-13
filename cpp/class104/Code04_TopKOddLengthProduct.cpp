// ============================================================
// 第 104 集【扩展】 Manacher算法相关题目  ·  Code04_TopKOddLengthProduct
// 题目：长度前k名的奇数长度回文子串长度乘积（洛谷 P1659 拉拉队排练）
//   给定字符串 s 和数值 k，只关心所有奇数长度的回文子串，
//   返回其中长度前 k 名的回文子串的长度乘积（对 19930726 取模）；
//   如果奇数长度回文子串个数不够 k 个，返回 -1。
// 题目链接：https://www.luogu.com.cn/problem/P1659
// 原文件  ：src/class104/Code04_TopKOddLengthProduct.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_TopKOddLengthProduct.cpp -o Code04
// 说明    ：ACM 模式，提交时把 struct 名改成 Main（原 java 注释也这么写）
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_TopKOddLengthProduct {

    static const int MOD = 19930726;

    // 原 java 里 MAXN 就是 10000001，这里照抄。
    // 提醒：P1659 的 n 上限只有 1e6，而三张静态表加起来约
    //   p   10000001*2*4B = 80MB
    //   cnt 10000001*4B   = 40MB
    //   ss  10000001*2*1B = 20MB
    // 共约 140MB。如果平台内存卡得紧（128MB），把 MAXN 改成 1000002 即可，逻辑完全不变。
    static const int MAXN = 10000001;

    // 原 java 里的 String[] mk 只是拿来切第一行输入，这里保留同名变量
    inline static vector<string> mk;

    inline static int m, n;

    inline static long long k;

    inline static char ss[MAXN << 1];
    inline static int p[MAXN << 1];
    inline static int cnt[MAXN];

    static int compute(const string& s) {
        manacher(s);
        // 每个奇数下标的中心（对应原串的某个字符）算一个「最长奇数回文」
        // p[i] - 1 就是该中心能给出的最长奇数长度
        for (int i = 1; i < n; i += 2) {
            cnt[p[i] - 1]++;
        }
        long long ans = 1;
        long long sum = 0;
        // 从最长往短扫，cnt 做后缀和：sum 就是「长度 >= len 的奇数回文子串个数」
        for (int len = (m & 1) == 1 ? m : (m - 1); len >= 1 && k > 0; len -= 2) {
            sum += cnt[len];
            ans = (ans * power(len, min(k, sum))) % MOD;
            k -= sum;
        }
        return k > 0 ? -1 : (int)ans;
    }

    static void manacher(const string& str) {
        manacherss(str);
        for (int i = 0, c = 0, r = 0, len; i < n; i++) {
            len = r > i ? min(p[2 * c - i], r - i) : 1;
            while (i + len < n && i - len >= 0 && ss[i + len] == ss[i - len]) {
                len++;
            }
            if (i + len > r) {
                r = i + len;
                c = i;
            }
            p[i] = len;
        }
    }

    static void manacherss(const string& a) {
        n = (int)a.size() * 2 + 1;
        for (int i = 0, j = 0; i < n; i++) {
            ss[i] = (i & 1) == 0 ? '#' : a[j++];
        }
    }

    static long long power(long long x, long long e) {
        long long ans = 1;
        while (e > 0) {
            if ((e & 1) == 1) {
                ans = (ans * x) % MOD;
            }
            x = (x * x) % MOD;
            e >>= 1;
        }
        return ans;
    }
};

#ifndef NO_MAIN
// 原 java main：第一行 "n k"，第二行一个串；输出答案
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    string line;
    getline(cin, line);
    stringstream ss1(line);
    string a, b;
    ss1 >> a >> b;
    Code04_TopKOddLengthProduct::m = stoi(a);
    Code04_TopKOddLengthProduct::k = stoll(b);

    string s;
    getline(cin, s);
    cout << Code04_TopKOddLengthProduct::compute(s) << "\n";
    return 0;
}
#endif