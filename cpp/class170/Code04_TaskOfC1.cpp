// 老C的任务，对应 Code04_TaskOfC1.java（老师 Java 原始写法）
// 有n个基站，每个基站给定x、y、v，表示基站在(x, y)位置，功率为v
// 接下来有m条查询，每条查询格式如下
// 查询 a b c d : 打印左上角(a, b)、右下角(c, d)的区域里基站的功率和
// 1 <= n、m <= 10^5
// 其余数值都在int类型的范围
// 测试链接 : https://www.luogu.com.cn/problem/P3755
//
// 移植说明：
// 1. int[][] arr / tmp 保留成 int arr[MAXN][5]（op、x、y、v、q）
// 2. Java 的 long[] ans 对应 long long[] ans，输出 %lld（n * 功率会超 int）
// 3. Arrays.sort(片段, 比较器) 换成 std::qsort + 比较器
#include <cstdio>
#include <cstdlib>

const int MAXN = 500001;
int n, m;

// op == 1代表基站，x、y、功率v
// op == 2代表查询，x、y、效果v、查询编号q
int arr[MAXN][5];
int cnt = 0;

// 归并排序需要
int tmp[MAXN][5];

// 问题的答案
long long ans[MAXN];

void clone(int* a, const int* b) {
    a[0] = b[0];
    a[1] = b[1];
    a[2] = b[2];
    a[3] = b[3];
    a[4] = b[4];
}

void addStation(int x, int y, int v) {
    arr[++cnt][0] = 1;
    arr[cnt][1] = x;
    arr[cnt][2] = y;
    arr[cnt][3] = v;
}

void addQuery(int x, int y, int v, int q) {
    arr[++cnt][0] = 2;
    arr[cnt][1] = x;
    arr[cnt][2] = y;
    arr[cnt][3] = v;
    arr[cnt][4] = q;
}

// x 升序，x 相同 op 小的在前（基站 1 在查询 2 前面）
int cmpQuery(const void* x, const void* y) {
    const int* p = (const int*)x;
    const int* q = (const int*)y;
    if (p[1] != q[1]) {
        return p[1] < q[1] ? -1 : 1;
    }
    if (p[0] != q[0]) {
        return p[0] < q[0] ? -1 : 1;
    }
    return 0;
}

void merge(int l, int m, int r) {
    int p1, p2;
    long long sum = 0;
    for (p1 = l - 1, p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && arr[p1 + 1][2] <= arr[p2][2]) {
            p1++;
            if (arr[p1][0] == 1) {
                sum += arr[p1][3];
            }
        }
        if (arr[p2][0] == 2) {
            ans[arr[p2][4]] += sum * arr[p2][3];
        }
    }
    // 下面是经典归并的过程，为啥不直接排序了？
    // 因为没有用到高级数据结构，复杂度可以做到O(n * log n)
    // 那么就维持最好的复杂度，不用排序
    p1 = l;
    p2 = m + 1;
    int i = l;
    while (p1 <= m && p2 <= r) {
        clone(tmp[i++], arr[arr[p1][2] <= arr[p2][2] ? p1++ : p2++]);
    }
    while (p1 <= m) {
        clone(tmp[i++], arr[p1++]);
    }
    while (p2 <= r) {
        clone(tmp[i++], arr[p2++]);
    }
    for (i = l; i <= r; i++) {
        clone(arr[i], tmp[i]);
    }
}

void cdq(int l, int r) {
    if (l == r) {
        return;
    }
    int mid = (l + r) / 2;
    cdq(l, mid);
    cdq(mid + 1, r);
    merge(l, mid, r);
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
    for (int i = 1, x, y, v; i <= n; i++) {
        x = in.nextInt();
        y = in.nextInt();
        v = in.nextInt();
        addStation(x, y, v);
    }
    for (int i = 1, a, b, c, d; i <= m; i++) {
        a = in.nextInt();
        b = in.nextInt();
        c = in.nextInt();
        d = in.nextInt();
        addQuery(c, d, 1, i);
        addQuery(a - 1, b - 1, 1, i);
        addQuery(a - 1, d, -1, i);
        addQuery(c, b - 1, -1, i);
    }
    qsort(arr + 1, cnt, sizeof(arr[0]), cmpQuery);
    cdq(1, cnt);
    for (int i = 1; i <= m; i++) {
        printf("%lld\n", ans[i]);
    }
    return 0;
}