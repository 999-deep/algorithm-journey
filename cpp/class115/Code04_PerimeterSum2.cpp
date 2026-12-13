// ============================================================
// 第 115 集【扩展】线段树专题6-线段树与扫描线结合的题目  ·  Code04_PerimeterSum2
// 题目：矩形周长并(poj测试)
//   给定 n 个矩形，求并集的周长。
// 题目链接：http://poj.org/problem?id=1177
// 原文件  ：src/class115/Code04_PerimeterSum2.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_PerimeterSum2.cpp -o Code07
// 说明    ：ACM 模式，提交时把结构体名改成 Main 即可。
//           原 java 注释：poj 上的 java 版本较老，不支持 lambda 定义比较器，
//           所以需要自己定义比较器，除此之外没有区别。
//           C++ 里这段注释依然保留，比较器写成了嵌套结构体 LineComparator。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code04_PerimeterSum2 {

	// 原版是 10001：n = 5000 时 2n = 10000，若所有 y 值两两不同则 m = 10000，
	// prepare 里最后一句 vsort[m + 1] = vsort[m] 会写到下标 10001，越界。
	// 这里改成 10005 修掉这个隐患，其余逻辑与原版一致。
	static const int MAXN = 10005;

	inline static int rec[MAXN][4];

	// 原 Java 是 int[MAXN][4]；C++ 用 std::array 才能整体排序（原生二维数组不可赋值）
	inline static array<int, 4> line[MAXN];

	inline static int vsort[MAXN];

	inline static int length[MAXN << 2];

	inline static int cover[MAXN << 2];

	inline static int times[MAXN << 2];

	static int prepare(int n) {
		sort(vsort + 1, vsort + n + 1);
		int m = 1;
		for (int i = 2; i <= n; i++) {
			if (vsort[m] != vsort[i]) {
				vsort[++m] = vsort[i];
			}
		}
		vsort[m + 1] = vsort[m];
		return m;
	}

	static int rank(int n, int num) {
		int ans = 0;
		int l = 1, r = n, mid;
		while (l <= r) {
			mid = (l + r) >> 1;
			if (vsort[mid] >= num) {
				ans = mid;
				r = mid - 1;
			} else {
				l = mid + 1;
			}
		}
		return ans;
	}

private:
	static void build(int l, int r, int i) {
		if (l < r) {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
		}
		length[i] = vsort[r + 1] - vsort[l];
		times[i] = 0;
		cover[i] = 0;
	}

public:
	static void up(int l, int r, int i) {
		if (times[i] > 0) {
			cover[i] = length[i];
		} else if (l == r) {
			// 叶节点直接设置cover不需要下层信息
			cover[i] = 0;
		} else {
			cover[i] = cover[i << 1] + cover[i << 1 | 1];
		}
	}

private:
	static void add(int jobl, int jobr, int jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			times[i] += jobv;
		} else {
			int mid = (l + r) >> 1;
			if (jobl <= mid) {
				add(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
		}
		up(l, r, i);
	}

public:
	static long long compute(int n) {
		return scanY(n) + scanX(n);
	}

	static long long scanY(int n) {
		for (int i = 1, j = 1 + n, x1, y1, x2, y2; i <= n; i++, j++) {
			x1 = rec[i][0]; y1 = rec[i][1]; x2 = rec[i][2]; y2 = rec[i][3];
			vsort[i] = y1; vsort[j] = y2;
			line[i][0] = x1; line[i][1] = y1; line[i][2] = y2; line[i][3] = 1;
			line[j][0] = x2; line[j][1] = y1; line[j][2] = y2; line[j][3] = -1;
		}
		return scan(n << 1);
	}

	static long long scanX(int n) {
		for (int i = 1, j = 1 + n, x1, y1, x2, y2; i <= n; i++, j++) {
			x1 = rec[i][0]; y1 = rec[i][1]; x2 = rec[i][2]; y2 = rec[i][3];
			vsort[i] = x1; vsort[j] = x2;
			line[i][0] = y1; line[i][1] = x1; line[i][2] = x2; line[i][3] = 1;
			line[j][0] = y2; line[j][1] = x1; line[j][2] = x2; line[j][3] = -1;
		}
		return scan(n << 1);
	}

	static long long scan(int n) {
		int m = prepare(n);
		build(1, m, 1);
		sort(line + 1, line + n + 1, LineComparator());
		long long ans = 0;
		for (int i = 1, pre; i <= n; i++) {
			pre = cover[1];
			add(rank(m, line[i][1]), rank(m, line[i][2]) - 1, line[i][3], 1, m, 1);
			ans += abs(cover[1] - pre);
		}
		return ans;
	}

	// 这里有个坑
	// 在排序时，如果同一个位置的扫描线有多条，也就是a[0] == b[0]时
	// 应该先处理区间覆盖+1的扫描线，然后再处理区间覆盖-1的扫描线
	// 不然投影长度会频繁变化，导致答案错误
	// 不过测试数据并没有安排这方面的测试
	// poj上的java版本较老，不支持lamda表达式定义比较器
	// 需要自己定义比较器，除此之外没有区别
	struct LineComparator {
		bool operator()(const array<int, 4>& a, const array<int, 4>& b) const {
			return a[0] != b[0] ? (a[0] < b[0]) : (a[3] > b[3]);
		}
	};

// 为了对拍：main 里的完整输入输出逻辑收进成员函数 solve()，main 只负责调用。
	// 这样 tests.cpp（#define NO_MAIN）也能测到真正的读写流程。
	static void solve() {
		ios::sync_with_stdio(false);
		cin.tie(nullptr);
		int n;
		cin >> n;
		for (int i = 1; i <= n; i++) {
			cin >> rec[i][0];
			cin >> rec[i][1];
			cin >> rec[i][2];
			cin >> rec[i][3];
		}
		cout << compute(n) << "\n";
	}

};

#ifndef NO_MAIN
int main() {
	Code04_PerimeterSum2::solve();
	return 0;
}
#endif