// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code02_SimpleQuery1
// 题目：一个简单的询问（两条前缀区间的同值计数乘积和）· 洛谷 P5268
//   给定长度为 n 的数组 arr（1-based），get(l,r,x) = arr[l..r] 里 x 的出现次数。
//   q 条查询 l1 r1 l2 r2：对每种 x 求 get(l1,r1,x) * get(l2,r2,x)，全部累加后打印。
//   1 <= n、q <= 5 * 10^4，1 <= arr[i] <= n
// 题目链接：https://www.luogu.com.cn/problem/P5268
// 原文件  ：src/class179/Code02_SimpleQuery1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_SimpleQuery1.cpp -o Code02_SimpleQuery1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           一条查询拆成 4 个「两个前缀」的任务，容斥符号记在 op 里。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 简单的询问，java版
// 给定一个长度为n的数组arr，下标从1到n
// 函数get(l, r, x) = arr[l..r]范围上，数组x出现的次数
// 接下来有q条查询，格式如下
// 查询 l1 r1 l2 r2 : 每种x都算，打印 get(l1, r1, x) * get(l2, r2, x) 的累加和
// 1 <= n、q <= 5 * 10^4
// 1 <= arr[i] <= n
// 测试链接 : https://www.luogu.com.cn/problem/P5268

// 保留原 Java 类名
struct Code02_SimpleQuery1 {

    static const int MAXN = 50001;

    inline static int n, q, cntq;

    inline static int arr[MAXN];

    // 查询任务：两个前缀大小 siz1、siz2，容斥符号 op，原查询编号 id
    struct Query {
        int siz1, siz2, op, id;
    };

    inline static Query query[MAXN << 2];

    inline static int bi[MAXN];

    // cnt1 : arr[1..siz1] 范围内每种数字出现的次数
    // cnt2 : arr[1..siz2] 范围内每种数字出现的次数
    inline static int cnt1[MAXN];
    inline static int cnt2[MAXN];

    inline static long long curAns = 0;

    inline static long long ans[MAXN];

    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.siz1] != bi[b.siz1]) {
            return bi[a.siz1] < bi[b.siz1];
        }
        if (bi[a.siz1] & 1) {
            return a.siz2 < b.siz2;
        } else {
            return a.siz2 > b.siz2;
        }
    }

    static void addQuery(int siz1, int siz2, int op, int id) {
        query[++cntq].siz1 = siz1;
        query[cntq].siz2 = siz2;
        query[cntq].op = op;
        query[cntq].id = id;
    }

    // win1 和 win2 不代表一段区间，而是代表两个独立区域各自去覆盖 arr
    // win1 = 0，win2 = 0，表示两个覆盖区域一开始都没有数字
    // job1 和 job2 也不代表区间，而是代表两个区域各自要覆盖多大
    static void compute() {
        int win1 = 0, win2 = 0;
        for (int i = 1; i <= cntq; i++) {
            int job1 = query[i].siz1;
            int job2 = query[i].siz2;
            int op = query[i].op;
            int id = query[i].id;
            while (win1 < job1) {
                win1++;
                cnt1[arr[win1]]++;
                curAns += cnt2[arr[win1]];
            }
            while (win1 > job1) {
                cnt1[arr[win1]]--;
                curAns -= cnt2[arr[win1]];
                win1--;
            }
            while (win2 < job2) {
                win2++;
                cnt2[arr[win2]]++;
                curAns += cnt1[arr[win2]];
            }
            while (win2 > job2) {
                cnt2[arr[win2]]--;
                curAns -= cnt1[arr[win2]];
                win2--;
            }
            ans[id] += curAns * op;
        }
    }

    static void prepare() {
        int blen = (int) sqrt(n);
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= cntq; i++) {
            if (query[i].siz1 > query[i].siz2) {
                swap(query[i].siz1, query[i].siz2);
            }
        }
        sort(query + 1, query + cntq + 1, QueryCmp);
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
    using C = Code02_SimpleQuery1;
    C::FastReader in;
    C::n = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::arr[i] = in.nextInt();
    }
    C::q = in.nextInt();
    for (int i = 1; i <= C::q; i++) {
        int l1 = in.nextInt();
        int r1 = in.nextInt();
        int l2 = in.nextInt();
        int r2 = in.nextInt();
        C::addQuery(r1, r2, 1, i);
        C::addQuery(r1, l2 - 1, -1, i);
        C::addQuery(l1 - 1, r2, -1, i);
        C::addQuery(l1 - 1, l2 - 1, 1, i);
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::q; i++) {
        printf("%lld\n", C::ans[i]);
    }
    return 0;
}
#endif
