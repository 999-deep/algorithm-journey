// ============================================================
// 第 053 集【必备】单调栈-下  ·  Code04_CountSubmatricesWithAllOnes
// 题目：统计全 1 子矩形的数量（Count Submatrices With All Ones）
//   给定 m * n 的 0/1 矩阵，返回元素全为 1 的子矩形个数。
// 题目链接：https://leetcode.cn/problems/count-submatrices-with-all-ones/
// 原文件  ：src/class053/Code04_CountSubmatricesWithAllOnes.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_CountSubmatricesWithAllOnes.cpp -o Code04
// 提交 LeetCode 时把结构体名改成 Solution。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_CountSubmatricesWithAllOnes {

    static const int MAXM = 151;

    inline static int height[MAXM];
    inline static int stack[MAXM];
    inline static int r = 0;

    static int numSubmat(vector<vector<int>>& mat) {
        int n = (int)mat.size();
        if (n == 0 || mat[0].empty()) return 0;
        int m = (int)mat[0].size();
        int ans = 0;
        fill(height, height + m, 0);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                height[j] = mat[i][j] == 0 ? 0 : height[j] + 1;
            }
            ans += countFromBottom(m);
        }
        return ans;
    }

    // 比如
    //              1
    //              1
    //              1         1
    //    1         1         1
    //    1         1         1
    //    1         1         1
    //
    //    3  ....   6   ....  8
    //   left      cur        i
    // 如上图，假设6位置从栈中弹出，6位置的高度为6(上面6个1)
    // 6位置的左边、离6位置最近、且小于高度6的是3位置(left)，3位置的高度是3
    // 6位置的右边、离6位置最近、且小于高度6的是8位置(i)，8位置的高度是4
    // 此时我们求什么？
    // 1) 求在4~7范围上必须以高度6作为高的矩形有几个？
    // 2) 求在4~7范围上必须以高度5作为高的矩形有几个？
    // 也就是说，<=4的高度一律不求，>6的高度一律不求！
    // 其他位置也会从栈里弹出，等其他位置弹出的时候去求！
    // 那么在4~7范围上必须以高度6作为高的矩形有几个？如下：
    // 4..4  4..5  4..6  4..7
    // 5..5  5..6  5..7
    // 6..6  6..7
    // 7..7
    // 10个！什么公式？
    // 4...7范围的长度为4，那么数量就是 : 4*5/2
    // 同理在4~7范围上，必须以高度5作为高的矩形也是这么多
    // 所以cur从栈里弹出时产生的数量 :
    // (cur位置的高度-Max{left位置的高度,i位置的高度}) * ((i-left-1)*(i-left)/2)
    static int countFromBottom(int m) {
        // height[0...m-1]
        r = 0;
        int ans = 0;
        for (int i = 0, left, len, bottom; i < m; i++) {
            while (r > 0 && height[stack[r - 1]] >= height[i]) {
                int cur = stack[--r];
                if (height[cur] > height[i]) {
                    // 只有height[cur] > height[i]才结算
                    // 如果是因为height[cur]==height[i]导致cur位置从栈中弹出
                    // 那么不结算！等i位置弹出的时候再说！
                    // 上一节课讲了很多这种相等时候的处理，比如"柱状图中最大的矩形"问题
                    left = r == 0 ? -1 : stack[r - 1];
                    len = i - left - 1;
                    bottom = max(left == -1 ? 0 : height[left], height[i]);
                    ans += (height[cur] - bottom) * len * (len + 1) / 2;
                }
            }
            stack[r++] = i;
        }
        while (r > 0) {
            int cur = stack[--r];
            int left = r == 0 ? -1 : stack[r - 1];
            int len = m - left - 1;
            int down = left == -1 ? 0 : height[left];
            ans += (height[cur] - down) * len * (len + 1) / 2;
        }
        return ans;
    }
};

#ifndef NO_MAIN
// 本地自测：读 n m 和 0/1 矩阵，输出全 1 子矩形个数
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int n, m;
    if (!(cin >> n >> m)) return 0;
    vector<vector<int>> mat(n, vector<int>(m));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < m; j++) cin >> mat[i][j];
    cout << Code04_CountSubmatricesWithAllOnes::numSubmat(mat) << '\n';
    return 0;
}
#endif