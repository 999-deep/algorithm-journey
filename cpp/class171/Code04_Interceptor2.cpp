// 拦截导弹 —— C++ 版（把 Java 文件里被注释掉的 C++ 放开后整理）
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code04_Interceptor2.java
// 题目：n 个导弹按时间到达，h、v 都不能比上一次大，求最大拦截数 + 每枚导弹被选中的概率
// 测试链接：https://www.luogu.com.cn/problem/P2487
// 与 Code04_Interceptor1.cpp 逻辑完全一样：两趟 CDQ，第一趟正序求「以 i 结尾」，
// 第二趟整表翻转求「以 i 开头」，最后 cnt1*cnt2/总方案数。

#include <algorithm>
#include <cstdio>
#include <iostream>

using namespace std;

const int MAXN = 50001;

struct Node {
    int i, h, v;
};

int n, s;
int h[MAXN], v[MAXN], sortv[MAXN];
Node arr[MAXN];

int treeVal[MAXN];
double treeCnt[MAXN];
int len1[MAXN];
double cnt1[MAXN];
int len2[MAXN];
double cnt2[MAXN];

int queryVal;
double queryCnt;

inline int lowbit(int i) { return i & -i; }

void more(int i, int val, double cnt) {
    for (; i <= s; i += lowbit(i)) {
        if (val > treeVal[i]) {
            treeVal[i] = val;
            treeCnt[i] = cnt;
        } else if (val == treeVal[i]) {
            treeCnt[i] += cnt;
        }
    }
}

void query(int i) {
    queryVal = 0;
    queryCnt = 0;
    for (; i > 0; i -= lowbit(i)) {
        if (treeVal[i] > queryVal) {
            queryVal = treeVal[i];
            queryCnt = treeCnt[i];
        } else if (treeVal[i] == queryVal) {
            queryCnt += treeCnt[i];
        }
    }
}

void clear(int i) {
    for (; i <= s; i += lowbit(i)) treeVal[i] = 0, treeCnt[i] = 0;
}

// down = true 表示 h 从大到小扫、树状数组下标取反序（算「不升」）
void mergeRange(int l, int m, int r, bool down, int* len, double* cnt) {
    for (int i = l; i <= r; i++) arr[i] = {i, h[i], v[i]};
    auto byH = [down](const Node& a, const Node& b) { return down ? a.h > b.h : a.h < b.h; };
    sort(arr + l, arr + m + 1, byH);
    sort(arr + m + 1, arr + r + 1, byH);

    int p1 = l - 1;
    for (int p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && (down ? arr[p1 + 1].h >= arr[p2].h : arr[p1 + 1].h <= arr[p2].h)) {
            ++p1;
            more(down ? s - arr[p1].v + 1 : arr[p1].v, len[arr[p1].i], cnt[arr[p1].i]);
        }
        query(down ? s - arr[p2].v + 1 : arr[p2].v);
        int id = arr[p2].i;
        if (queryVal + 1 > len[id]) {
            len[id] = queryVal + 1;
            cnt[id] = queryCnt;
        } else if (queryVal + 1 == len[id]) {
            cnt[id] += queryCnt;
        }
    }
    for (int i = l; i <= p1; i++) clear(down ? s - arr[i].v + 1 : arr[i].v);
}

void cdq(int l, int r, bool down, int* len, double* cnt) {
    if (l == r) return;
    int m = (l + r) >> 1;
    cdq(l, m, down, len, cnt);
    mergeRange(l, m, r, down, len, cnt);
    cdq(m + 1, r, down, len, cnt);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; i++) cin >> h[i] >> v[i];

    for (int i = 1; i <= n; i++) sortv[i] = v[i];
    sort(sortv + 1, sortv + n + 1);
    s = 1;
    for (int i = 2; i <= n; i++)
        if (sortv[s] != sortv[i]) sortv[++s] = sortv[i];
    for (int i = 1; i <= n; i++) v[i] = (int)(lower_bound(sortv + 1, sortv + s + 1, v[i]) - sortv);

    for (int i = 1; i <= n; i++) len1[i] = len2[i] = 1, cnt1[i] = cnt2[i] = 1.0;

    cdq(1, n, true, len1, cnt1);
    reverse(h + 1, h + n + 1);
    reverse(v + 1, v + n + 1);
    cdq(1, n, false, len2, cnt2);
    reverse(len2 + 1, len2 + n + 1);
    reverse(cnt2 + 1, cnt2 + n + 1);

    int len = 0;
    double total = 0;
    for (int i = 1; i <= n; i++) len = max(len, len1[i]);
    for (int i = 1; i <= n; i++)
        if (len1[i] == len) total += cnt1[i];

    printf("%d\n", len);
    for (int i = 1; i <= n; i++) {
        if (len1[i] + len2[i] - 1 < len) {
            printf("0 ");
        } else {
            printf("%.5f ", cnt1[i] * cnt2[i] / total);
        }
    }
    printf("\n");
    return 0;
}
