// ============================================================
// 第 137 集【扩展】线性基-下  ·  Code01_BuyEquipment
// 题目：装备购买（洛谷 P3265）
//   每个物品是 m 维向量，价格给出；买最多个线性无关的物品，同数量下花费最少
// 题目链接：https://www.luogu.com.cn/problem/P3265
// 原文件  ：src/class137/Code01_BuyEquipment.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_BuyEquipment.cpp -o Code01
// 提交时把结构体名改成 Main
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 原 java 注释逐条保留：
// 装备购买
// 一共有n个物品，每个物品都有m个属性值
// 下面定义什么是不必要的物品：如果已经选择了k个物品，此时又有一件当前物品
// 如果给已经选择的物品分配一组相乘的系数，并把属性值相加，就能得到当前物品
// 那么就说当前物品是不必要的，比如下面的例子
// a = { 4, 6, 2 }, b = { 2, 8, 4 }, c = { 6, 19, 9 }
// a * 0.5 + b * 2 = c，那么c物品是不必要的
// 每个物品都有价格，现在希望尽量多的购买物品，但不能出现不必要的物品
// 返回最多能买几件物品和最少的花费
// 1 <= n、m <= 500
// 0 <= 属性值 <= 1000
// 测试链接 : https://www.luogu.com.cn/problem/P3265
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// 保留原 Java 类名
struct Code01_BuyEquipment {

    static const int MAXN = 502;

    static const int MAXM = 502;

    static constexpr double sml = 1e-5;

    // 第 i 行：前 m 列是属性值，第 m+1 列是价格
    inline static double mat[MAXN][MAXM];

    // 原 java 用 Arrays.sort 直接交换整行，行号 i 就是排序后的位置。
    // C++ 里 double[502] 不是一个能 sort 的对象，这里用「行指针」达到同样效果：
    // row[i] 指向排序后第 i 行，之后所有 mat[i][k] 的访问都写成 row[i][k]。
    inline static double* row[MAXN];

    // 记录的是物品编号
    inline static int basis[MAXN];

    inline static int n, m;

    inline static int cnt, cost;

    static void compute() {
        cnt = cost = 0;
        for (int i = 1; i <= n; i++) {
            row[i] = mat[i];
        }
        // 原 java: Arrays.sort(mat, 1, n + 1, (a, b) -> a[m + 1] <= b[m + 1] ? -1 : 1);
        // 原写法在价格相等时两个方向分别返回 -1 和 1，违反严格弱序。
        // C++ 的 std::sort 要求严格弱序（相等必须返回 false），否则是未定义行为，
        // 所以这里改成严格小于；排序结果对贪心没有影响，只是同价物品的先后顺序。
        sort(row + 1, row + n + 1, [](double* a, double* b) {
            return a[m + 1] < b[m + 1];
        });
        for (int i = 1; i <= n; i++) {
            if (insert(i)) {
                cnt++;
                cost += (int) row[i][m + 1];
            }
        }
    }

    static bool insert(int i) {
        for (int j = 1; j <= m; j++) {
            if (fabs(row[i][j]) >= sml) {
                if (basis[j] == 0) {
                    basis[j] = i;
                    return true;
                }
                double rate = row[i][j] / row[basis[j]][j];
                for (int k = j; k <= m; k++) {
                    row[i][k] -= rate * row[basis[j]][k];
                }
            }
        }
        return false;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> Code01_BuyEquipment::n >> Code01_BuyEquipment::m;
    for (int i = 1; i <= Code01_BuyEquipment::n; i++) {
        for (int j = 1; j <= Code01_BuyEquipment::m; j++) {
            cin >> Code01_BuyEquipment::mat[i][j];
        }
    }
    for (int i = 1; i <= Code01_BuyEquipment::n; i++) {
        cin >> Code01_BuyEquipment::mat[i][Code01_BuyEquipment::m + 1];
    }
    Code01_BuyEquipment::compute();
    cout << Code01_BuyEquipment::cnt << " " << Code01_BuyEquipment::cost << "\n";
    return 0;
}
#endif