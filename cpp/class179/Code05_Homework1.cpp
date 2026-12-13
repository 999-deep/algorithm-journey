// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code05_Homework1
// 题目：作业（区间内值域 [a,b] 的个数与种数）· 洛谷 P4396
//   给定长度 n 的数组 arr，m 条查询 l r a b：
//   答案1 = arr[l..r] 上数值在 [a,b] 的数字个数（计重数）
//   答案2 = arr[l..r] 上数值在 [a,b] 的数字种数（不同值个数）
//   1 <= 所有数据 <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P4396
// 原文件  ：src/class179/Code05_Homework1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Homework1.cpp -o Code05_Homework1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           莫队维护词频，答案查询在「值域分块」上做：整块用块内计数，零散暴力扫。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 作业，java版
// 给定一个长度为n的数组arr，接下来有m条查询，格式如下
// 查询 l r a b : 打印arr[l..r]范围上的两个答案
//                答案1，数值范围在[a, b]的数字个数
//                答案2，数值范围在[a, b]的数字种数
// 1 <= 所有数据 <= 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P4396

// 保留原 Java 类名
struct Code05_Homework1 {

    static const int MAXN = 100001;

    static const int MAXV = 100000;

    static const int MAXB = 401;

    inline static int n, m;

    inline static int arr[MAXN];

    // 查询任务，l、r、a、b、id
    struct Query {
        int l, r, a, b, id;
    };

    inline static Query query[MAXN];

    // 值域分块：bi[x] = x 所在的值域块号
    inline static int bi[MAXN];

    inline static int bl[MAXB];

    inline static int br[MAXB];

    // numCnt[x] = x 这个数在窗口里出现了几次
    // blockCnt[b] = 第 b 块里的数字出现次数之和
    // blockKind[b] = 第 b 块里出现过的数字种数
    inline static int numCnt[MAXN];

    inline static int blockCnt[MAXB];

    inline static int blockKind[MAXB];

    inline static int ans1[MAXN];

    inline static int ans2[MAXN];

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

    static void add(int x) {
        numCnt[x]++;
        blockCnt[bi[x]]++;
        if (numCnt[x] == 1) {
            blockKind[bi[x]]++;
        }
    }

    static void del(int x) {
        numCnt[x]--;
        blockCnt[bi[x]]--;
        if (numCnt[x] == 0) {
            blockKind[bi[x]]--;
        }
    }

    static void setAns(int a, int b, int id) {
        if (bi[a] == bi[b]) {
            // [a, b] 在同一块，直接暴力扫
            for (int i = a; i <= b; i++) {
                if (numCnt[i] > 0) {
                    ans1[id] += numCnt[i];
                    ans2[id]++;
                }
            }
        } else {
            // 左边的零散部分
            for (int i = a; i <= br[bi[a]]; i++) {
                if (numCnt[i] > 0) {
                    ans1[id] += numCnt[i];
                    ans2[id]++;
                }
            }
            // 右边的零散部分
            for (int i = bl[bi[b]]; i <= b; i++) {
                if (numCnt[i] > 0) {
                    ans1[id] += numCnt[i];
                    ans2[id]++;
                }
            }
            // 中间的整块
            for (int i = bi[a] + 1; i <= bi[b] - 1; i++) {
                ans1[id] += blockCnt[i];
                ans2[id] += blockKind[i];
            }
        }
    }

    static void compute() {
        int winl = 1, winr = 0;
        for (int i = 1; i <= m; i++) {
            int jobl = query[i].l;
            int jobr = query[i].r;
            int joba = query[i].a;
            int jobb = query[i].b;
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
            setAns(joba, jobb, id);
        }
    }

    static void prepare() {
        int blen = (int) sqrt(MAXV);
        int bnum = (MAXV + blen - 1) / blen;
        for (int i = 1; i <= MAXV; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= bnum; i++) {
            bl[i] = (i - 1) * blen + 1;
            br[i] = min(i * blen, MAXV);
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
    using C = Code05_Homework1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::arr[i] = in.nextInt();
    }
    for (int i = 1; i <= C::m; i++) {
        C::query[i].l = in.nextInt();
        C::query[i].r = in.nextInt();
        C::query[i].a = in.nextInt();
        C::query[i].b = in.nextInt();
        C::query[i].id = i;
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        printf("%d %d\n", C::ans1[i], C::ans2[i]);
    }
    return 0;
}
#endif
