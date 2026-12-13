// 三维偏序，对应 Code01_3DPartialOrder1.java（老师 Java 原始写法）
// 一共有n个对象，每个对象有a、b、c三个属性，每个属性值的范围都是[1, k]
// f(i)表示，aj <= ai 且 bj <= bi 且 cj <= ci 且 j != i 的j的数量
// ans(d)表示，f(i) == d 的i的数量
// 打印所有的ans[d]，d的范围[0, n)
// 1 <= n <= 10^5
// 1 <= k <= 2 * 10^5
// 测试链接 : https://www.luogu.com.cn/problem/P3810
//
// 移植说明（不是逻辑改动）：
// 1. Java 的 int[][] arr 原样保留成 int arr[MAXN][4]：arr[i][0] 编号、[1] a、[2] b、[3] c
// 2. Java 的 Arrays.sort(片段, 比较器) 在 C++ 没有直接对应物：int[4] 不可整体赋值，
//    std::sort 排不了这种二维数组片段，改用 std::qsort + 比较器，语义完全一致
// 3. 手写的 FastReader 保留（fread 版），输出用 printf
#include <cstdio>
#include <cstdlib>

const int MAXN = 100001;
const int MAXK = 200001;
int n, k;

// 对象的编号i、属性a、属性b、属性c
int arr[MAXN][4];

// 树状数组，根据属性c的值增加词频，查询 <= 某个数的词频累加和
int tree[MAXK];

// 每个对象的答案
int f[MAXN];

// 题目要求的ans[d]
int ans[MAXN];

int lowbit(int i) {
    return i & -i;
}

void add(int i, int v) {
    while (i <= k) {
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

// a、b、c 依次升序
int cmpAbc(const void* x, const void* y) {
    const int* p = (const int*)x;
    const int* q = (const int*)y;
    if (p[1] != q[1]) {
        return p[1] < q[1] ? -1 : 1;
    }
    if (p[2] != q[2]) {
        return p[2] < q[2] ? -1 : 1;
    }
    if (p[3] != q[3]) {
        return p[3] < q[3] ? -1 : 1;
    }
    return 0;
}

// 只按 b 升序
int cmpB(const void* x, const void* y) {
    const int* p = (const int*)x;
    const int* q = (const int*)y;
    if (p[2] != q[2]) {
        return p[2] < q[2] ? -1 : 1;
    }
    return 0;
}

void merge(int l, int m, int r) {
    // 利用左、右各自b属性有序
    // 不回退的找，当前右组对象包括了几个左组的对象
    int p1, p2;
    for (p1 = l - 1, p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && arr[p1 + 1][2] <= arr[p2][2]) {
            p1++;
            add(arr[p1][3], 1);
        }
        f[arr[p2][0]] += query(arr[p2][3]);
    }
    // 清空树状数组
    for (int i = l; i <= p1; i++) {
        add(arr[i][3], -1);
    }
    // 直接根据b属性排序，无需写经典的归并过程，课上重点解释了原因
    qsort(arr + l, r - l + 1, sizeof(arr[0]), cmpB);
}

// 大顺序已经按a属性排序，cdq分治里按b属性重新排序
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
    // 根据a排序，a一样根据b排序，b一样根据c排序
    // 排序后a、b、c一样的同组内，组前的下标得不到同组后面的统计量
    // 所以把这部分的贡献，提前补偿给组前的下标，然后再跑CDQ分治
    qsort(arr + 1, n, sizeof(arr[0]), cmpAbc);
    for (int l = 1, r = 1; l <= n; l = ++r) {
        while (r + 1 <= n && arr[l][1] == arr[r + 1][1] && arr[l][2] == arr[r + 1][2]
                && arr[l][3] == arr[r + 1][3]) {
            r++;
        }
        for (int i = l; i <= r; i++) {
            f[arr[i][0]] = r - i;
        }
    }
}

// 读写工具类（对应 Java 的 FastReader）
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
    k = in.nextInt();
    for (int i = 1; i <= n; i++) {
        arr[i][0] = i;
        arr[i][1] = in.nextInt();
        arr[i][2] = in.nextInt();
        arr[i][3] = in.nextInt();
    }
    prepare();
    cdq(1, n);
    for (int i = 1; i <= n; i++) {
        ans[f[i]]++;
    }
    for (int i = 0; i < n; i++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}