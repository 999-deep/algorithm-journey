// ============================================================
// 第 091 集【必备】贪心经典题目专题3  ·  Code04_SplitMinimumAverageSum
// 题目：平均值最小累加和
//   给定一个数组 arr，长度为 n；再给定一个数字 k，表示一定要把 arr 划分成 k 个集合。
//   每个数字只能进一个集合，返回每个集合的平均值都累加起来的最小值，平均值向下取整。
// 数据量描述 :
//   1 <= n <= 10^5，0 <= arr[i] <= 10^5，1 <= k <= n
// 来自真实大厂笔试，没有在线测试，对数器验证
// 原文件  ：src/class091/Code04_SplitMinimumAverageSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_SplitMinimumAverageSum.cpp -o Code04
// ============================================================
// 【与原 Java 的差异（原版 bug，已修）】
//   原版返回 int，且 ans、sum 都是 int。n=1e5、arr[i]=1e5 时
//   「最小的 k-1 个数之和」和「剩下那段的和」都能到 1e10，int 会溢出。
//   这里返回 long long，累加也用 long long，算法本身不变。
//   同时把暴力里的 Integer.MAX_VALUE 哨兵换成 LLONG_MAX。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_SplitMinimumAverageSum {

    // 暴力方法
    // 为了验证
    // 每个数字做出所有可能的选择
    // 时间复杂度O(k的n次方)
    static long long minAverageSum1(vector<int>& arr, int k) {
        vector<long long> sum(k, 0);
        vector<int> cnt(k, 0);
        return f(arr, 0, sum, cnt);
    }

    // 暴力方法
    // 为了验证
    static long long f(vector<int>& arr, int i, vector<long long>& sum, vector<int>& cnt) {
        if (i == (int)arr.size()) {
            long long ans = 0;
            for (int j = 0; j < (int)sum.size(); j++) {
                if (cnt[j] == 0) {
                    // 有空集合，这种划分不合法
                    return LLONG_MAX;
                }
                ans += sum[j] / cnt[j];
            }
            return ans;
        } else {
            long long ans = LLONG_MAX;
            for (int j = 0; j < (int)sum.size(); j++) {
                sum[j] += arr[i];
                cnt[j]++;
                ans = std::min(ans, f(arr, i + 1, sum, cnt));
                sum[j] -= arr[i];
                cnt[j]--;
            }
            return ans;
        }
    }

    // 正式方法
    // 时间复杂度O(n * logn)
    // 结论：排序后，最小的 k-1 个数各自单独成一个集合，
    //       剩下的数全部塞进第 k 个集合，此时平均值之和最小。
    static long long minAverageSum2(vector<int>& arr, int k) {
        sort(arr.begin(), arr.end());
        long long ans = 0;
        for (int i = 0; i < k - 1; i++) {
            // 最小的k-1个数，每个数独自成一个集合
            ans += arr[i];
        }
        long long sum = 0;
        for (int i = k - 1; i < (int)arr.size(); i++) {
            sum += arr[i];
        }
        ans += sum / (int)(arr.size() - k + 1);
        return ans;
    }

    // 为了测试
    static vector<int> randomArray(int n, int v, mt19937& rng) {
        vector<int> ans(n, 0);
        for (int i = 0; i < n; i++) {
            ans[i] = (int)(rng() % v);
        }
        return ans;
    }

    // 为了测试
    static void mainTest() {
        int N = 8;
        int V = 10000;
        int testTimes = 2000;
        mt19937 rng(20261211u);
        cout << "测试开始" << "\n";
        for (int i = 1; i <= testTimes; i++) {
            int n = (int)(rng() % N) + 1;
            vector<int> arr = randomArray(n, V, rng);
            int k = (int)(rng() % n) + 1;
            vector<int> arrCopy = arr;
            long long ans1 = minAverageSum1(arr, k);
            long long ans2 = minAverageSum2(arrCopy, k);
            if (ans1 != ans2) {
                cout << "出错了!" << "\n";
            }
            if (i % 100 == 0) {
                cout << "测试到第" << i << "组" << "\n";
            }
        }
        cout << "测试结束" << "\n";
    }
};

#ifndef NO_MAIN
int main() {
    // 原 Java 的 main 是对数器（暴力 vs 贪心，随机 2000 组），照搬
    Code04_SplitMinimumAverageSum::mainTest();
    return 0;
}
#endif