// 动态逆序对，对应 Code02_DynamicInversion1.java（老师 Java 原始写法）
// 给定一个长度为n的排列，1~n所有数字都出现一次
// 如果，前面的数 > 后面的数，那么这两个数就组成一个逆序对
// 给定一个长度为m的数组，表示依次删除的数字
// 打印每次删除数字前，排列中一共有多少逆序对，一共m条打印
// 1 <= n <= 10^5
// 1 <= m <= 5 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P3157
//
// 移植说明：
// 1. Java 的 int[][] arr 保留成 int arr[MAXN + MAXM][4]：v 值、i 位置、d 效果、q 问题编号
// 2. Arrays.sort(片段, 比较器) 换成 std::qsort + 比较器（int[4] 不能整体赋值）
// 3. ans 在 Java 里是 long[]，这里对应 long long[]，输出 %lld
#include <cstdio>
#include <cstdlib>

const int MAXN = 100001;
const int MAXM = 50001;
int n, m;

// num : 原始序列依次的值
// pos : 每个值在什么位置
// del : 每一步删掉的值
int num[MAXN];
int pos[MAXN];
int del[MAXM];

// 数值v、位置i、效果d、问题编号q
int arr[MAXN + MAXM][4];
int cnt = 0;

// 树状数组
int tree[MAXN];

// 每次逆序对的变化量
long long ans[MAXM];

int lowbit(int i) {
    return i & -i;
}

void add(int i, int v) {
    while (i <= n) {
        tree[i] += v;
        i += lowbit(i);
    }
}

int query(int i) {
    int ret = 0;
    while (i > 0) {
        ret += tree[i];
        i -= lowbit(i);
    }
    return ret;
}

// 只按位置 i 升序
int cmpPos(const void* x, const void* y) {
    const int* p = (const int*)x;
    const int* q = (const int*)y;
    if (p[1] != q[1]) {
        return p[1] < q[1] ? -1 : 1;
    }
    return 0;
}

void merge(int l, int m, int r) {
    int p1, p2;
    // 从左到右统计左侧值大的数量
    for (p1 = l - 1, p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && arr[p1 + 1][1] < arr[p2][1]) {
            p1++;
            add(arr[p1][0], arr[p1][2]);
        }
        ans[arr[p2][3]] += (long long)arr[p2][2] * (query(n) - query(arr[p2][0]));
    }
    // 清除树状数组
    for (int i = l; i <= p1; i++) {
        add(arr[i][0], -arr[i][2]);
    }
    // 从右到左统计右侧值小的数量
    for (p1 = m + 1, p2 = r; p2 > m; p2--) {
        while (p1 - 1 >= l && arr[p1 - 1][1] > arr[p2][1]) {
            p1--;
            add(arr[p1][0], arr[p1][2]);
        }
        ans[arr[p2][3]] += (long long)arr[p2][2] * query(arr[p2][0] - 1);
    }
    // 清除树状数组
    for (int i = m; i >= p1; i--) {
        add(arr[i][0], -arr[i][2]);
    }
    // 直接排序
    qsort(arr + l, r - l + 1, sizeof(arr[0]), cmpPos);
}

// 整体按时序组织，cdq分治里根据下标重新排序
void cdq(int l, int r) {
    if (l == r) {
        return;
    }
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    merge(l, mid, r);
}

void prepare() {
    for (int i = 1; i <= n; i++) {
        arr[++cnt][0] = num[i];
        arr[cnt][1] = i;
        arr[cnt][2] = 1;
        arr[cnt][3] = 0;
    }
    for (int i = 1; i <= m; i++) {
        arr[++cnt][0] = del[i];
        arr[cnt][1] = pos[del[i]];
        arr[cnt][2] = -1;
        arr[cnt][3] = i;
    }
}

struct FastReader {
    char buffer[1 << 16];
    int ptr = 0, len = 0;

    int readByte() {
        if (ptr >= len) {
            len = (int)fread(buffer, 1, sizeof(buffer), stdin);
            ptr = 0;
            if (len <= 0) {
                return -1;
            }
        }
        return (int)(unsigned char)buffer[ptr++];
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

int main() {
    static FastReader in;
    n = in.nextInt();
    m = in.nextInt();
    for (int i = 1; i <= n; i++) {
        num[i] = in.nextInt();
        pos[num[i]] = i;
    }
    for (int i = 1; i <= m; i++) {
        del[i] = in.nextInt();
    }
    prepare();
    cdq(1, cnt);
    for (int i = 1; i < m; i++) {
        ans[i] += ans[i - 1];
    }
    for (int i = 0; i < m; i++) {
        printf("%lld\n", ans[i]);
    }
    return 0;
}