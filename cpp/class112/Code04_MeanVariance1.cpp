// ============================================================
// 第 112 集【扩展】线段树专题3-线段树维护更多类型的信息  ·  Code04_MeanVariance1
// 题目：平均数和方差（洛谷 P1471）
//   区间加一个 double，查询区间平均数、查询区间方差。
// 题目链接：https://www.luogu.com.cn/problem/P1471
// 原文件  ：src/class112/Code04_MeanVariance1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_MeanVariance1.cpp -o Code04
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 平均数和方差
// 给定一个长度为n的数组arr，操作分为三种类型，一共调用m次
// 操作 1 l r : arr数组中[l, r]范围上每个数字加上k，k为double类型
// 操作 2 l r : 查询arr数组中[l, r]范围上所有数字的平均数，返回double类型
// 操作 3 l r : 查询arr数组中[l, r]范围上所有数字的方差，返回double类型
// 测试链接 : https://www.luogu.com.cn/problem/P1471
// 如下实现是正确的，但是洛谷平台对空间卡的很严，只有使用C++能全部通过
// C++版本就是本节代码中的Code04_MeanVariance2文件
// C++版本和java版本逻辑完全一样，但只有C++版本可以通过所有测试用例
// java的版本就是无法完全通过，空间会超过限制，主要是IO空间占用大
// 这是洛谷平台没有照顾各种语言的实现所导致的
// 在真正笔试、比赛时，一定是兼顾各种语言的，该实现是一定正确的

struct Code04_MeanVariance1 {

	public:
	static const int MAXN = 100001;

	inline static double arr[MAXN];

	// 区间累加和
	inline static double sum1[MAXN << 2];

	// 区间平方和
	inline static double sum2[MAXN << 2];

	// 懒更新信息(范围内每个数字增加多少)
	inline static double addv[MAXN << 2];

	static void up(int i) {
		sum1[i] = sum1[i << 1] + sum1[i << 1 | 1];
		sum2[i] = sum2[i << 1] + sum2[i << 1 | 1];
	}

	static void down(int i, int ln, int rn) {
		if (addv[i] != 0) {
			lazy(i << 1, addv[i], ln);
			lazy(i << 1 | 1, addv[i], rn);
			addv[i] = 0;
		}
	}

	// 每个数 +v，平方和增加 2*v*原和 + v*v*n
	static void lazy(int i, double v, int n) {
		sum2[i] += sum1[i] * v * 2 + v * v * n;
		sum1[i] += v * n;
		addv[i] += v;
	}

	static void build(int l, int r, int i) {
		if (l == r) {
			sum1[i] = arr[l];
			sum2[i] = arr[l] * arr[l];
		} else {
			int mid = (l + r) >> 1;
			build(l, mid, i << 1);
			build(mid + 1, r, i << 1 | 1);
			up(i);
		}
		addv[i] = 0;
	}

	static void add(int jobl, int jobr, double jobv, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			lazy(i, jobv, r - l + 1);
		} else {
			int mid = (l + r) >> 1;
			down(i, mid - l + 1, r - mid);
			if (jobl <= mid) {
				add(jobl, jobr, jobv, l, mid, i << 1);
			}
			if (jobr > mid) {
				add(jobl, jobr, jobv, mid + 1, r, i << 1 | 1);
			}
			up(i);
		}
	}

	static double query(double* sum, int jobl, int jobr, int l, int r, int i) {
		if (jobl <= l && r <= jobr) {
			return sum[i];
		}
		int mid = (l + r) >> 1;
		down(i, mid - l + 1, r - mid);
		double ans = 0;
		if (jobl <= mid) {
			ans += query(sum, jobl, jobr, l, mid, i << 1);
		}
		if (jobr > mid) {
			ans += query(sum, jobl, jobr, mid + 1, r, i << 1 | 1);
		}
		return ans;
	}

	// Kattio类IO效率很好，但还是不如StreamTokenizer
	// 只有StreamTokenizer无法正确处理时，才考虑使用这个类
	// 参考链接 : https://oi-wiki.org/lang/java-pro/
	struct Kattio {

		istream* r;
		istringstream st;
		string line;
		string tok;

		Kattio(istream& i) : r(&i) {}

		string next() {
			while (true) {
				if (st >> tok) {
					return tok;
				}
				if (!getline(*r, line)) {
					return string();
				}
				st.clear();
				st.str(line);
			}
		}

		int nextInt() {
			string s = next();
			return s.empty() ? 0 : stoi(s);
		}

		double nextDouble() {
			string s = next();
			return s.empty() ? 0.0 : stod(s);
		}

		long long nextLong() {
			string s = next();
			return s.empty() ? 0LL : stoll(s);
		}
	};
};

#ifndef NO_MAIN
int main() {
	Code04_MeanVariance1::Kattio io(cin);
	int n = io.nextInt();
	int m = io.nextInt();
	for (int i = 1; i <= n; i++) {
		Code04_MeanVariance1::arr[i] = io.nextDouble();
	}
	Code04_MeanVariance1::build(1, n, 1);
	double jobv;
	for (int i = 1, op, jobl, jobr; i <= m; i++) {
		op = io.nextInt();
		if (op == 1) {
			jobl = io.nextInt();
			jobr = io.nextInt();
			jobv = io.nextDouble();
			Code04_MeanVariance1::add(jobl, jobr, jobv, 1, n, 1);
		} else if (op == 2) {
			jobl = io.nextInt();
			jobr = io.nextInt();
			double ans = Code04_MeanVariance1::query(Code04_MeanVariance1::sum1, jobl, jobr, 1, n, 1) / (jobr - jobl + 1);
			printf("%.4f\n", ans);
		} else {
			jobl = io.nextInt();
			jobr = io.nextInt();
			double a = Code04_MeanVariance1::query(Code04_MeanVariance1::sum1, jobl, jobr, 1, n, 1);
			double b = Code04_MeanVariance1::query(Code04_MeanVariance1::sum2, jobl, jobr, 1, n, 1);
			double size = jobr - jobl + 1;
			double ans = b / size - (a / size) * (a / size);
			printf("%.4f\n", ans);
		}
	}
	return 0;
}
#endif