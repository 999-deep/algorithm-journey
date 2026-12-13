// ============================================================
// 第 136 集【扩展】线性基-上  ·  Code03_Elements
// 题目：元素（洛谷 P4570）
//   n 个矿石，每个有状态（状压成整数）和魔力；一个组合合法当且仅当
//   组合内不存在异或和为 0 的非空子集；求合法组合的最大魔力和
// 题目链接：https://www.luogu.com.cn/problem/P4570
// 原文件  ：src/class136/Code03_Elements.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_Elements.cpp -o Code03
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 元素
// 给定n个魔法矿石，每个矿石有状态和魔力，都是整数
// 若干矿石组成的组合能否有效，根据状态异或的结果来决定
// 如果一个矿石组合内部会产生异或和为0的子集，那么这个组合无效
// 返回有效的矿石组合中，最大的魔力和是多少
// 1 <= n <= 1000
// 1 <= 状态 <= 10^18
// 1 <= 魔力 <= 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P4570
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code03_Elements {

    static const int MAXN = 1001;

    static const int BIT = 60;

    inline static long long arr[MAXN][2];

    inline static long long basis[BIT + 1];

    inline static int order[MAXN];

    inline static int n;

    // 原 java 是用 Arrays.sort 直接排 arr 本身；
    // 这里改成排下标，行为等价，且不破坏 arr 的原始下标含义（方便对拍）。
    //
    // 原版比较器 (a, b) -> a[1] >= b[1] ? -1 : 1 有 bug：
    // 两个魔力相等时，正反两个方向都返回 -1，不满足严格弱序。
    // Java 对长度 > 32 的数组会抛 "Comparison method violates its general contract!"，
    // C++ 的 std::sort 遇到这种比较器则是未定义行为（可能越界、可能乱序）。
    // 这里改成：魔力降序，魔力相同按状态升序 —— 严格弱序，贪心结果不变
    // （同样是按魔力从大到小做拟阵贪心，并列顺序不影响总和）。
    static bool cmpIdx(int x, int y) {
        if (arr[x][1] != arr[y][1]) {
            return arr[x][1] > arr[y][1];
        }
        return arr[x][0] < arr[y][0];
    }

    // 普通消元
    // 计算得到最大线性基的最少花费
    static long long compute() {
        long long ans = 0;
        for (int i = 1; i <= n; i++) {
            order[i] = i;
        }
        sort(order + 1, order + n + 1, cmpIdx);
        for (int i = 1; i <= n; i++) {
            int id = order[i];
            if (insert(arr[id][0])) {
                ans += arr[id][1];
            }
        }
        return ans;
    }

    // 线性基里插入num，如果线性基增加了返回true，否则返回false
    static bool insert(long long num) {
        for (int i = BIT; i >= 0; i--) {
            if ((num >> i) == 1) {
                if (basis[i] == 0) {
                    basis[i] = num;
                    return true;
                }
                num ^= basis[i];
            }
        }
        return false;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // 题目会读取10^18范围内的long类型数字
    // 用StreamTokenizer可能无法正确读取，因为先变成double再转成long
    // 这里用Kattio类，具体看讲解019的代码中，Code05_Kattio文件
    // 有详细的说明
    //
    // C++ 的 cin >> long long 是精确整型读入，没有 Java StreamTokenizer
    // 的 double 精度问题，所以直接 cin 即可，输入格式与原 main 一致。
    using T = Code03_Elements;
    cin >> T::n;
    for (int i = 1; i <= T::n; i++) {
        cin >> T::arr[i][0] >> T::arr[i][1];
    }
    cout << T::compute() << "\n";
    return 0;
}
#endif