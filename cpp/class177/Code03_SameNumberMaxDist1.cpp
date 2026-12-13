// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code03_SameNumberMaxDist1
// 题目：相同数的最远距离 · 洛谷 P5906
//   给定长度 n 的数组，m 条查询 l r：arr[l..r] 上相同的数的最远间隔距离
//   （间隔距离 = 两个元素下标的绝对值之差），没有相同数输出 0。
//   1 <= n、m <= 2 * 10^5，1 <= arr[i] <= 2 * 10^9
// 题目链接：https://www.luogu.com.cn/problem/P5906
// 原文件  ：src/class177/Code03_SameNumberMaxDist1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_SameNumberMaxDist1.cpp -o Code03_SameNumberMaxDist1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           Java 的 int[][] query 不能直接 sort，按作者 C++ 版改成 struct Query。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 相同数的最远距离，java版
// 给定一个长度为n的数组arr，一共有m条查询，格式如下
// 查询 l r : 打印arr[l..r]范围上，相同的数的最远间隔距离
//            序列中两个元素的间隔距离指的是两个元素下标差的绝对值
// 1 <= n、m <= 2 * 10^5
// 1 <= arr[i] <= 2 * 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P5906

// 保留原 Java 类名
struct Code03_SameNumberMaxDist1 {

    static const int MAXN = 200001;

    static const int MAXB = 501;

    inline static int n, m;

    inline static int arr[MAXN];

    struct Query {
        int l, r, id;
    };

    inline static Query query[MAXN];

    inline static int sorted[MAXN];

    inline static int cntv;

    inline static int blen, bnum;

    inline static int bi[MAXN];

    inline static int br[MAXB];

    // first[x]表示只考虑窗口右扩阶段，数字x首次出现的位置
    inline static int first[MAXN];

    // mostRight[x]表示窗口中数字x最右出现的位置
    inline static int mostRight[MAXN];

    // 答案信息，相同的数的最远间隔距离
    inline static int maxDist;

    inline static int ans[MAXN];

    // 只增回滚莫队经典排序
    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        return a.r < b.r;
    }

    static int kth(int num) {
        int left = 1, right = cntv, mid, ret = 0;
        while (left <= right) {
            mid = (left + right) >> 1;
            if (sorted[mid] <= num) {
                ret = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return ret;
    }

    static int force(int l, int r) {
        int ret = 0;
        for (int i = l; i <= r; i++) {
            if (first[arr[i]] == 0) {
                first[arr[i]] = i;
            } else {
                ret = max(ret, i - first[arr[i]]);
            }
        }
        for (int i = l; i <= r; i++) {
            first[arr[i]] = 0;
        }
        return ret;
    }

    static void addRight(int idx) {
        int num = arr[idx];
        mostRight[num] = idx;
        if (first[num] == 0) {
            first[num] = idx;
        }
        maxDist = max(maxDist, idx - first[num]);
    }

    static void addLeft(int idx) {
        int num = arr[idx];
        if (mostRight[num] == 0) {
            mostRight[num] = idx;
        } else {
            maxDist = max(maxDist, mostRight[num] - idx);
        }
    }

    static void delLeft(int idx) {
        int num = arr[idx];
        if (mostRight[num] == idx) {
            mostRight[num] = 0;
        }
    }

    static void compute() {
        for (int block = 1, qi = 1; block <= bnum && qi <= m; block++) {
            maxDist = 0;
            fill(first + 1, first + cntv + 1, 0);
            fill(mostRight + 1, mostRight + cntv + 1, 0);
            int winl = br[block] + 1, winr = br[block];
            for (; qi <= m && bi[query[qi].l] == block; qi++) {
                int jobl = query[qi].l;
                int jobr = query[qi].r;
                int id = query[qi].id;
                if (jobr <= br[block]) {
                    ans[id] = force(jobl, jobr);
                } else {
                    while (winr < jobr) {
                        addRight(++winr);
                    }
                    int backup = maxDist;
                    while (winl > jobl) {
                        addLeft(--winl);
                    }
                    ans[id] = maxDist;
                    maxDist = backup;
                    while (winl <= br[block]) {
                        delLeft(winl++);
                    }
                }
            }
        }
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            sorted[i] = arr[i];
        }
        sort(sorted + 1, sorted + n + 1);
        cntv = 1;
        for (int i = 2; i <= n; i++) {
            if (sorted[cntv] != sorted[i]) {
                sorted[++cntv] = sorted[i];
            }
        }
        for (int i = 1; i <= n; i++) {
            arr[i] = kth(arr[i]);
        }
        blen = (int) sqrt(n);
        bnum = (n + blen - 1) / blen;
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= bnum; i++) {
            br[i] = min(i * blen, n);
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
    using C = Code03_SameNumberMaxDist1;
    C::FastReader in;
    C::n = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::arr[i] = in.nextInt();
    }
    C::m = in.nextInt();
    for (int i = 1; i <= C::m; i++) {
        C::query[i].l = in.nextInt();
        C::query[i].r = in.nextInt();
        C::query[i].id = i;
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        printf("%d\n", C::ans[i]);
    }
    return 0;
}
#endif
