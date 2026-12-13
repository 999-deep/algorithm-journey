// 天使玩偶，对应 Code06_AngelDoll1.java（老师 Java 原始写法）
// 规定(x1, y1)和(x2, y2)之间的距离 = | x1 - x2 | + | y1 - y2 |
// 一开始先给定n个点的位置，接下来有m条操作，每种操作是如下两种类型中的一种
// 操作 1 x y : 在(x, y)位置添加一个点
// 操作 2 x y : 打印已经添加的所有点中，距离(x, y)最近的点有多远
// 1 <= n、m <= 3 * 10^5
// 0 <= x、y <= 10^6
// 测试链接 : https://www.luogu.com.cn/problem/P4169
//
// 移植说明：
// 1. int[][] tim / arr 保留成 int tim[MAXN << 1][4]（op、x、y、q）
// 2. Arrays.sort(片段, 比较器) 换成 std::qsort + 比较器
// 3. 【修正原版越界】原版 MAXV = 1000002，但坐标取到 1e6 时
//    x 自增后 = 1000001，v = 1000001，v 再自增 = 1000002，
//    而 tree 的合法下标只到 1000001：初始化循环和 more() 都会写 tree[1000002]。
//    这里放大到 1000005，逻辑不变（树状数组只多留几个格子）。
#include <cstdio>
#include <cstdlib>

const int MAXN = 300001;
const int MAXV = 1000005;
const int INF = 1000000001;
int n, m, v;

// op == 1代表添加事件，x、y、空缺
// op == 2代表查询事件，x、y、查询编号q
// tim永远保持原始时序，每次变换象限都拷贝给arr，然后执行cdq分治
int tim[MAXN << 1][4];
int arr[MAXN << 1][4];
int cnte = 0;
int cntq = 0;

// 树状数组，下标是y的值，维护前缀范围上的最大值
int tree[MAXV];

int ans[MAXN];

void clone(int* a, const int* b) {
    a[0] = b[0];
    a[1] = b[1];
    a[2] = b[2];
    a[3] = b[3];
}

int lowbit(int i) {
    return i & -i;
}

// 树状数组，如果i位置之前的值更大，忽略，num更大才更新
void more(int i, int num) {
    while (i <= v) {
        if (num > tree[i]) {
            tree[i] = num;
        }
        i += lowbit(i);
    }
}

// 树状数组，查询1~i范围上的最大值
int query(int i) {
    int ret = -INF;
    while (i > 0) {
        if (tree[i] > ret) {
            ret = tree[i];
        }
        i -= lowbit(i);
    }
    return ret;
}

// 因为本题的特殊性，树状数组一定全部清空
// 所以当初更新时，i位置碰过哪些位置，一律设置无效值即可
void clear(int i) {
    while (i <= v) {
        tree[i] = -INF;
        i += lowbit(i);
    }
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
                more(arr[p1][2], arr[p1][1] + arr[p1][2]);
            }
        }
        if (arr[p2][0] == 2) {
            int cand = arr[p2][1] + arr[p2][2] - query(arr[p2][2]);
            if (cand < ans[arr[p2][3]]) {
                ans[arr[p2][3]] = cand;
            }
        }
    }
    for (int i = l; i <= p1; i++) {
        if (arr[i][0] == 1) {
            clear(arr[i][2]);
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

// 点变换到第一象限进行cdq分治
void to1() {
    for (int i = 1; i <= cnte; i++) {
        clone(arr[i], tim[i]);
    }
    cdq(1, cnte);
}

// 点变换到第二象限进行cdq分治
void to2() {
    for (int i = 1; i <= cnte; i++) {
        clone(arr[i], tim[i]);
        arr[i][1] = v - arr[i][1];
    }
    cdq(1, cnte);
}

// 点变换到第三象限进行cdq分治
void to3() {
    for (int i = 1; i <= cnte; i++) {
        clone(arr[i], tim[i]);
        arr[i][1] = v - arr[i][1];
        arr[i][2] = v - arr[i][2];
    }
    cdq(1, cnte);
}

// 点变换到第四象限进行cdq分治
void to4() {
    for (int i = 1; i <= cnte; i++) {
        clone(arr[i], tim[i]);
        arr[i][2] = v - arr[i][2];
    }
    cdq(1, cnte);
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
    // 树状数组下标从1开始，所以x和y都要自增一下
    // x或y的最大值用v记录，变换象限时，防止 v - (x或y) 出现0
    // 所以最后v再自增一下
    for (int i = 1, x, y; i <= n; i++) {
        x = in.nextInt();
        y = in.nextInt();
        tim[++cnte][0] = 1;
        tim[cnte][1] = ++x;
        tim[cnte][2] = ++y;
        if (x > v) v = x;
        if (y > v) v = y;
    }
    for (int i = 1, op, x, y; i <= m; i++) {
        op = in.nextInt();
        x = in.nextInt();
        y = in.nextInt();
        tim[++cnte][0] = op;
        tim[cnte][1] = ++x;
        tim[cnte][2] = ++y;
        if (op == 2) {
            tim[cnte][3] = ++cntq;
        }
        if (x > v) v = x;
        if (y > v) v = y;
    }
    v++;
    // 初始化树状数组
    for (int i = 1; i <= v; i++) {
        tree[i] = -INF;
    }
    // 初始化答案数组
    for (int i = 1; i <= cntq; i++) {
        ans[i] = INF;
    }
    to1();
    to2();
    to3();
    to4();
    for (int i = 1; i <= cntq; i++) {
        printf("%d\n", ans[i]);
    }
    return 0;
}