// ============================================================
// 第 116 集【扩展】摩尔投票大加强，线段树里捉海王  ·  Code06_FindSeaKing
// 题目：子数组里的海王数（MajorityChecker）
//   子数组的海王数首先必须是子数组上出现次数最多的数（水王数），
//   并且要求出现次数 >= t，t 是参数。设计数据结构实现：
//   1) MajorityChecker(arr) : 用 arr 初始化
//   2) int query(l, r, t)   : 返回 arr[l...r] 上的海王数，不存在返回 -1
// 题目链接：https://leetcode.cn/problems/online-majority-element-in-subarray/
// 原文件  ：src/class116/Code06_FindSeaKing.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_FindSeaKing.cpp -o Code06
// 说明    ：LeetCode 模式，提交时把 struct Code06_FindSeaKing 改名成 Solution，
//           并把嵌套的 MajorityChecker 作为 Solution 的构造函数/方法。
//           本实现只使用固定数组结构，其他语言的同学很容易改写，
//           时间复杂度也保证了是最优。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code06_FindSeaKing {

    // 原 java 里 MajorityChecker 是内部类，且成员数组都是 static
    // （Java 16+ 才允许内部类有静态成员）。C++ 里对应嵌套 struct +
    // inline static 数组，语义一致：所有实例共享这几块数组。
    // 注意：因此不要同时持有两个 MajorityChecker 实例并交叉 query，
    // 后构造的会把前一个的结构覆盖掉（见 md 的「C++ 移植要点」）。
    struct MajorityChecker {

        static const int MAXN = 20001;

        // [值, 原下标]，按 (值, 下标) 排序后用来二分统计词频
        inline static int nums[MAXN][2] = {};

        // 维护线段树一段范围，候选是谁
        inline static int cand[MAXN << 2] = {};

        // 维护线段树一段范围，候选血量
        inline static int hp[MAXN << 2] = {};

        inline static int n = 0;

        MajorityChecker(vector<int>& arr) {
            n = (int)arr.size();
            buildCnt(arr);
            buildTree(arr, 1, n, 1);
        }

        int query(int l, int r, int t) {
            array<int, 2> ch = findCandidate(l + 1, r + 1, 1, n, 1);
            int candidate = ch[0];
            return cnt(l, r, candidate) >= t ? candidate : -1;
        }

        void buildCnt(vector<int>& arr) {
            for (int i = 0; i < n; i++) {
                nums[i][0] = arr[i];
                nums[i][1] = i;
            }
            // 原 java: Arrays.sort(nums, 0, n, (a,b) -> a[0]!=b[0] ? a[0]-b[0] : a[1]-b[1])
            // C++ 里 int[2] 是 C 数组，不可赋值，std::sort 挪不动元素，
            // 所以借一个临时的 vector 排好再写回 nums（只用前 n 个元素）。
            // 比较改成 < 比大小，避免 int 相减溢出。
            vector<array<int, 2>> aux(n);
            for (int j = 0; j < n; j++) {
                aux[j] = array<int, 2>{nums[j][0], nums[j][1]};
            }
            sort(aux.begin(), aux.end(), [](const array<int, 2>& a, const array<int, 2>& b) {
                if (a[0] != b[0]) return a[0] < b[0];
                return a[1] < b[1];
            });
            for (int j = 0; j < n; j++) {
                nums[j][0] = aux[j][0];
                nums[j][1] = aux[j][1];
            }
        }

        int cnt(int l, int r, int v) {
            return bs(v, r) - bs(v, l - 1);
        }

        // arr[0 ~ i]范围上
        // (<v的数) + (==v但下标<=i的数)，有几个
        int bs(int v, int i) {
            int left = 0, right = n - 1, mid;
            int find = -1;
            while (left <= right) {
                mid = (left + right) >> 1;
                if (nums[mid][0] < v || (nums[mid][0] == v && nums[mid][1] <= i)) {
                    find = mid;
                    left = mid + 1;
                } else {
                    right = mid - 1;
                }
            }
            return find + 1;
        }

        void up(int i) {
            int lc = cand[i << 1], lh = hp[i << 1];
            int rc = cand[i << 1 | 1], rh = hp[i << 1 | 1];
            cand[i] = lc == rc || lh >= rh ? lc : rc;
            hp[i] = lc == rc ? (lh + rh) : abs(lh - rh);
        }

        void buildTree(vector<int>& arr, int l, int r, int i) {
            if (l == r) {
                cand[i] = arr[l - 1];
                hp[i] = 1;
            } else {
                int mid = (l + r) >> 1;
                buildTree(arr, l, mid, i << 1);
                buildTree(arr, mid + 1, r, i << 1 | 1);
                up(i);
            }
        }

        // 线段树区间查询摩尔投票的合并结果，返回 {候选, 血量}
        array<int, 2> findCandidate(int jobl, int jobr, int l, int r, int i) {
            if (jobl <= l && r <= jobr) {
                return array<int, 2>{cand[i], hp[i]};
            } else {
                int mid = (l + r) >> 1;
                if (jobr <= mid) {
                    return findCandidate(jobl, jobr, l, mid, i << 1);
                }
                if (jobl > mid) {
                    return findCandidate(jobl, jobr, mid + 1, r, i << 1 | 1);
                }
                array<int, 2> lch = findCandidate(jobl, jobr, l, mid, i << 1);
                array<int, 2> rch = findCandidate(jobl, jobr, mid + 1, r, i << 1 | 1);
                int lc = lch[0], lh = lch[1];
                int rc = rch[0], rh = rch[1];
                int c = lc == rc || lh >= rh ? lc : rc;
                int h = lc == rc ? (lh + rh) : abs(lh - rh);
                return array<int, 2>{c, h};
            }
        }
    };
};

#ifndef NO_MAIN
int main() {
    int n;
    if (!(cin >> n)) return 0;
    vector<int> arr(n);
    for (int i = 0; i < n; i++) cin >> arr[i];
    Code06_FindSeaKing::MajorityChecker mc(arr);
    int q;
    cin >> q;
    while (q--) {
        int l, r, t;
        cin >> l >> r >> t;
        cout << mc.query(l, r, t) << "\n";
    }
    return 0;
}
#endif