// ============================================================
// 第 177 集 莫队专题2-回滚莫队、树上莫队 · Code02_ThresholdMajority1
// 题目：达到阈值的最小众数 · LeetCode 4014（threshold-majority-queries）
//   查询 l r k：arr[l..r] 里若所有数字出现次数都 < k，返回 -1；
//   否则返回出现次数 >= k 的数字中最小的那个（返回原值，不是压缩后的下标）。
//   1 <= n <= 10^4，1 <= m <= 5 * 10^4，1 <= arr[i] <= 10^9
// 题目链接：https://leetcode.cn/problems/threshold-majority-queries/
// 原文件  ：src/class177/Code02_ThresholdMajority1.java（java 版）
// 编译    ：g++ -std=c++17 -O2 -Wall -c Code02_ThresholdMajority1.cpp
// 说明    ：LeetCode 模式（原 java 没有 main），提交时把类名改成 Solution。
//           同样是 int[][] query 不能直接 sort，改成 struct Query。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 达到阈值的最小众数
// 给定一个长度为n的数组arr，一共有m条查询，格式如下
// 查询 l r k : arr[l..r]范围上，如果所有数字的出现次数 < k，打印-1
//              如果有些数字的出现次数 >= k，打印其中的最小众数
// 1 <= n <= 10^4
// 1 <= m <= 5 * 10^4
// 1 <= arr[i] <= 10^9
// 测试链接 : https://leetcode.cn/problems/threshold-majority-queries/

// 保留原 Java 类名
struct Code02_ThresholdMajority1 {

    static const int MAXN = 10001;

    static const int MAXM = 50001;

    static const int MAXB = 301;

    inline static int n, m;

    inline static int arr[MAXN];

    struct Query {
        int l, r, k, id;
    };

    inline static Query query[MAXM];

    inline static int sorted[MAXN];

    inline static int cntv;

    inline static int blen, bnum;

    inline static int bi[MAXN];

    inline static int br[MAXB];

    inline static int cnt[MAXN];

    inline static int maxCnt;

    inline static int minMode;

    inline static int ans[MAXM];

    static bool QueryCmp(const Query& a, const Query& b) {
        if (bi[a.l] != bi[b.l]) {
            return bi[a.l] < bi[b.l];
        }
        return a.r < b.r;
    }

    static int kth(int num) {
        int left = 1, right = cntv, mid, ret = 0;
        while (left <= right) {
            mid = (left + right) >> 1;
            if (sorted[mid] <= num) {
                ret = mid;
                left = mid + 1;
            } else {
                right = mid - 1;
            }
        }
        return ret;
    }

    static int force(int l, int r, int k) {
        int mx = 0;
        int who = 0;
        for (int i = l; i <= r; i++) {
            cnt[arr[i]]++;
        }
        for (int i = l; i <= r; i++) {
            int num = arr[i];
            if (cnt[num] > mx || (cnt[num] == mx && num < who)) {
                mx = cnt[num];
                who = num;
            }
        }
        for (int i = l; i <= r; i++) {
            cnt[arr[i]]--;
        }
        return mx >= k ? sorted[who] : -1;
    }

    static void add(int num) {
        cnt[num]++;
        if (cnt[num] > maxCnt || (cnt[num] == maxCnt && num < minMode)) {
            maxCnt = cnt[num];
            minMode = num;
        }
    }

    static void del(int num) {
        cnt[num]--;
    }

    static void compute() {
        for (int block = 1, qi = 1; block <= bnum && qi <= m; block++) {
            maxCnt = 0;
            minMode = 0;
            fill(cnt + 1, cnt + cntv + 1, 0);
            int winl = br[block] + 1, winr = br[block];
            for (; qi <= m && bi[query[qi].l] == block; qi++) {
                int jobl = query[qi].l;
                int jobr = query[qi].r;
                int jobk = query[qi].k;
                int id = query[qi].id;
                if (jobr <= br[block]) {
                    ans[id] = force(jobl, jobr, jobk);
                } else {
                    while (winr < jobr) {
                        add(arr[++winr]);
                    }
                    int backupCnt = maxCnt;
                    int backupNum = minMode;
                    while (winl > jobl) {
                        add(arr[--winl]);
                    }
                    if (maxCnt >= jobk) {
                        ans[id] = sorted[minMode];
                    } else {
                        ans[id] = -1;
                    }
                    maxCnt = backupCnt;
                    minMode = backupNum;
                    while (winl <= br[block]) {
                        del(arr[winl++]);
                    }
                }
            }
        }
    }

    static void prepare() {
        for (int i = 1; i <= n; i++) {
            sorted[i] = arr[i];
        }
        sort(sorted + 1, sorted + n + 1);
        cntv = 1;
        for (int i = 2; i <= n; i++) {
            if (sorted[cntv] != sorted[i]) {
                sorted[++cntv] = sorted[i];
            }
        }
        for (int i = 1; i <= n; i++) {
            arr[i] = kth(arr[i]);
        }
        blen = (int) sqrt(n);
        bnum = (n + blen - 1) / blen;
        for (int i = 1; i <= n; i++) {
            bi[i] = (i - 1) / blen + 1;
        }
        for (int i = 1; i <= bnum; i++) {
            br[i] = min(i * blen, n);
        }
        sort(query + 1, query + m + 1, QueryCmp);
    }

    static vector<int> subarrayMajority(vector<int>& nums, vector<vector<int>>& queries) {
        n = (int) nums.size();
        m = (int) queries.size();
        for (int i = 1, j = 0; i <= n; i++, j++) {
            arr[i] = nums[j];
        }
        for (int i = 1, j = 0; i <= m; i++, j++) {
            query[i].l = queries[j][0] + 1;
            query[i].r = queries[j][1] + 1;
            query[i].k = queries[j][2];
            query[i].id = i;
        }
        prepare();
        compute();
        vector<int> ret(m);
        for (int i = 1, j = 0; i <= m; i++, j++) {
            ret[j] = ans[i];
        }
        return ret;
    }
};
