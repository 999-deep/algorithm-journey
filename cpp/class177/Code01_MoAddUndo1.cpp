// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code01_MoAddUndo1
// 题目：只增回滚莫队入门题（区间最大重要度）· 洛谷 AT_joisc2014_c
//   若一段范围上数字 x 出现 c 次，定义重要度 x * c；每次查询 l r，
//   打印 arr[l..r] 上所有数字重要度的最大值。
//   1 <= n、m <= 10^5，1 <= arr[i] <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/AT_joisc2014_c
//           https://atcoder.jp/contests/joisc2014/tasks/joisc2014_c
// 原文件  ：src/class177/Code01_MoAddUndo1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_MoAddUndo1.cpp -o Code01_MoAddUndo1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           Java 的 int[][] query 在 C++ 里不能直接 sort（int[3] 不可赋值），
//           按作者 C++ 版改成 struct Query { l, r, id }，其余逻辑逐行一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 只增回滚莫队入门题
// 给定一个长度为n的数组arr，下面定义重要度的概念
// 如果一段范围上，数字x出现c次，那么这个数字的重要度为x * c
// 范围上的最大重要度，就是该范围上，每种数字的重要度，取最大值
// 一共有m条查询，格式 l r : 打印arr[l..r]范围上的最大重要度
// 1 <= n、m <= 10^5
// 1 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/AT_joisc2014_c
// 测试链接 : https://atcoder.jp/contests/joisc2014/tasks/joisc2014_c

// 保留原 Java 类名
struct Code01_MoAddUndo1 {

    static const int MAXN = 100001;

    static const int MAXB = 401;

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

    // 词频表
    inline static int cnt[MAXN];

    // 当前窗口的最大重要度
    inline static long long curAns = 0;

    // 收集所有答案
    inline static long long ans[MAXN];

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

    // 暴力遍历arr[l..r]得到答案
    static long long force(int l, int r) {
        long long ret = 0;
        for (int i = l; i <= r; i++) {
            cnt[arr[i]]++;
        }
        for (int i = l; i <= r; i++) {
            ret = max(ret, 1LL * cnt[arr[i]] * sorted[arr[i]]);
        }
        for (int i = l; i <= r; i++) {
            cnt[arr[i]]--;
        }
        return ret;
    }

    // 窗口增加num，词频和答案都更新
    static void add(int num) {
        cnt[num]++;
        curAns = max(curAns, 1LL * cnt[num] * sorted[num]);
    }

    // 窗口减少num，词频更新、答案不更新
    static void del(int num) {
        cnt[num]--;
    }

    static void compute() {
        for (int block = 1, qi = 1; block <= bnum && qi <= m; block++) {
            curAns = 0;
            fill(cnt + 1, cnt + cntv + 1, 0);
            int winl = br[block] + 1, winr = br[block];
            for (; qi <= m && bi[query[qi].l] == block; qi++) {
                int jobl = query[qi].l;
                int jobr = query[qi].r;
                int id = query[qi].id;
                if (jobr <= br[block]) {
                    ans[id] = force(jobl, jobr);
                } else {
                    while (winr < jobr) {
                        add(arr[++winr]);
                    }
                    long long backup = curAns;
                    while (winl > jobl) {
                        add(arr[--winl]);
                    }
                    ans[id] = curAns;
                    curAns = backup;
                    while (winl <= br[block]) {
                        del(arr[winl++]);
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
    using C = Code01_MoAddUndo1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::arr[i] = in.nextInt();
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
