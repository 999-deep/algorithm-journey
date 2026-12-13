// ============================================================
// 第 022 集【必备】归并分治  ·  Code01_SmallSum1
// 题目：小和问题（数组的小和）
//   对每个 i，求它左边所有 <= arr[i] 的元素之和，再把这些和全部累加。
//   例：s = [1, 3, 5, 2, 4, 6]
//       i=0: 0, i=1: 1, i=2: 4, i=3: 1, i=4: 6, i=5: 15  ->  小和 = 27
// 题目链接：https://www.nowcoder.com/practice/edfe05a1d45c4ea89101d936cac32469
// 原文件  ：src/class022/Code01_SmallSum1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code01_SmallSum1.cpp -o Code01_SmallSum1
// 说明    ：ACM 模式，原 java 用 StreamTokenizer 读到 EOF，每次读 n 再读 n 个数；
//           这里等价地用 cin >> n 循环。提交牛客时把类名改成 "Main"。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code01_SmallSum1 {

    static const int MAXN = 100001;

    inline static int arr[MAXN];
    inline static int help[MAXN];
    inline static int n;

    // 结果比较大，用int会溢出的，所以返回long类型
    // 特别注意溢出这个点，笔试常见坑
    // 返回arr[l...r]范围上，小和的累加和，同时请把arr[l..r]变有序
    // 时间复杂度O(n * logn)
    static long long smallSum(int l, int r) {
        if (l == r) {
            return 0;
        }
        int m = (l + r) / 2;
        return smallSum(l, m) + smallSum(m + 1, r) + merge(l, m, r);
    }

    // 返回跨左右产生的小和累加和，左侧有序、右侧有序，让左右两侧整体有序
    // arr[l...m] arr[m+1...r]
    static long long merge(int l, int m, int r) {
        // 统计部分
        // 和 java 完全同构：i 从 l 出发只往右走，sum 跨 j 保留，
        // 因为右侧有序 => arr[j] 递增 => 「左侧 <= arr[j] 的元素」只增不减。
        // 唯一改动：sum 由 int 升为 long long（原版依赖元素值不大的隐含条件，
        // 大值下 int 会溢出，升级后小数据结果与原版完全一致）。
        long long ans = 0;
        long long sum = 0;
        int i = l;
        for (int j = m + 1; j <= r; j++) {
            while (i <= m && arr[i] <= arr[j]) {
                sum += arr[i++];
            }
            ans += sum;
        }
        // 正常merge
        i = l;
        int a = l;
        int b = m + 1;
        while (a <= m && b <= r) {
            help[i++] = arr[a] <= arr[b] ? arr[a++] : arr[b++];
        }
        while (a <= m) {
            help[i++] = arr[a++];
        }
        while (b <= r) {
            help[i++] = arr[b++];
        }
        for (i = l; i <= r; i++) {
            arr[i] = help[i];
        }
        return ans;
    }
};

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    while (cin >> Code01_SmallSum1::n) {
        int n = Code01_SmallSum1::n;
        if (n <= 0) {   // 原版没处理 n<=0：smallSum(0,-1) 会死递归，这里补个保护
            cout << 0 << '\n';
            continue;
        }
        for (int i = 0; i < n; i++) {
            cin >> Code01_SmallSum1::arr[i];
        }
        cout << Code01_SmallSum1::smallSum(0, n - 1) << '\n';
    }
    return 0;
}
#endif
