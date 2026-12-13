// ============================================================
// 第 154 集【挺难】左偏树的原理、代码、相关题目
// 派遣
// 一共有n个忍者，每个忍者有上级编号、工资、能力，三个属性
// 输入保证，任何忍者的上级编号 < 这名忍者的编号，1号忍者是整棵忍者树的头
// 你一共有m的预算，可以在忍者树上随意选一棵子树，然后在这棵子树上挑选忍者
// 你选择某棵子树之后，不一定要选子树头的忍者，只要不超过m的预算，可以随意选择子树上的忍者
// 最终收益 = 雇佣人数 * 子树头忍者的能力，返回能取得的最大收益是多少
// 1 <= n <= 10^5           1 <= m <= 10^9
// 1 <= 每个忍者工资 <= m     1 <= 每个忍者领导力 <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P1552
// 原文件  ：src/class154/Code04_Dispatch1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_Dispatch1.cpp -o Code04_Dispatch1
// 提交洛谷时请把结构体名 Code04_Dispatch1 改成 Main
// 说明    ：init 角色由原 Java 的 prepare() 承担。注意原 Java 是先读入
//           所有忍者的 cost，再调用 prepare()（prepare 里要用到 cost[i]），
//           顺序不能提前。Java 的 long 全部换成 long long。
// ============================================================
#include <algorithm>
#include <iostream>

struct Code04_Dispatch1 {

    static const int MAXN = 100001;

    static inline int n = 0;
    static inline int m = 0;

    // 上级
    static inline int leader[MAXN];

    // 薪水
    static inline long long cost[MAXN];

    // 能力
    static inline long long ability[MAXN];

    // 左孩子
    static inline int left[MAXN];

    // 右孩子
    static inline int right[MAXN];

    // 距离
    static inline int dist[MAXN];

    // 寻找堆顶需要
    static inline int father[MAXN];

    // 堆的大小
    static inline int size[MAXN];

    // 堆的费用和
    static inline long long sum[MAXN];

    static void prepare() {
        dist[0] = -1;
        for (int i = 1; i <= n; i++) {
            left[i] = right[i] = dist[i] = 0;
            size[i] = 1;
            sum[i] = cost[i];
            father[i] = i;
        }
    }

    static int find(int i) {
        father[i] = father[i] == i ? i : find(father[i]);
        return father[i];
    }

    static int merge(int i, int j) {
        if (i == 0 || j == 0) {
            return i + j;
        }
        int tmp;
        // 维护大根堆
        if (cost[i] < cost[j]) {
            tmp = i;
            i = j;
            j = tmp;
        }
        right[i] = merge(right[i], j);
        if (dist[left[i]] < dist[right[i]]) {
            tmp = left[i];
            left[i] = right[i];
            right[i] = tmp;
        }
        dist[i] = dist[right[i]] + 1;
        father[left[i]] = father[right[i]] = i;
        return i;
    }

    static int pop(int i) {
        father[left[i]] = left[i];
        father[right[i]] = right[i];
        father[i] = merge(left[i], right[i]);
        left[i] = right[i] = dist[i] = 0;
        return father[i];
    }

    static long long compute() {
        long long ans = 0;
        int p, psize, h, hsize;
        long long hsum, psum;
        for (int i = n; i >= 1; i--) {
            h = find(i);
            hsize = size[h];
            hsum = sum[h];
            while (hsum > m) {
                pop(h);
                hsize--;
                hsum -= cost[h];
                h = find(i);
            }
            ans = std::max(ans, (long long)hsize * ability[i]);
            if (i > 1) {
                p = find(leader[i]);
                psize = size[p];
                psum = sum[p];
                father[p] = father[h] = merge(p, h);
                size[father[p]] = psize + hsize;
                sum[father[p]] = psum + hsum;
            }
        }
        return ans;
    }

    // 原 Java main 的逻辑
    static void solve() {
        std::cin >> n >> m;
        for (int i = 1; i <= n; i++) {
            std::cin >> leader[i] >> cost[i] >> ability[i];
        }
        prepare();
        std::cout << compute() << "\n";
    }
};

#ifndef NO_MAIN
int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    Code04_Dispatch1::solve();
    return 0;
}
#endif