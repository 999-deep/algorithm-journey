// ============================================================
// 第 181 集 线段树的合并与分裂-上 · Code02_NeverLand1
// 题目：永无乡（并查集 + 权值线段树合并 + 第 k 小）· 洛谷 P3224
//   一共有 n 个岛，每个岛分配到一个不同的数字，数字范围 1~n
//   给定初始的 m 座桥梁，若干点会连通起来，接下来有 q 条操作：
//     B x y : x 号岛和 y 号岛之间新修建了一座桥
//     Q x k : x 号岛所在连通区里，打印第 k 小的数字来自几号岛，不存在打印 -1
//   1 <= n、m <= 10^5
// 题目链接：https://www.luogu.com.cn/problem/P3224
// 原文件  ：src/class181/Code02_NeverLand1.java（java 版，带 FastReader）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_NeverLand1.cpp -o Code02_NeverLand1
// 说明    ：ACM 模式，提交时把类名改成 Main。Java 的 union 是 C++ 关键字，成员函数
//           改名 Union（作者 C++ 版同样改法），其余逐行一致。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 永无乡
// 每个岛一棵权值线段树（树里只放自己那个数字），建桥时把两个连通块的树合并，
// 查第 k 小时在线段树上往左/右走，叶子结点对应的值经 pos[] 反查岛号。
struct Code02_NeverLand1 {

    static const int MAXN = 100001;

    static const int MAXT = MAXN * 40;

    inline static int n, m, q;

    // pos[v] = i，表示数字 v 属于第 i 号岛
    inline static int pos[MAXN];
    // 并查集
    inline static int father[MAXN];

    // 权值线段树
    inline static int root[MAXN];
    inline static int ls[MAXT];
    inline static int rs[MAXT];
    inline static int siz[MAXT];
    inline static int cntt;

    static void up(int i) {
        siz[i] = siz[ls[i]] + siz[rs[i]];
    }

    static int add(int jobi, int l, int r, int i) {
        int rt = i;
        if (rt == 0) {
            rt = ++cntt;
        }
        if (l == r) {
            siz[rt]++;
        } else {
            int mid = (l + r) >> 1;
            if (jobi <= mid) {
                ls[rt] = add(jobi, l, mid, ls[rt]);
            } else {
                rs[rt] = add(jobi, mid + 1, r, rs[rt]);
            }
            up(rt);
        }
        return rt;
    }

    static int merge(int l, int r, int t1, int t2) {
        if (t1 == 0 || t2 == 0) {
            return t1 + t2;
        }
        if (l == r) {
            siz[t1] += siz[t2];
        } else {
            int mid = (l + r) >> 1;
            ls[t1] = merge(l, mid, ls[t1], ls[t2]);
            rs[t1] = merge(mid + 1, r, rs[t1], rs[t2]);
            up(t1);
        }
        return t1;
    }

    // 第 k 小对应的数字属于几号岛
    static int query(int jobk, int l, int r, int i) {
        if (i == 0 || jobk > siz[i]) {
            return -1;
        }
        if (l == r) {
            return pos[l];
        }
        int mid = (l + r) >> 1;
        if (siz[ls[i]] >= jobk) {
            return query(jobk, l, mid, ls[i]);
        } else {
            return query(jobk - siz[ls[i]], mid + 1, r, rs[i]);
        }
    }

    static int find(int i) {
        if (i != father[i]) {
            father[i] = find(father[i]);
        }
        return father[i];
    }

    static void Union(int x, int y) {
        int xfa = find(x);
        int yfa = find(y);
        if (xfa != yfa) {
            father[xfa] = yfa;
            root[yfa] = merge(1, n, root[yfa], root[xfa]);
        }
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

        // 读一个非空白字符，读不到返回 0（对应 java 的 nextChar）
        char nextChar() {
            int c;
            do {
                c = readByte();
                if (c == -1) {
                    return 0;
                }
            } while (c <= ' ');
            char ans = 0;
            while (c > ' ') {
                ans = (char) c;
                c = readByte();
            }
            return ans;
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
    using C = Code02_NeverLand1;
    C::FastReader in;
    C::n = in.nextInt();
    C::m = in.nextInt();
    int num;
    for (int i = 1; i <= C::n; i++) {
        num = in.nextInt();
        C::pos[num] = i;
        C::father[i] = i;
        C::root[i] = C::add(num, 1, C::n, C::root[i]);
    }
    for (int i = 1, x, y; i <= C::m; i++) {
        x = in.nextInt();
        y = in.nextInt();
        C::Union(x, y);
    }
    C::q = in.nextInt();
    char op;
    int x, y, k;
    for (int i = 1; i <= C::q; i++) {
        op = in.nextChar();
        if (op == 'B') {
            x = in.nextInt();
            y = in.nextInt();
            C::Union(x, y);
        } else {
            x = in.nextInt();
            k = in.nextInt();
            printf("%d\n", C::query(k, 1, C::n, C::root[C::find(x)]));
        }
    }
    return 0;
}
#endif
