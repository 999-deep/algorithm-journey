// k大数查询，C++版
// 初始时有n个空集合，编号1~n，实现如下两种类型的操作，操作一共发生m次
// 操作 1 l r v : 数字v放入编号范围[l,r]的每一个集合中
// 操作 2 l r k : 编号范围[l,r]的所有集合，如果生成不去重的并集，返回第k大的数字
// 1 <= n、m <= 5 * 10^4
// -n <= v <= +n
// 1 <= k < 2^63，题目保证第k大的数字一定存在
// 测试链接 : https://www.luogu.com.cn/problem/P3332
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：本文件是把原 Java 里被注释掉的 C++ 段放开、按本仓库规范整理的版本。
// k 用 long long 存（原 Java 是 int，会截断 2^31 以上的 k）。

#include <iostream>
#include <algorithm>

using namespace std;

const int MAXM = 50001;
// 原视频 Java 版是 MAXM * 210；查询里 down() 也会新建节点，实测满数据要 1.46 * 10^7 个，
// 故放大到 MAXM * 400（约 2.0 * 10^7 个节点，内存约 400 MB）
const int MAXT = MAXM * 400;
int n, m, s;
long long ques[MAXM][4];
int sorted[MAXM];
int root[MAXM << 2];
int ls[MAXT];
int rs[MAXT];
long long sum[MAXT];
int lazy[MAXT];
int cnt;

int kth(int num) {
    int l = 1, r = s;
    while (l <= r) {
        int mid = (l + r) >> 1;
        if (sorted[mid] == num) {
            return mid;
        } else if (sorted[mid] < num) {
            l = mid + 1;
        } else {
            r = mid - 1;
        }
    }
    return -1;
}

void up(int i) {
    sum[i] = sum[ls[i]] + sum[rs[i]];
}

void down(int i, int ln, int rn) {
    if (lazy[i]) {
        if (!ls[i]) ls[i] = ++cnt;
        if (!rs[i]) rs[i] = ++cnt;
        sum[ls[i]] += 1LL * lazy[i] * ln;
        lazy[ls[i]] += lazy[i];
        sum[rs[i]] += 1LL * lazy[i] * rn;
        lazy[rs[i]] += lazy[i];
        lazy[i] = 0;
    }
}

int innerAdd(int jobl, int jobr, int l, int r, int i) {
    if (!i) i = ++cnt;
    if (jobl <= l && r <= jobr) {
        sum[i] += (long long) (r - l + 1);
        lazy[i]++;
    } else {
        int mid = (l + r) >> 1;
        down(i, mid - l + 1, r - mid);
        if (jobl <= mid) ls[i] = innerAdd(jobl, jobr, l, mid, ls[i]);
        if (jobr > mid) rs[i] = innerAdd(jobl, jobr, mid + 1, r, rs[i]);
        up(i);
    }
    return i;
}

long long innerQuery(int jobl, int jobr, int l, int r, int i) {
    if (!i) return 0;
    if (jobl <= l && r <= jobr) {
        return sum[i];
    }
    int mid = (l + r) >> 1;
    down(i, mid - l + 1, r - mid);
    long long ans = 0;
    if (jobl <= mid) ans += innerQuery(jobl, jobr, l, mid, ls[i]);
    if (jobr > mid) ans += innerQuery(jobl, jobr, mid + 1, r, rs[i]);
    return ans;
}

void outerAdd(int jobl, int jobr, int jobv, int l, int r, int i) {
    root[i] = innerAdd(jobl, jobr, 1, n, root[i]);
    if (l < r) {
        int mid = (l + r) >> 1;
        if (jobv <= mid) {
            outerAdd(jobl, jobr, jobv, l, mid, i << 1);
        } else {
            outerAdd(jobl, jobr, jobv, mid + 1, r, (i << 1) | 1);
        }
    }
}

int outerQuery(int jobl, int jobr, long long jobk, int l, int r, int i) {
    if (l == r) {
        return l;
    }
    int mid = (l + r) >> 1;
    long long rightsum = innerQuery(jobl, jobr, 1, n, root[(i << 1) | 1]);
    if (jobk > rightsum) {
        return outerQuery(jobl, jobr, jobk - rightsum, l, mid, i << 1);
    } else {
        return outerQuery(jobl, jobr, jobk, mid + 1, r, (i << 1) | 1);
    }
}

void prepare() {
    s = 0;
    for (int i = 1; i <= m; i++) {
        if (ques[i][0] == 1) {
            sorted[++s] = (int) ques[i][3];
        }
    }
    sort(sorted + 1, sorted + s + 1);
    int len = 1;
    for (int i = 2; i <= s; i++) {
        if (sorted[len] != sorted[i]) {
            sorted[++len] = sorted[i];
        }
    }
    s = len;
    for (int i = 1; i <= m; i++) {
        if (ques[i][0] == 1) {
            ques[i][3] = kth((int) ques[i][3]);
        }
    }
}

#ifndef NO_MAIN
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    cin >> n >> m;
    for (int i = 1; i <= m; i++) {
        cin >> ques[i][0] >> ques[i][1] >> ques[i][2] >> ques[i][3];
    }
    prepare();
    for (int i = 1; i <= m; i++) {
        if (ques[i][0] == 1) {
            outerAdd((int) ques[i][1], (int) ques[i][2], (int) ques[i][3], 1, s, 1);
        } else {
            int idx = outerQuery((int) ques[i][1], (int) ques[i][2], ques[i][3], 1, s, 1);
            cout << sorted[idx] << "\n";
        }
    }
    return 0;
}
#endif
