// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code06_BaldChief2
// 题目：秃子酋长（作者提供的 C++ 版本，本题用它才能卡过）
//   原 java 文件里是一整段被注释掉的 C++ 代码，这里还原成可编译的 .cpp。
//   逻辑与 Code06_BaldChief1 完全一样，输入输出用 cin / cout。
//   作者原版数组名是 lst / nxt；本仓库统一用 last / next_，
//   因为 C++ 的 <bits/stdc++.h> 里已经有 std::next，叫 next 会和它重名。
//   1 <= n、m <= 5 * 10^5
// 题目链接：https://www.luogu.com.cn/problem/P8078
// 原文件  ：src/class177/Code06_BaldChief2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_BaldChief2.cpp -o Code06_BaldChief2
// 说明    ：ACM 模式，提交时把类名改成 Main。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 秃子酋长，C++版
// 给定一个长度为n的数组arr，一共有m条查询，格式如下
// 查询 l r : 打印arr[l..r]范围上，如果所有数排序后，
//            相邻的数在原序列中的位置的差的绝对值之和
// 注意arr很特殊，1~n这些数字在arr中都只出现1次
// 1 <= n、m <= 5 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P8078

struct Code06_BaldChief2 {

    struct Query {
        int l, r, id;
    };

    static const int MAXN = 500001;

    inline static int n, m;

    inline static int arr[MAXN];

    inline static Query query[MAXN];

    inline static int pos[MAXN];

    inline static int blen, bnum;

    inline static int bi[MAXN];

    inline static int bl[MAXN];

    inline static int last[MAXN + 1];

    inline static int next_[MAXN + 1];

    inline static long long sum;

    inline static long long ans[MAXN];

    static bool QueryCmp(Query& a, Query& b) {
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

    static void add(int num) {
        next_[last[num]] = num;
        last[next_[num]] = num;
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
        sort(query + 1, query + 1 + m, QueryCmp);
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
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code06_BaldChief2;
    cin >> C::n >> C::m;
    for (int i = 1; i <= C::n; i++) {
        cin >> C::arr[i];
    }
    for (int i = 1; i <= C::m; i++) {
        cin >> C::query[i].l >> C::query[i].r;
        C::query[i].id = i;
    }
    C::prepare();
    C::compute();
    for (int i = 1; i <= C::m; i++) {
        cout << C::ans[i] << '\n';
    }
    return 0;
}
#endif
