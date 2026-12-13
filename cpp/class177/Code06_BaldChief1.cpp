// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code06_BaldChief1
// 题目：秃子酋长 · 洛谷 P8078
//   arr 是 1..n 的一个排列（1~n 每个数正好出现 1 次），m 条查询 l r：
//   arr[l..r] 里所有数排序后，相邻两数在原序列中下标的差的绝对值之和。
//   1 <= n、m <= 5 * 10^5（本题卡常，java 版逻辑正确但无法 AC，
//   作者原话：想通过用 C++ 实现，即本集 Code06_BaldChief2）
// 题目链接：https://www.luogu.com.cn/problem/P8078
// 原文件  ：src/class177/Code06_BaldChief1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_BaldChief1.cpp -o Code06_BaldChief1
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           有序双向链表 last/next 维护「值域上相邻」，只删回滚莫队；
//           加数字的顺序正好是删数字顺序的逆序，所以回滚时不用重新算 sum 的增量。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 秃子酋长，java版
// 给定一个长度为n的数组arr，一共有m条查询，格式如下
// 查询 l r : 打印arr[l..r]范围上，如果所有数排序后，
//            相邻的数在原序列中的位置的差的绝对值之和
// 注意arr很特殊，1~n这些数字在arr中都只出现1次
// 1 <= n、m <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P8078

// 保留原 Java 类名
struct Code06_BaldChief1 {

    static const int MAXN = 500001;

    inline static int n, m;

    inline static int arr[MAXN];

    struct Query {
        int l, r, id;
    };

    inline static Query query[MAXN];

    inline static int pos[MAXN];

    inline static int blen, bnum;

    inline static int bi[MAXN];

    inline static int bl[MAXN];

    inline static int last[MAXN + 1];

    inline static int next_[MAXN + 1];

    inline static long long sum;

    inline static long long ans[MAXN];

    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        return a.r > b.r;
    }

    static void del(int num) {
        int less = last[num], more = next_[num];
        if (less != 0) {
            sum -= abs(pos[num] - pos[less]);
        }
        if (more != n + 1) {
            sum -= abs(pos[more] - pos[num]);
        }
        if (less != 0 && more != n + 1) {
            sum += abs(pos[more] - pos[less]);
        }
        next_[less] = more;
        last[more] = less;
    }

    // 加数字的顺序，就是删数字顺序的回滚，才能这么方便的更新
    static void add(int num) {
        next_[last[num]] = num;
        last[next_[num]] = num;
    }

    static void compute() {
        for (int v = 1; v <= n; v++) {
            last[v] = v - 1;
            next_[v] = v + 1;
        }
        next_[0] = 1;
        last[n + 1] = n;
        for (int v = 2; v <= n; v++) {
            sum += abs(pos[v] - pos[v - 1]);
        }
        int winl = 1, winr = n;
        for (int block = 1, qi = 1; block <= bnum && qi <= m; block++) {
            while (winl < bl[block]) {
                del(arr[winl++]);
            }
            long long beforeJob = sum;
            for (; qi <= m && bi[query[qi].l] == block; qi++) {
                int jobl = query[qi].l;
                int jobr = query[qi].r;
                int id = query[qi].id;
                while (winr > jobr) {
                    del(arr[winr--]);
                }
                long long backup = sum;
                while (winl < jobl) {
                    del(arr[winl++]);
                }
                ans[id] = sum;
                sum = backup;
                while (winl > bl[block]) {
                    add(arr[--winl]);
                }
            }
            while (winr < n) {
                add(arr[++winr]);
            }
            sum = beforeJob;
        }
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            pos[arr[i]] = i;
        }
        blen = (int) sqrt(n);
        bnum = (n + blen - 1) / blen;
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= bnum; i++) {
            bl[i] = (i - 1) * blen + 1;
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
    using C = Code06_BaldChief1;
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
