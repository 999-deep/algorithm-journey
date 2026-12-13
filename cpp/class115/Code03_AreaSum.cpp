// ============================================================
// 第 115 集【扩展】线段树专题6-线段树与扫描线结合的题目  ·  Code03_AreaSum
// 题目：矩形面积并
//   给定 n 个矩形的左下角、右上角，求并集面积。
// 题目链接：https://www.luogu.com.cn/problem/P5490
// 原文件  ：src/class115/Code03_AreaSum.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_AreaSum.cpp -o Code05
// 说明    ：ACM 模式，提交时把结构体名改成 Main 即可。
//           原 java 注释：这是输入输出处理效率很高的写法。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code03_AreaSum {

	// 原版是 200001：n = 1e5 时 2n = 200000，若所有 y 值两两不同则 m = 200000，
	// prepare 里最后一句 ysort[m + 1] = ysort[m] 会写到下标 200001，越界。
	// 这里改成 200005 修掉这个隐患，其余逻辑与原版一致。
	static const int MAXN = 200005;

	inline static int rec[MAXN][4];

	// 原 Java 是 int[MAXN][4]；C++ 用 std::array 才能整体排序（原生二维数组不可赋值）
	inline static array<int, 4> line[MAXN];

	inline static int ysort[MAXN];

	// 线段树某范围总长度
	inline static int length[MAXN << 2];

	// 线段树某范围覆盖长度
	inline static int cover[MAXN << 2];

	// 线段树某范围覆盖次数
	inline static int times[MAXN << 2];

	static int prepare(int n) {
		sort(ysort + 1, ysort + n + 1);
		int m = 1;
		for (int i = 2; i <= n; i++) {
			if (ysort[m] != ysort[i]) {
				ysort[++m] = ysort[i];
			}
		}
		ysort[m + 1] = ysort[m];
		return m;
	}

	static int rank(int n, int num) {
		int ans = 0;
		int l = 1, r = n, mid;
		while (l <= r) {
			mid = (l + r) >> 1;
			if (ysort[mid] >= num) {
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
		length[i] = ysort[r + 1] - ysort[l];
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

	// 这个题的特殊性在于
	// 1) 查询操作永远查的是整个范围，不会有小范围的查询，每次都返回cover[1]
	// 2) 增加操作之后，后续一定会有等规模的减少操作
	// 根据以上两点分析出不需要懒更新机制
	// 首先当一次修改完成从下往上返回时，up方法能保证最上方的cover[1]是修改正确的
	// 同时任何一次增加操作所涉及的线段树范围，后续一定能被等规模的减少操作取消掉
	// 课上重点图解这个特殊性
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
		for (int i = 1, j = 1 + n, x1, y1, x2, y2; i <= n; i++, j++) {
			x1 = rec[i][0]; y1 = rec[i][1]; x2 = rec[i][2]; y2 = rec[i][3];
			ysort[i] = y1; ysort[j] = y2;
			line[i][0] = x1; line[i][1] = y1; line[i][2] = y2; line[i][3] = 1;
			line[j][0] = x2; line[j][1] = y1; line[j][2] = y2; line[j][3] = -1;
		}
		n <<= 1;
		int m = prepare(n);
		build(1, m, 1);
		sort(line + 1, line + n + 1, [](const array<int, 4>& a, const array<int, 4>& b) {
			return a[0] < b[0];
		});
		long long ans = 0;
		for (int i = 1, pre = 0; i <= n; i++) {
			ans += (long long) cover[1] * (line[i][0] - pre);
			pre = line[i][0];
			add(rank(m, line[i][1]), rank(m, line[i][2]) - 1, line[i][3], 1, m, 1);
		}
		return ans;
	}

// 为了对拍：main 里的完整输入输出逻辑收进成员函数 solve()，main 只负责调用。
	// 这样 tests.cpp（#define NO_MAIN）也能测到真正的读写流程。
	static void solve() {
		ios::sync_with_stdio(false);
		cin.tie(nullptr);
		int n;
		cin >> n;
		for (int i = 1; i <= n; i++) {
			// 左下角下标
			cin >> rec[i][0];
			cin >> rec[i][1];
			// 右上角下标
			cin >> rec[i][2];
			cin >> rec[i][3];
		}
		cout << compute(n) << "\n";
	}

};

#ifndef NO_MAIN
int main() {
	Code03_AreaSum::solve();
	return 0;
}
#endif