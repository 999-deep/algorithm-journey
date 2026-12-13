// 摩基亚，对应 Code05_Mokia1.java（老师 Java 原始写法）
// 给定数字w，表示一个w * w的正方形区域，所有位置都在其中
// 接下来有m条操作，每种操作是如下两种类型中的一种
// 操作 1 x y v   : 坐标(x, y)位置增加了v个人
// 操作 2 a b c d : 打印左上角(a, b)、右下角(c, d)区域里的人数
// 1 <= w <= 2 * 10^6
// 1 <= m <= 2 * 10^5
// 0 <= v <= 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P4390
//
// 移植说明：
// 1. int[][] arr 保留成 int arr[MAXE][5]（op、x、y、v、q）
// 2. Arrays.sort(片段, 比较器) 换成 std::qsort + 比较器
// 3. 【修正原版越界】原 Java/C++ 用 MAXM = 200001 同时装事件数组和答案数组，
//    但一条查询会拆成 4 个事件：2e5 条操作全是查询时事件数 = 8e5 > 200001。
//    这里拆成 MAXE = 800001（事件）+ MAXM = 200001（查询编号），逻辑不变。
#include <cstdio>
#include <cstdlib>

const int MAXE = 800001;    // 事件数组上限：m 条操作全为查询时，每条查询拆成 4 个事件
const int MAXM = 200001;    // 查询编号上限
const int MAXV = 2000002;   // 树状数组下标上限：w <= 2e6，自增后 w <= 2e6 + 1
int w;

// op == 1表示增加事件，x、y、人数v
// op == 2表示查询事件，x、y、效果v、查询编号q
int arr[MAXE][5];
int cnte = 0;
int cntq = 0;

// 树状数组
int tree[MAXV];

int ans[MAXM];

int lowbit(int i) {
    return i & -i;
}

void add(int i, int v) {
    while (i <= w) {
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

void addPeople(int x, int y, int v) {
    arr[++cnte][0] = 1;
    arr[cnte][1] = x;
    arr[cnte][2] = y;
    arr[cnte][3] = v;
}

void addQuery(int x, int y, int v, int q) {
    arr[++cnte][0] = 2;
    arr[cnte][1] = x;
    arr[cnte][2] = y;
    arr[cnte][3] = v;
    arr[cnte][4] = q;
}

// 只按 x 升序
int cmpX(const void* x, const void* y) {
    const int* p = (const int*)x;
    const int* q = (const int*)y;
    if (p[1] != q[1]) {
        return p[1] < q[1] ? -1 : 1;
    }
    return 0;
}

void merge(int l, int m, int r) {
    int p1, p2;
    for (p1 = l - 1, p2 = m + 1; p2 <= r; p2++) {
        while (p1 + 1 <= m && arr[p1 + 1][1] <= arr[p2][1]) {
            p1++;
            if (arr[p1][0] == 1) {
                add(arr[p1][2], arr[p1][3]);
            }
        }
        if (arr[p2][0] == 2) {
            ans[arr[p2][4]] += arr[p2][3] * query(arr[p2][2]);
        }
    }
    for (int i = l; i <= p1; i++) {
        if (arr[i][0] == 1) {
            add(arr[i][2], -arr[i][3]);
        }
    }
    qsort(arr + l, r - l + 1, sizeof(arr[0]), cmpX);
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
    in.nextInt();               // 开头的操作码 0
    w = in.nextInt() + 1;
    int op, x, y, v, a, b, c, d;
    op = in.nextInt();
    while (op != 3) {
        if (op == 1) {
            x = in.nextInt() + 1;
            y = in.nextInt() + 1;
            v = in.nextInt();
            addPeople(x, y, v);
        } else {
            a = in.nextInt() + 1;
            b = in.nextInt() + 1;
            c = in.nextInt() + 1;
            d = in.nextInt() + 1;
            addQuery(c, d, 1, ++cntq);
            addQuery(a - 1, b - 1, 1, cntq);
            addQuery(a - 1, d, -1, cntq);
            addQuery(c, b - 1, -1, cntq);
        }
        op = in.nextInt();
    }
    cdq(1, cnte);
    for (int i = 1; i <= cntq; i++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}