// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 断罪者，删除任意编号节点（C++版）
// 给定t，w，k，表示一共有t个人，死亡方式都为w，地狱阈值都为k，w和k含义稍后解释
// 每个人都给定n和m，表示这人一生有n件错事，有m次领悟
// 这个人的n件错事，给定对应的n个罪恶值，然后给定m次领悟，领悟类型如下
// 2 a   : 第a件错事的罪恶值变成0
// 3 a b : 第a件错事所在的集合中，最大罪恶值的错事，罪恶值减少b
//         如果减少后罪恶值变成负数，认为这件错事的罪恶值变为0
//         如果集合中，两件错事都是最大的罪恶值，取编号较小的错事
// 4 a b : 第a件错事所在的集合与第b件错事所在的集合合并
// 一个错事集合的罪恶值 = 这个集合中的最大罪恶值，只取一个
// 一个人的罪恶值 = 这个人所有错事集合的罪恶值累加起来
// 然后根据死亡方式w，对每个人的罪恶值做最后调整，然后打印这个人的下场
// 如果w==1，不调整
// 如果w==2，人的罪恶值 -= 错事集合的罪恶值中的最大值
// 如果w==3，人的罪恶值 += 错事集合的罪恶值中的最大值
// 如果一个人的罪恶值 == 0，打印"Gensokyo 0"
// 如果一个人的罪恶值  > k，打印"Hell "，然后打印罪恶值
// 如果一个人的罪恶值 <= k，打印"Heaven "，然后打印罪恶值
// 一共有t个人，所以最终会有t次打印
// 1 <= t <= 30
// 1 <= n <= 2 * 10^6
// 错事罪恶值可能很大，输入保证每个人的罪恶值用long类型不溢出
// 测试链接 : https://www.luogu.com.cn/problem/P4971
// 原文件  ：src/class154/Code02_Convict2.java
//            （原文件是这道题的 C++ 版，整段 C++ 代码以注释形式写在 Java 文件里）
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_Convict2.cpp -o Code02_Convict2
// 提交洛谷时请把结构体名 Code02_Convict2 改成 Main
// 说明    ：C++版本和java版本逻辑完全一样；把原文件注释里的代码恢复成可编译实现，
//           只把 C 风格全局数组收进 struct。局部变量 max 改名 mx，
//           避免与 std::max 同名遮蔽。
// ============================================================
#include <algorithm>
#include <iostream>

// 保留原 Java 类名
struct Code02_Convict2 {

    static const int MAXN = 2000001;

    static inline int t = 0;
    static inline int w = 0;
    static inline int n = 0;
    static inline int m = 0;

    static inline long long k = 0;

    static inline long long num[MAXN];

    static inline int up[MAXN];

    static inline int ls[MAXN];

    static inline int rs[MAXN];

    static inline int dist[MAXN];

    static inline int fa[MAXN];

    static void prepare() {
        dist[0] = -1;
        for (int i = 1; i <= n; i++) {
            up[i] = ls[i] = rs[i] = dist[i] = 0;
            fa[i] = i;
        }
    }

    static int find(int i) {
        return fa[i] == i ? i : (fa[i] = find(fa[i]));
    }

    static int merge(int i, int j) {
        if (i == 0 || j == 0) {
            return i + j;
        }
        if (num[i] < num[j] || (num[i] == num[j] && i > j)) {
            std::swap(i, j);
        }
        rs[i] = merge(rs[i], j);
        up[rs[i]] = i;
        if (dist[ls[i]] < dist[rs[i]]) {
            std::swap(ls[i], rs[i]);
        }
        dist[i] = dist[rs[i]] + 1;
        fa[ls[i]] = fa[rs[i]] = i;
        return i;
    }

    static int remove(int i) {
        int h = find(i);
        fa[ls[i]] = ls[i];
        fa[rs[i]] = rs[i];
        int s = merge(ls[i], rs[i]);
        int f = up[i];
        fa[i] = s;
        up[s] = f;
        if (h != i) {
            fa[s] = h;
            if (ls[f] == i) {
                ls[f] = s;
            } else {
                rs[f] = s;
            }
            for (int d = dist[s]; dist[f] > d + 1; f = up[f], d++) {
                dist[f] = d + 1;
                if (dist[ls[f]] < dist[rs[f]]) {
                    std::swap(ls[f], rs[f]);
                }
            }
        }
        up[i] = ls[i] = rs[i] = dist[i] = 0;
        return fa[s];
    }

    static void reduce(int i, long long v) {
        int h = remove(i);
        num[i] = std::max(num[i] - v, 0LL);
        fa[h] = fa[i] = merge(h, i);
    }

    static long long compute() {
        long long ans = 0;
        // 原 Java 的局部变量名是 max，改成 mx 避免遮蔽 std::max
        long long mx = 0;
        for (int i = 1; i <= n; i++) {
            if (fa[i] == i) {
                ans += num[i];
                if (num[i] > mx) {
                    mx = num[i];
                }
            }
        }
        if (w == 2) {
            ans -= mx;
        } else if (w == 3) {
            ans += mx;
        }
        return ans;
    }

    // 原 Java main 的逻辑
    static void solve() {
        std::cin >> t >> w >> k;
        for (int i = 1; i <= t; i++) {
            std::cin >> n >> m;
            prepare();
            for (int j = 1; j <= n; j++) {
                std::cin >> num[j];
            }
            for (int j = 1; j <= m; j++) {
                int op, a;
                std::cin >> op >> a;
                if (op == 2) {
                    reduce(a, num[a]);
                } else if (op == 3) {
                    int b;
                    std::cin >> b;
                    reduce(find(a), b);
                } else {
                    int b;
                    std::cin >> b;
                    int l = find(a);
                    int r = find(b);
                    if (l != r) {
                        merge(l, r);
                    }
                }
            }
            long long ans = compute();
            if (ans == 0) {
                std::cout << "Gensokyo " << ans << "\n";
            } else if (ans > k) {
                std::cout << "Hell " << ans << "\n";
            } else {
                std::cout << "Heaven " << ans << "\n";
            }
        }
    }
};

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Code02_Convict2::solve();
    return 0;
}
#endif