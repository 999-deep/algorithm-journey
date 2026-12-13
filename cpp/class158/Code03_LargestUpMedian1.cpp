// 浮动区间的最大上中位数，java版
// 为了方便理解，我改写了题意，但是改写的题意和原始题意等效
// 给定一个长度为n的数组arr，下标1~n，一共有m条查询
// 每条查询 a b c d : 左端点在[a,b]之间、右端点在[c,d]之间，保证a<b<c<d
//                   哪个区间有最大的上中位数，打印最大的上中位数
// 题目有强制在线的要求，上一次打印的答案为lastAns，初始时lastAns = 0
// 每次给定四个参数，按照如下方式得到a、b、c、d，查询完成后更新lastAns
// (给定的每个参数 + lastAns) % n + 1，得到四个值，从小到大对应a、b、c、d
// 1 <= n <= 20000
// 1 <= m <= 25000
// 1 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P2839
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
//
// C++ 移植说明：
// 1）left / right 与 std::left / std::right 同名，按规范改名为 ls / rs，含义不变
// 2）arr 在 Java 里是 int[n][2]，C++ 用 int arr[n][2] 保留同样的二维结构；
//    但 std::sort 要求元素类型可整体赋值，int[2] 数组类型不满足（g++ 直接报
//    "array must be initialized with a brace-enclosed initializer"），
//    所以按值排序改用 std::qsort（按字节搬运，效果和 Arrays.sort 一致）
// 3）初始化（cnt）单独放进 init()，main / tests 里显式调用，算法函数里不做 memset

#include <iostream>
#include <cstdlib>
#include <algorithm>

const int MAXN = 20001;

const int MAXT = MAXN * 20;

const int INF = 10000001;

int n, m;

// 原始位置、数值
int arr[MAXN][2];

// 可持久化线段树需要
int root[MAXN];

int ls[MAXT];

int rs[MAXT];

// 区间内最大前缀和，前缀不能为空
int pre[MAXT];

// 区间内最大后缀和，后缀不能为空
int suf[MAXT];

// 区间内累加和
int sum[MAXT];

int cnt;

// 查询的问题，a、b、c、d
int ques[4];

// 收集区间信息，pre、suf、sum
int info[3];

void init() {
	cnt = 0;
}

int build(int l, int r) {
	int rt = ++cnt;
	pre[rt] = suf[rt] = sum[rt] = r - l + 1;
	if (l < r) {
		int mid = (l + r) / 2;
		ls[rt] = build(l, mid);
		rs[rt] = build(mid + 1, r);
	}
	return rt;
}

void up(int i) {
	pre[i] = std::max(pre[ls[i]], sum[ls[i]] + pre[rs[i]]);
	suf[i] = std::max(suf[rs[i]], suf[ls[i]] + sum[rs[i]]);
	sum[i] = sum[ls[i]] + sum[rs[i]];
}

// jobi位置，原来是1，现在改为-1
int update(int jobi, int l, int r, int i) {
	int rt = ++cnt;
	ls[rt] = ls[i];
	rs[rt] = rs[i];
	pre[rt] = pre[i];
	suf[rt] = suf[i];
	sum[rt] = sum[i];
	if (l == r) {
		pre[rt] = suf[rt] = sum[rt] = -1;
	} else {
		int mid = (l + r) / 2;
		if (jobi <= mid) {
			ls[rt] = update(jobi, l, mid, ls[rt]);
		} else {
			rs[rt] = update(jobi, mid + 1, r, rs[rt]);
		}
		up(rt);
	}
	return rt;
}

void initInfo() {
	info[0] = info[1] = -INF;
	info[2] = 0;
}

void mergeRight(int r) {
	info[0] = std::max(info[0], info[2] + pre[r]);
	info[1] = std::max(suf[r], info[1] + sum[r]);
	info[2] += sum[r];
}

void query(int jobl, int jobr, int l, int r, int i) {
	if (jobl <= l && r <= jobr) {
		mergeRight(i);
	} else {
		int mid = (l + r) / 2;
		if (jobl <= mid) {
			query(jobl, jobr, l, mid, ls[i]);
		}
		if (jobr > mid) {
			query(jobl, jobr, mid + 1, r, rs[i]);
		}
	}
}

// qsort 的比较器：按 arr[i][1]（数值）升序，对应 Java 的 Arrays.sort(arr, 1, n + 1, (a, b) -> a[1] - b[1])
int cmpByValue(const void* a, const void* b) {
	const int* x = (const int*) a;
	const int* y = (const int*) b;
	if (x[1] != y[1]) {
		return x[1] < y[1] ? -1 : 1;
	}
	return 0;
}

void prepare() {
	// 值相同的元素谁在前面都不影响答案（check 随版本单调，二分会落在同一数值的连续段里）
	std::qsort(arr + 1, n, sizeof(arr[0]), cmpByValue);
	root[1] = build(1, n);
	for (int i = 2; i <= n; i++) {
		root[i] = update(arr[i - 1][0], 1, n, root[i - 1]);
	}
}

bool check(int a, int b, int c, int d, int v) {
	initInfo();
	query(a, b, 1, n, root[v]);
	int best = info[1];
	initInfo();
	query(c, d, 1, n, root[v]);
	best += info[0];
	if (b + 1 <= c - 1) {
		initInfo();
		query(b + 1, c - 1, 1, n, root[v]);
		best += info[2];
	}
	return best >= 0;
}

int compute(int a, int b, int c, int d) {
	int left = 1, right = n, mid, ans = 0;
	while (left <= right) {
		mid = (left + right) / 2;
		if (check(a, b, c, d, mid)) {
			ans = arr[mid][1];
			left = mid + 1;
		} else {
			right = mid - 1;
		}
	}
	return ans;
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	std::cin >> n;
	for (int i = 1; i <= n; i++) {
		arr[i][0] = i;
		std::cin >> arr[i][1];
	}
	init();
	prepare();
	std::cin >> m;
	for (int i = 1, lastAns = 0; i <= m; i++) {
		std::cin >> ques[0];
		ques[0] = (ques[0] + lastAns) % n + 1;
		std::cin >> ques[1];
		ques[1] = (ques[1] + lastAns) % n + 1;
		std::cin >> ques[2];
		ques[2] = (ques[2] + lastAns) % n + 1;
		std::cin >> ques[3];
		ques[3] = (ques[3] + lastAns) % n + 1;
		std::sort(ques, ques + 4);
		lastAns = compute(ques[0], ques[1], ques[2], ques[3]);
		std::cout << lastAns << "\n";
	}
	return 0;
}

#endif