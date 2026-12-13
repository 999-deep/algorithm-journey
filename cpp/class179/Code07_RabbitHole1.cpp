// ============================================================
// 第 179 集 莫队专题4-莫队综合应用 · Code07_RabbitHole1
// 题目：掉进兔子洞（三个区间同时删数，剩余个数）· 洛谷 P4688
//   三个区间同时出现的数，一格一格一起删，直到无法再删，剩下数字的个数叫「剩余个数」。
//   给定长度 n 的数组 arr，m 条查询 l1 r1 l2 r2 l3 r3：打印剩余个数。
//   1 <= n、m <= 10^5，1 <= arr[i] <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P4688
// 原文件  ：src/class179/Code07_RabbitHole1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code07_RabbitHole1.cpp -o Code07_RabbitHole1
//           每个 BitSet 约 n/8 字节，3 万个约 375MB，用 new 分配在堆上
// 说明    ：ACM 模式，提交时把类名改成 Main。
//           离散化后，把「多重集」压成位图：值 x 出现 c 次就占 bit x..x+c-1。
//           三张位图取交集，交集的 1 个数就是「三个区间能一起删掉的数」。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 掉进兔子洞，java版
// 三个区间同时出现的数，一个一个删掉，直到无法再删，剩下数字的个数叫做 剩余个数
// A = [1 2 2 3 3 3]    B = [1 2 2 3 3 3]    C = [1 1 2 3 3]
// 删除的过程为，一起删掉一个1、一起删掉一个2、一起删掉2个3，然后状况为
// A = [2 3]    B = [2 3]    C = [1]    剩余个数为5
// 给定一个长度为n的数组arr，下来有m条查询，格式如下
// 查询 l1 r1 l2 r2 l3 r3 : 给定了三个区间，打印剩余个数
// 1 <= n、m <= 10^5
// 1 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P4688

// 保留原 Java 类名
struct Code07_RabbitHole1 {

    static const int MAXN = 100001;

    static const int MAXT = 30001;

    // 手写位图，对应 java 的 long[] 实现
    struct BitSet {
        int len;
        long long* status;

        BitSet(int siz) {
            len = (siz + 63) >> 6;
            status = new long long[len]();
        }

        void clear() {
            for (int i = 0; i < len; i++) {
                status[i] = 0;
            }
        }

        void copy(const BitSet& obj) {
            for (int i = 0; i < len; i++) {
                status[i] = obj.status[i];
            }
        }

        void andBits(const BitSet& obj) {
            for (int i = 0; i < len; i++) {
                status[i] &= obj.status[i];
            }
        }

        void setOne(int bit) {
            status[bit >> 6] |= 1LL << (bit & 63);
        }

        void setZero(int bit) {
            status[bit >> 6] &= ~(1LL << (bit & 63));
        }

        int getOnes() {
            int ret = 0;
            for (int i = 0; i < len; i++) {
                ret += __builtin_popcountll((unsigned long long) status[i]);
            }
            return ret;
        }
    };

    inline static int n, m;

    inline static int arr[MAXN];

    struct Query {
        int l, r, id;
    };

    inline static Query query[MAXT * 3];

    // 排序之后不去重
    // 得到每个数字的排名
    inline static int sorted[MAXN];

    inline static int bi[MAXN];

    // cnt[v] = c，表示窗口中数字v出现c次
    inline static int cnt[MAXN];

    // 当前窗口的位图
    inline static BitSet* curSet;

    // 问题从来没获得位图就拷贝，问题获得过位图就做&运算
    inline static bool hasSet[MAXT];

    // 每个问题的位图
    inline static BitSet* bitSet[MAXT];

    inline static int ans[MAXT];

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

    static int kth(int num) {
        int left = 1, right = n, mid, ret = -1;
        while (left <= right) {
            mid = (left + right) >> 1;
            if (sorted[mid] >= num) {
                ret = mid;
                right = mid - 1;
            } else {
                left = mid + 1;
            }
        }
        return ret;
    }

    // 加入一个排名 x：占用的 bit 从 x 开始往后长
    static void add(int x) {
        cnt[x]++;
        curSet->setOne(x + cnt[x] - 1);
    }

    static void del(int x) {
        cnt[x]--;
        curSet->setZero(x + cnt[x]);
    }

    static void compute(int q) {
        int winl = 1, winr = 0;
        for (int i = 1; i <= q; i++) {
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
            if (!hasSet[id]) {
                hasSet[id] = true;
                bitSet[id]->copy(*curSet);
            } else {
                bitSet[id]->andBits(*curSet);
            }
        }
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            sorted[i] = arr[i];
        }
        sort(sorted + 1, sorted + n + 1);
        for (int i = 1; i <= n; i++) {
            arr[i] = kth(arr[i]);
        }
        int blen = (int) sqrt(n);
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i < MAXT; i++) {
            bitSet[i] = new BitSet(n + 1);
        }
        curSet = new BitSet(n + 1);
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
    using C = Code07_RabbitHole1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    for (int i = 1; i <= C::n; i++) {
        C::arr[i] = in.nextInt();
    }
    C::prepare();
    // 一次处理 3 万个区间，也就是 MAXT - 1 个问题
    for (int t = C::MAXT - 1; C::m > 0; C::m -= t) {
        int k = min(C::m, t);
        for (int i = 1; i <= C::n; i++) {
            C::cnt[i] = 0;
        }
        for (int i = 1; i <= k; i++) {
            C::hasSet[i] = false;
            C::ans[i] = 0;
        }
        C::curSet->clear();
        int cntq = 0;
        for (int i = 1; i <= k; i++) {
            for (int j = 1; j <= 3; j++) {
                C::query[++cntq].l = in.nextInt();
                C::query[cntq].r = in.nextInt();
                C::query[cntq].id = i;
                C::ans[i] += C::query[cntq].r - C::query[cntq].l + 1;
            }
        }
        sort(C::query + 1, C::query + cntq + 1, C::QueryCmp);
        C::compute(cntq);
        for (int i = 1; i <= k; i++) {
            C::ans[i] -= C::bitSet[i]->getOnes() * 3;
        }
        for (int i = 1; i <= k; i++) {
            printf("%d\n", C::ans[i]);
        }
    }
    return 0;
}
#endif
