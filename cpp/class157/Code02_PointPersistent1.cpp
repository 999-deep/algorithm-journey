// ============================================================
// 第 157 集【挺难】可持久化线段树和标记永久化  ·  Code02_PointPersistent1
// 题目：单点修改的可持久化线段树模版题2（洛谷 P3834，区间第 k 小 / 主席树）
//   长度为 n 的数组 arr，下标 1~n；m 条查询 l r k，打印 arr[l..r] 中第 k 小的数字。
//   1 <= n, m <= 2 * 10^5，0 <= arr[i] <= 10^9
// 题目链接：https://www.luogu.com.cn/problem/P3834
// 原文件  ：src/class157/Code02_PointPersistent1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code02_PointPersistent1.cpp -o Code02
// 提交时把结构体名改成 Main（原 java 注释也是这么写）
// ============================================================
#include <cstdio>
#include <algorithm>

// 单点修改的可持久化线段树模版题2，java版
// 给定一个长度为n的数组arr，下标1~n，一共有m条查询
// 每条查询 l r k : 打印arr[l..r]中第k小的数字
// 1 <= n、m <= 2 * 10^5
// 0 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3834
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例

// C++ 移植说明：
// 1) 原 Java 的类改成 struct，类名、方法名、变量名、中文注释原样保留，字段全部 public；
// 2) 原 Java 的数组名 left / right / size，在 C++ 里分别与 std::left、std::right、std::size 重名，
//    改成 ls / rs / siz（同名字符串在下方全部同步）；
// 3) static 数组不在算法函数里 memset：prepare() 只做离散化 + 建树，节点计数在 init() 里清零，
//    solve() 开头显式调用 init()；
// 4) 原 Java 用 StreamTokenizer，C++ 用 std::sort + 快速读入 + printf 输出。
struct Code02_PointPersistent1 {

	static const int MAXN = 200001;

	static const int MAXT = MAXN * 22;

	static inline int n, m, s;

	// 原始数组
	static inline int arr[MAXN];

	// 收集权值排序并且去重做离散化
	static inline int sorted[MAXN];

	// 可持久化线段树需要
	// root[i] : 插入arr[i]之后形成新版本的线段树，记录头节点编号
	// 0号版本的线段树代表一个数字也没有时，每种名次的数字出现的次数
	// i号版本的线段树代表arr[1..i]范围内，每种名次的数字出现的次数
	static inline int root[MAXN];

	// 原 Java 的 left[]，改成 ls[]（原因见文件头移植说明 2）
	static inline int ls[MAXT];

	// 原 Java 的 right[]，改成 rs[]
	static inline int rs[MAXT];

	// 排名范围内收集了多少个数字（原 Java 名 size，与 std::size 重名，改成 siz）
	static inline int siz[MAXT];

	static inline int cnt;

	// 统一初始化入口：静态数组只需要把节点计数清零（数组内容用到时才写）
	static void init() {
		cnt = 0;
	}

	// 返回num在所有值中排名多少
	static int kth(int num) {
		int left = 1, right = s, mid, ans = 0;
		while (left <= right) {
			mid = (left + right) / 2;
			if (sorted[mid] <= num) {
				ans = mid;
				left = mid + 1;
			} else {
				right = mid - 1;
			}
		}
		return ans;
	}

	// 排名范围l~r，建立线段树，返回头节点编号
	static int build(int l, int r) {
		int rt = ++cnt;
		siz[rt] = 0;
		if (l < r) {
			int mid = (l + r) / 2;
			ls[rt] = build(l, mid);
			rs[rt] = build(mid + 1, r);
		}
		return rt;
	}

	// 排名范围l~r，信息在i号节点，增加一个排名为jobi的数字
	// 返回新的头节点编号
	static int insert(int jobi, int l, int r, int i) {
		int rt = ++cnt;
		ls[rt] = ls[i];
		rs[rt] = rs[i];
		siz[rt] = siz[i] + 1;
		if (l < r) {
			int mid = (l + r) / 2;
			if (jobi <= mid) {
				ls[rt] = insert(jobi, l, mid, ls[rt]);
			} else {
				rs[rt] = insert(jobi, mid + 1, r, rs[rt]);
			}
		}
		return rt;
	}

	// 排名范围l~r，老版本信息在u号节点，新版本信息在v号节点
	// 返回，第jobk小的数字，排名多少
	static int query(int jobk, int l, int r, int u, int v) {
		if (l == r) {
			return l;
		}
		int lsize = siz[ls[v]] - siz[ls[u]];
		int mid = (l + r) / 2;
		if (lsize >= jobk) {
			return query(jobk, l, mid, ls[u], ls[v]);
		} else {
			return query(jobk - lsize, mid + 1, r, rs[u], rs[v]);
		}
	}

	// 权值做离散化并且去重 + 生成各版本的线段树
	static void prepare() {
		cnt = 0;
		for (int i = 1; i <= n; i++) {
			sorted[i] = arr[i];
		}
		// 原 Java：Arrays.sort(sorted, 1, n + 1);（左闭右开）
		std::sort(sorted + 1, sorted + n + 1);
		s = 1;
		for (int i = 2; i <= n; i++) {
			if (sorted[s] != sorted[i]) {
				sorted[++s] = sorted[i];
			}
		}
		root[0] = build(1, s);
		for (int i = 1, x; i <= n; i++) {
			x = kth(arr[i]);
			root[i] = insert(x, 1, s, root[i - 1]);
		}
	}

	static void solve() {
		// 原 Java 是 BufferedReader + StreamTokenizer，这里用 scanf 风格的快速读入
		n = readInt();
		m = readInt();
		for (int i = 1; i <= n; i++) {
			arr[i] = readInt();
		}
		prepare();
		for (int i = 1, l, r, k, rank; i <= m; i++) {
			l = readInt();
			r = readInt();
			k = readInt();
			rank = query(k, 1, s, root[l - 1], root[r]);
			printf("%d\n", sorted[rank]);
		}
	}

	// 读入一个 int（原 Java 的 StreamTokenizer 等价物）
	static int readInt() {
		int b = getchar();
		while (b != EOF && b != '-' && (b < '0' || b > '9')) {
			b = getchar();
		}
		bool negative = false;
		if (b == '-') {
			negative = true;
			b = getchar();
		}
		int val = 0;
		while (b >= '0' && b <= '9') {
			val = val * 10 + (b - '0');
			b = getchar();
		}
		return negative ? -val : val;
	}
};

#ifndef NO_MAIN
int main() {
	Code02_PointPersistent1::init();
	Code02_PointPersistent1::solve();
	return 0;
}
#endif