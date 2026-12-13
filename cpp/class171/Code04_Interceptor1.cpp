// 拦截导弹 —— Java 版直译
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code04_Interceptor1.java
// 题目：n 个导弹按时间到达，每个有高度 h、速度 v。第一次可拦截任意导弹，之后拦截的
//       高度和速度都不能比前一次大。求最多拦截几个，以及（最优方案等概率随机的）每个导弹被拦的概率。
//       1 <= n <= 5*10^4，1 <= h,v <= 1e9
// 测试链接：https://www.luogu.com.cn/problem/P2487
// 做法：
//   1) 把「时间 + h 不升 + v 不升」看成三维偏序上的最长链。len1[i]/cnt1[i] = 以 i 结尾的最长不升
//      子序列长度与方案数，CDQ 按时间分治，merge 时 h 从大到小双指针，树状数组按 -v 的反序做前缀最大值。
//   2) 把数组整个翻转，再跑一遍 cdq2（h 不降 + v 不降），就得到 len2[i]/cnt2[i] = 以 i 开头的最长链。
//   3) i 在最优方案里的概率 = cnt1[i] * cnt2[i] / (sum of cnt1 where len1 == 最优长度)，
//      且只有 len1[i] + len2[i] - 1 == 最优长度 才可能出现在最优方案里。

#include <bits/stdc++.h>

using namespace std;

const int MAXN = 50001;

struct Node {
    int i, h, v;
};

int n, s;
int h[MAXN];
int v[MAXN];
int sortv[MAXN];
Node arr[MAXN];

// 树状数组：前缀最大值 + 该最大值出现的次数
int treeVal[MAXN];
double treeCnt[MAXN];

int len1[MAXN];
double cnt1[MAXN];
int len2[MAXN];
double cnt2[MAXN];

void more(int i, int val, double cnt) {
    while (i <= s) {
        if (val > treeVal[i]) {
            treeVal[i] = val;
            treeCnt[i] = cnt;
        } else if (val == treeVal[i]) {
            treeCnt[i] += cnt;
        }
        i += i & -i;
    }
}

int queryVal;
double queryCnt;

void query(int i) {
    queryVal = 0;
    queryCnt = 0;
    while (i > 0) {
        if (treeVal[i] > queryVal) {
            queryVal = treeVal[i];
            queryCnt = treeCnt[i];
        } else if (treeVal[i] == queryVal) {
            queryCnt += treeCnt[i];
        }
        i -= i & -i;
    }
}

void clear(int i) {
    while (i <= s) {
        treeVal[i] = 0;
        treeCnt[i] = 0;
        i += i & -i;
    }
}

// 按时间分治，算「以 i 结尾」的最长不升子序列
void merge1(int l, int m, int r) {
    for (int i = l; i <= r; i++) {
        arr[i] = {i, h[i], v[i]};
    }
    sort(arr + l, arr + m + 1, [](const Node& a, const Node& b) { return a.h > b.h; });
    sort(arr + m + 1, arr + r + 1, [](const Node& a, const Node& b) { return a.h > b.h; });

    int p1 = l - 1;
    // 为了防止出现 0 下标，(s - v + 1) 才是树状数组的下标
    for (int p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && arr[p1 + 1].h >= arr[p2].h) {
            p1++;
            more(s - arr[p1].v + 1, len1[arr[p1].i], cnt1[arr[p1].i]);
        }
        query(s - arr[p2].v + 1);
        if (queryVal + 1 > len1[arr[p2].i]) {
            len1[arr[p2].i] = queryVal + 1;
            cnt1[arr[p2].i] = queryCnt;
        } else if (queryVal + 1 == len1[arr[p2].i]) {
            cnt1[arr[p2].i] += queryCnt;
        }
    }
    for (int i = l; i <= p1; i++) {
        clear(s - arr[i].v + 1);
    }
}

void cdq1(int l, int r) {
    if (l == r) return;
    int m = (l + r) / 2;
    cdq1(l, m);
    merge1(l, m, r);
    cdq1(m + 1, r);
}

// 翻转数组后再跑一次，算「以 i 开头」的最长不升子序列
void merge2(int l, int m, int r) {
    for (int i = l; i <= r; i++) {
        arr[i] = {i, h[i], v[i]};
    }
    sort(arr + l, arr + m + 1, [](const Node& a, const Node& b) { return a.h < b.h; });
    sort(arr + m + 1, arr + r + 1, [](const Node& a, const Node& b) { return a.h < b.h; });

    int p1 = l - 1;
    for (int p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && arr[p1 + 1].h <= arr[p2].h) {
            p1++;
            more(arr[p1].v, len2[arr[p1].i], cnt2[arr[p1].i]);
        }
        query(arr[p2].v);
        if (queryVal + 1 > len2[arr[p2].i]) {
            len2[arr[p2].i] = queryVal + 1;
            cnt2[arr[p2].i] = queryCnt;
        } else if (queryVal + 1 == len2[arr[p2].i]) {
            cnt2[arr[p2].i] += queryCnt;
        }
    }
    for (int i = l; i <= p1; i++) {
        clear(arr[i].v);
    }
}

void cdq2(int l, int r) {
    if (l == r) return;
    int m = (l + r) / 2;
    cdq2(l, m);
    merge2(l, m, r);
    cdq2(m + 1, r);
}

int lower(int num) {
    int l = 1, r = s, ans = 1;
    while (l <= r) {
        int mid = (l + r) / 2;
        if (sortv[mid] >= num) {
            ans = mid;
            r = mid - 1;
        } else {
            l = mid + 1;
        }
    }
    return ans;
}

void prepare() {
    for (int i = 1; i <= n; i++) {
        sortv[i] = v[i];
    }
    sort(sortv + 1, sortv + n + 1);
    s = 1;
    for (int i = 2; i <= n; i++) {
        if (sortv[s] != sortv[i]) {
            sortv[++s] = sortv[i];
        }
    }
    for (int i = 1; i <= n; i++) {
        v[i] = lower(v[i]);
    }
    for (int i = 1; i <= n; i++) {
        len1[i] = len2[i] = 1;
        cnt1[i] = cnt2[i] = 1.0;
    }
}

void compute() {
    cdq1(1, n);
    for (int l = 1, r = n; l < r; l++, r--) {
        swap(h[l], h[r]);
        swap(v[l], v[r]);
    }
    cdq2(1, n);
    for (int l = 1, r = n; l < r; l++, r--) {
        swap(len2[l], len2[r]);
        swap(cnt2[l], cnt2[r]);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; i++) {
        cin >> h[i] >> v[i];
    }
    prepare();
    compute();

    int len = 0;
    double cnt = 0;
    for (int i = 1; i <= n; i++) {
        len = max(len, len1[i]);
    }
    for (int i = 1; i <= n; i++) {
        if (len1[i] == len) {
            cnt += cnt1[i];
        }
    }
    printf("%d\n", len);
    for (int i = 1; i <= n; i++) {
        if (len1[i] + len2[i] - 1 < len) {
            printf("0 ");
        } else {
            printf("%.5f ", cnt1[i] * cnt2[i] / cnt);
        }
    }
    printf("\n");
    return 0;
}
