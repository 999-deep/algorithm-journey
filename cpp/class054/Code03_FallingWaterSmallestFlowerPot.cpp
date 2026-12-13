// ============================================================
// 第 054 集【必备】单调队列-上  ·  Code03_FallingWaterSmallestFlowerPot
// 题目：接取落水的最小花盆（洛谷 P2698）
//   n 滴水，x 为落点、y 为高度；花盆放在 x 轴上，要求被接住的第一滴到最后一滴
//   的时间差至少为 D（下落速度 1，时间差即高度差），求最小盆宽 W。
// 题目链接：https://www.luogu.com.cn/problem/P2698
// 原文件  ：src/class054/Code03_FallingWaterSmallestFlowerPot.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_FallingWaterSmallestFlowerPot.cpp -o Code03
// 说明    ：ACM 模式，提交时把类名改成 Main。
// 改进    ：原 java 的 ok() 在窗口为空时返回 0-0>=d，d==0 时会成立，随后
//           arr[r-1][0]（r-1 == -1）越界。这里在 ok() 开头判空窗口返回 false，
//           d>=1 的正式数据行为完全不变。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_FallingWaterSmallestFlowerPot {

    static const int MAXN = 100005;

    // arr[0...n-1][2]: x(0), 高度(1)
    // 用 array<int,2> 代替 int[2]，这样可以用 std::sort 排序
    inline static array<int, 2> arr[MAXN];

    inline static int n, d;

    inline static int maxDeque[MAXN];

    inline static int minDeque[MAXN];

    inline static int maxh, maxt, minh, mint;

    static int compute() {
        // arr[0...n-1][2]: x(0), 高度(1)
        // 所有水滴根据x排序，谁小谁在前
        std::sort(arr, arr + n, [](const array<int, 2>& a, const array<int, 2>& b) {
            return a[0] < b[0];
        });
        maxh = maxt = minh = mint = 0;
        int ans = INT_MAX;
        for (int l = 0, r = 0; l < n; l++) {
            // [l,r) : 水滴的编号
            // l : 当前花盘的左边界，arr[l][0]
            while (!ok() && r < n) {
                push(r++);
            }
            if (ok()) {
                ans = std::min(ans, arr[r - 1][0] - arr[l][0]);
            }
            pop(l);
        }
        return ans;
    }

    // 当前窗口 最大值 - 最小值 是不是>=d
    static bool ok() {
        // 空窗口没有水滴，谈不上时间差（原 java 这里会返回 0>=d，见文件头「改进」）
        if (maxh == maxt || minh == mint) {
            return false;
        }
        int max = arr[maxDeque[maxh]][1];
        int min = arr[minDeque[minh]][1];
        return max - min >= d;
    }

    static void push(int r) {
        while (maxh < maxt && arr[maxDeque[maxt - 1]][1] <= arr[r][1]) {
            maxt--;
        }
        maxDeque[maxt++] = r;
        while (minh < mint && arr[minDeque[mint - 1]][1] >= arr[r][1]) {
            mint--;
        }
        minDeque[mint++] = r;
    }

    static void pop(int l) {
        if (maxh < maxt && maxDeque[maxh] == l) {
            maxh++;
        }
        if (minh < mint && minDeque[minh] == l) {
            minh++;
        }
    }

};

#ifndef NO_MAIN
int main() {
    // 原 java 用 BufferedReader + StreamTokenizer，这里用关同步的 cin，等价且够快
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    using C = Code03_FallingWaterSmallestFlowerPot;
    while (cin >> C::n >> C::d) {
        for (int i = 0; i < C::n; i++) {
            cin >> C::arr[i][0] >> C::arr[i][1];
        }
        int ans = C::compute();
        cout << (ans == INT_MAX ? -1 : ans) << '\n';
    }
    return 0;
}
#endif