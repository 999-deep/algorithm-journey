// 序列 —— Java 版直译（修正了树状数组的上界，见文件末尾说明）
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code03_Sequence1.java
// 题目：长度 n 的数组，m 条修改 (x, v) 表示把 x 位置改成 v。你只能选「不执行」或「只执行一条」
//       修改，然后在数组里挑一组下标，要求不管做了什么选择，这些下标上的数都不下降。
//       求这组下标的最大长度。1 <= 所有数字 <= 10^5
// 测试链接：https://www.luogu.com.cn/problem/P4093
// 做法：每个位置 i 的可取值是 [lv_i, rv_i]（没被修改过就是 [v_i, v_i]）。
//       dp[i] = 以 i 结尾的最长合法长度，转移要满足 j < i 且 v_j <= lv_i 且 rv_j <= v_i，
//       这是三维偏序上的最长链，CDQ 分治 + 树状数组前缀最大值。

#include <bits/stdc++.h>

using namespace std;

const int MAXN = 100001;
// 值域上界。原 Java 版用 n 当树状数组的下界，当 n 小于值域时会丢数据
const int VM = 100000;

struct Node {
    int i, v, lv, rv;
};

int n, m;
int v[MAXN];
int lv[MAXN];
int rv[MAXN];
Node arr[MAXN];
int tree[MAXN];
int dp[MAXN];

void more(int i, int num) {
    while (i <= VM) {
        tree[i] = max(tree[i], num);
        i += i & -i;
    }
}

int query(int i) {
    int ret = 0;
    while (i > 0) {
        ret = max(ret, tree[i]);
        i -= i & -i;
    }
    return ret;
}

void clear(int i) {
    while (i <= VM) {
        tree[i] = 0;
        i += i & -i;
    }
}

void mergeC(int l, int m, int r) {
    // 辅助数组 arr 拷贝 l..r 的所有对象，接下来的排序都在 arr 里做，不影响原始次序
    for (int i = l; i <= r; i++) {
        arr[i] = {i, v[i], lv[i], rv[i]};
    }
    // 左侧按 v 排序，右侧按 lv 排序
    sort(arr + l, arr + m + 1, [](const Node& a, const Node& b) { return a.v < b.v; });
    sort(arr + m + 1, arr + r + 1, [](const Node& a, const Node& b) { return a.lv < b.lv; });

    int p1 = l - 1;
    for (int p2 = m + 1; p2 <= r; p2++) {
        // 左侧 v <= 右侧 lv，窗口扩充
        while (p1 + 1 <= m && arr[p1 + 1].v <= arr[p2].lv) {
            p1++;
            // 树状数组下标是 rv，值是左侧对象的 dp
            more(arr[p1].rv, dp[arr[p1].i]);
        }
        // 右侧查 1..v 范围上最大的 dp 值
        dp[arr[p2].i] = max(dp[arr[p2].i], query(arr[p2].v) + 1);
    }
    // 清空树状数组
    for (int i = l; i <= p1; i++) {
        clear(arr[i].rv);
    }
}

void cdq(int l, int r) {
    if (l == r) return;
    int mid = (l + r) / 2;
    cdq(l, mid);
    mergeC(l, mid, r);
    cdq(mid + 1, r);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    cin >> n >> m;
    for (int i = 1; i <= n; i++) {
        cin >> v[i];
        lv[i] = v[i];
        rv[i] = v[i];
    }
    for (int i = 1, idx, val; i <= m; i++) {
        cin >> idx >> val;
        lv[idx] = min(lv[idx], val);
        rv[idx] = max(rv[idx], val);
    }
    for (int i = 1; i <= n; i++) {
        dp[i] = 1;
    }
    cdq(1, n);

    int ans = 0;
    for (int i = 1; i <= n; i++) {
        ans = max(ans, dp[i]);
    }
    cout << ans << '\n';
    return 0;
}

// 与 Java 版的唯一差异：树状数组的循环上界从 n 改成了值域上界 VM = 1e5。
// 原版 more()/clear() 写的是 while (i <= n)，而 i 是 rv（值，最大 1e5）：
// 只要某个位置的 rv 大于 n，这个 dp 就写不进树，答案会错。
// 实测反例（不是官方样例，官方样例碰巧仍然输出 3）：
//   n=3 m=2；数组 1 100000 100000；修改 (1,100000) 和 (2,100000)
//   正确答案 3（三个位置都取 100000），把上界改回 n 的原版输出 1。
