// 奶牛音量和 —— Java 版直译
// Java 源：zuo-src/algorithm-journey-main/src/class171/Code01_MooFest1.java
// 题目：n 只奶牛，每只给定听力 v、坐标 x；任意一对的贡献 = max(vi,vj) * |xi-xj|，
//       求所有 n*(n-1)/2 对的和。1 <= n,v,x <= 5*10^4
// 测试链接：https://www.luogu.com.cn/problem/P5094
// 做法：按 v 升序排序，跑 CDQ 分治。分治的每一层，左半区 v 更小，
//       所以跨区的一对贡献 = 右端点的 v * 两点的 |x 差|。
//       merge 里左右各自已按 x 有序，双指针扫一遍就能把距离和算出来。

#include <bits/stdc++.h>

using namespace std;

const int MAXN = 50001;

struct Node {
    int v, x;
};

int n;
Node arr[MAXN];
Node tmp[MAXN];

// 与 Java 版 FastReader 等价的字节流读入
struct FastReader {
    static const int SZ = 1 << 20;
    char buf[SZ];
    int ptr = 0, len = 0;

    int readByte() {
        if (ptr >= len) {
            len = (int)fread(buf, 1, SZ, stdin);
            ptr = 0;
            if (len <= 0) return -1;
        }
        return (unsigned char)buf[ptr++];
    }
    int nextInt() {
        int c;
        do {
            c = readByte();
        } while (c <= ' ' && c != -1);
        bool neg = false;
        if (c == '-') {
            neg = true;
            c = readByte();
        }
        int val = 0;
        while (c > ' ' && c != -1) {
            val = val * 10 + (c - '0');
            c = readByte();
        }
        return neg ? -val : val;
    }
};

// 左半区 [l,m] 和右半区 [m+1,r] 都已按 x 有序
long long mergeSort(int l, int m, int r) {
    long long rsum = 0, lsum = 0, ans = 0;
    for (int p1 = l; p1 <= m; p1++) {
        rsum += arr[p1].x;
    }
    // p1 指到「左侧最后一个 x < 右侧当前 x」的位置
    int p1 = l - 1;
    for (int p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && arr[p1 + 1].x < arr[p2].x) {
            p1++;
            rsum -= arr[p1].x;
            lsum += arr[p1].x;
        }
        // 左侧 x 更小的有 (p1-l+1) 个，贡献 (x2 - x1) 之和
        // 左侧 x 不小于 x2 的有 (m-p1) 个，贡献 (x1 - x2) 之和
        ans += ((long long)(p1 - l + 1) * arr[p2].x - lsum + rsum -
                (long long)(m - p1) * arr[p2].x) *
               arr[p2].v;
    }
    // 按 x 原地归并，供上一层使用
    p1 = l;
    int p2 = m + 1, i = l;
    while (p1 <= m && p2 <= r) {
        tmp[i++] = arr[p1].x <= arr[p2].x ? arr[p1++] : arr[p2++];
    }
    while (p1 <= m) tmp[i++] = arr[p1++];
    while (p2 <= r) tmp[i++] = arr[p2++];
    for (i = l; i <= r; i++) {
        arr[i] = tmp[i];
    }
    return ans;
}

long long cdq(int l, int r) {
    if (l == r) return 0;
    int mid = (l + r) / 2;
    return cdq(l, mid) + cdq(mid + 1, r) + mergeSort(l, mid, r);
}

int main() {
    FastReader in;
    n = in.nextInt();
    for (int i = 1; i <= n; i++) {
        arr[i].v = in.nextInt();
        arr[i].x = in.nextInt();
    }
    sort(arr + 1, arr + n + 1, [](const Node& a, const Node& b) { return a.v < b.v; });
    printf("%lld\n", cdq(1, n));
    return 0;
}
