// 奶牛音量和 —— C++ 版（把 Java 文件里被注释掉的 C++ 放开后整理）
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code01_MooFest2.java
// 题目：n 只奶牛，每只给定听力 v、坐标 x；任意一对贡献 max(vi,vj) * |xi-xj|，求和
// 测试链接：https://www.luogu.com.cn/problem/P5094
// 与 Code01_MooFest1.cpp 逻辑完全一样，只是写法更 C++：pair 打包、lambda 比较、iostream 快读。

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

const int MAXN = 50001;

using P = pair<int, int>; // first = v，second = x

int n;
P arr[MAXN];
P tmp[MAXN];

// 返回跨区对的贡献，并把 [l,r] 按 x 归并有序
long long cross(int l, int m, int r) {
    long long rightX = 0, leftX = 0, ans = 0;
    for (int i = l; i <= m; i++) rightX += arr[i].second;

    int p = l - 1;
    for (int q = m + 1; q <= r; q++) {
        int x2 = arr[q].second;
        while (p + 1 <= m && arr[p + 1].second < x2) {
            ++p;
            rightX -= arr[p].second;
            leftX += arr[p].second;
        }
        ans += (1LL * (p - l + 1) * x2 - leftX + rightX - 1LL * (m - p) * x2) * arr[q].first;
    }

    int i = l, a = l, b = m + 1;
    while (a <= m && b <= r) tmp[i++] = arr[a].second <= arr[b].second ? arr[a++] : arr[b++];
    while (a <= m) tmp[i++] = arr[a++];
    while (b <= r) tmp[i++] = arr[b++];
    for (i = l; i <= r; i++) arr[i] = tmp[i];
    return ans;
}

long long cdq(int l, int r) {
    if (l == r) return 0;
    int m = (l + r) >> 1;
    long long ans = cdq(l, m) + cdq(m + 1, r);
    return ans + cross(l, m, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n;
    for (int i = 1; i <= n; i++) cin >> arr[i].first >> arr[i].second;
    sort(arr + 1, arr + n + 1, [](const P& a, const P& b) { return a.first < b.first; });

    cout << cdq(1, n) << '\n';
    return 0;
}
