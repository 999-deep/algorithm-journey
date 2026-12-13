// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code06_NotForget1
// 题目：盼君勿忘（区间所有子序列去重累加和 % p）· 洛谷 P5072
//   一个序列中每种数字只保留一个，得到的累加和叫「去重累加和」。
//   给定长度 n 的数组 arr，m 条查询 l r p：
//   把 arr[l..r] 的每个子序列的去重累加和都加起来，% p 后打印。
//   1 <= n、m、arr[i] <= 10^5，1 <= p <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P5072
// 原文件  ：src/class179/Code06_NotForget1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_NotForget1.cpp -o Code06_NotForget1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           java 版逻辑正确但卡常，过题用 Code06_NotForget2 的 C++ 版。
//           双向链表串起「非空的次数桶」，光速幂算 2 的幂。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 盼君勿忘，java版
// 一个序列中每种数字只保留一个，得到的累加和，叫做去重累加和
// 给定一个长度为n的数组arr，接下来是m条查询，查询格式如下
// 查询 l r p : arr[l..r]范围上，每个子序列的去重累加和，都累加起来 % p 的结果打印
// 1 <= n、m、arr[i] <= 10^5
// 1 <= p <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P5072

// 保留原 Java 类名
struct Code06_NotForget1 {

    static const int MAXN = 100001;

    static const int MAXB = 401;

    inline static int n, m;

    inline static int arr[MAXN];

    // 查询任务，l、r、p、id
    struct Query {
        int l, r, p, id;
    };

    inline static Query query[MAXN];

    inline static int bi[MAXN];

    // 有效次数桶组成的双向链表
    // 有数字进入次数桶，该次数桶才进入链表，链表内部不需要有序组织
    inline static int head;

    inline static int lst[MAXN];

    inline static int nxt[MAXN];

    // cnt[v] = c，表示v这个数出现了c次，也可以说v在c次桶里
    // sum[c] = x，表示c次桶内的数字，每种数字只统计一次，累加和为x
    inline static int cnt[MAXN];

    inline static long long sum[MAXN];

    // 光速幂
    // 假设[l..r]范围长度len，blockLen为块的长度，blockNum为块的数量
    // smlPower[i]，表示p的i次方的值，i <= blockLen
    // bigPower[i]，表示p的(i * blockLen)次方的值，i <= blockNum
    inline static long long smlPower[MAXB];

    inline static long long bigPower[MAXB];

    inline static long long ans[MAXN];

    static bool QueryCmp(const Query& x, const Query& y) {
        if (bi[x.l] != bi[y.l]) {
            return bi[x.l] < bi[y.l];
        }
        if (bi[x.l] & 1) {
            return x.r < y.r;
        } else {
            return x.r > y.r;
        }
    }

    static void addNode(int x) {
        lst[head] = x;
        nxt[x] = head;
        head = x;
    }

    static void delNode(int x) {
        if (x == head) {
            head = nxt[head];
            lst[head] = 0;
            nxt[x] = 0;
        } else {
            nxt[lst[x]] = nxt[x];
            lst[nxt[x]] = lst[x];
            lst[x] = 0;
            nxt[x] = 0;
        }
    }

    // 加入一个数字 num
    static void add(int num) {
        if (cnt[num] > 0) {
            sum[cnt[num]] -= num;
        }
        if (cnt[num] > 0 && sum[cnt[num]] == 0) {
            delNode(cnt[num]);
        }
        cnt[num]++;
        if (cnt[num] > 0 && sum[cnt[num]] == 0) {
            addNode(cnt[num]);
        }
        if (cnt[num] > 0) {
            sum[cnt[num]] += num;
        }
    }

    // 删除一个数字 num
    static void del(int num) {
        if (cnt[num] > 0) {
            sum[cnt[num]] -= num;
        }
        if (cnt[num] > 0 && sum[cnt[num]] == 0) {
            delNode(cnt[num]);
        }
        cnt[num]--;
        if (cnt[num] > 0 && sum[cnt[num]] == 0) {
            addNode(cnt[num]);
        }
        if (cnt[num] > 0) {
            sum[cnt[num]] += num;
        }
    }

    static void setAns(int len, int p, int id) {
        // 光速幂
        // 构建smlPower和bigPower
        int blockLen = (int) sqrt(len);
        int blockNum = (len + blockLen - 1) / blockLen;
        smlPower[0] = 1;
        for (int i = 1; i <= blockLen; i++) {
            smlPower[i] = (smlPower[i - 1] << 1) % p;
        }
        bigPower[0] = 1;
        for (int i = 1; i <= blockNum; i++) {
            bigPower[i] = (bigPower[i - 1] * smlPower[blockLen]) % p;
        }
        // t次桶的贡献 = [2的len次方 - 2的(len-t)次方] * sum[t]
        long long res = 0, p1, p2, tmp;
        p1 = bigPower[len / blockLen] * smlPower[len % blockLen] % p;
        for (int t = head; t > 0; t = nxt[t]) {
            p2 = bigPower[(len - t) / blockLen] * smlPower[(len - t) % blockLen] % p;
            tmp = (p1 - p2) * sum[t] % p;
            res = ((res + tmp) % p + p) % p;
        }
        ans[id] = res;
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= m; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int jobp = query[i].p;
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
            setAns(jobr - jobl + 1, jobp, id);
        }
    }

    static void prepare() {
        int blen = (int) sqrt(n);
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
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
    };
};

#ifndef NO_MAIN
int main() {
    using C = Code06_NotForget1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::arr[i] = in.nextInt();
    }
    for (int i = 1; i <= C::m; i++) {
        C::query[i].l = in.nextInt();
        C::query[i].r = in.nextInt();
        C::query[i].p = in.nextInt();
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
