// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code01_NiceDay1
// 题目：美好的每一天（区间内「重排可成回文」的子串个数）· 洛谷 P3604
//   给定长度为 n 的小写字符串 str，m 条查询 l r：
//   打印 str[l..r] 上有多少个子串，重排字符后能成为回文串（达标子串）。
//   1 <= n、m <= 6 * 10^4
// 题目链接：https://www.luogu.com.cn/problem/P3604
// 原文件  ：src/class179/Code01_NiceDay1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_NiceDay1.cpp -o Code01_NiceDay1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           cnt 是 1 << 26 的 26 位奇偶掩码表（约 256MB 静态数组）。
//           java 版逻辑正确但卡常，过题用 Code01_NiceDay2 的 C++ 版。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 美好的每一天，java版
// 给定一个长度为n的字符串str，其中都是小写字母
// 如果一个子串重新排列字符之后能成为回文串，那么该子串叫做达标子串
// 接下来有m条查询，格式为 l r : 打印str[l..r]范围上有多少达标子串
// 1 <= n、m <= 6 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P3604

// 保留原 Java 类名
struct Code01_NiceDay1 {

    static const int MAXN = 60002;

    // 26 位掩码的全部状态
    static const int MAXV = 1 << 26;

    inline static int n, m;

    // 前缀奇偶掩码，整体右移一位后，arr[i] 对应原串前缀 [1..i-1]
    inline static int arr[MAXN];

    struct Query {
        int l, r, id;
    };

    inline static Query query[MAXN];

    inline static int bi[MAXN];

    inline static int cnt[MAXV];

    inline static long long curAns = 0;

    inline static long long ans[MAXN];

    // 奇偶块排序：块号升序，块内一正一反
    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        if (bi[a.l] & 1) {
            return a.r < b.r;
        } else {
            return a.r > b.r;
        }
    }

    // 加入一个掩码 s：和窗口里已有的掩码配对
    static void add(int s) {
        curAns += cnt[s];
        cnt[s]++;
        for (int i = 0; i < 26; i++) {
            curAns += cnt[s ^ (1 << i)];
        }
    }

    // 删除一个掩码 s
    static void del(int s) {
        cnt[s]--;
        curAns -= cnt[s];
        for (int i = 0; i < 26; i++) {
            curAns -= cnt[s ^ (1 << i)];
        }
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= m; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int id = query[i].id;
            while (winl > jobl) {
                add(arr[--winl]);
            }
            while (winr < jobr) {
                add(arr[++winr]);
            }
            while (winl < jobl) {
                del(arr[winl++]);
            }
            while (winr > jobr) {
                del(arr[winr--]);
            }
            ans[id] = curAns;
        }
    }

    static void prepare() {
        // 前缀异或：arr[i] = 前缀 [1..i] 的字符奇偶掩码
        for (int i = 1; i <= n; i++) {
            arr[i] ^= arr[i - 1];
        }
        // 整体右移一位，让 arr[i] 对应前缀 [1..i-1]
        for (int i = n; i >= 0; i--) {
            arr[i + 1] = arr[i];
        }
        n++;
        int blen = (int) sqrt(n);
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        // 查询 [l..r] 变成窗口 [l..r+1]
        for (int i = 1; i <= m; i++) {
            query[i].r++;
        }
        sort(query + 1, query + m + 1, QueryCmp);
    }

    // 读写工具类
    struct FastReader {
        static const int BUFFER_SIZE = 1 << 16;
        char buffer[BUFFER_SIZE];
        int ptr = 0, len = 0;

        int readByte() {
            if (ptr >= len) {
                len = (int) fread(buffer, 1, BUFFER_SIZE, stdin);
                ptr = 0;
                if (len <= 0) {
                    return -1;
                }
            }
            return (unsigned char) buffer[ptr++];
        }

        int nextInt() {
            int c;
            do {
                c = readByte();
            } while (c != -1 && c <= ' ');
            bool neg = false;
            if (c == '-') {
                neg = true;
                c = readByte();
            }
            int val = 0;
            while (c != -1 && c > ' ') {
                val = val * 10 + (c - '0');
                c = readByte();
            }
            return neg ? -val : val;
        }

        char nextLowerCase() {
            int c;
            while (true) {
                c = readByte();
                if (c >= 'a' && c <= 'z') {
                    return (char) c;
                }
            }
        }
    };
};

#ifndef NO_MAIN
int main() {
    using C = Code01_NiceDay1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::arr[i] = 1 << (in.nextLowerCase() - 'a');
    }
    for (int i = 1; i <= C::m; i++) {
        C::query[i].l = in.nextInt();
        C::query[i].r = in.nextInt();
        C::query[i].id = i;
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        printf("%lld\n", C::ans[i]);
    }
    return 0;
}
#endif
