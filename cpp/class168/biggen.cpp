// class168 大数据生成器（只用于最大规模压测，不是题目的解）
// 用法：biggen.exe 1|2|3 [n] [m] > in.txt
//   1 : P3834   n m + n 个数 + m 行 l r k
//   2 : P1527   n q + n*n 矩阵 + q 行 a b c d k
//   3 : P3527   n m + m 个归属 + n 个需求 + k + k 行 l r num

#include <cstdio>
#include <cstdlib>

static unsigned long long s = 998244353ULL;

static unsigned int rnd() {
	s = s * 6364136223846793005ULL + 1442695040888963407ULL;
	return (unsigned int) (s >> 33);
}

static int rint(int lo, int hi) {
	return lo + (int) (rnd() % (unsigned int) (hi - lo + 1));
}

int main(int argc, char** argv) {
	int mode = argc > 1 ? atoi(argv[1]) : 1;
	if (mode == 1) {
		int n = argc > 2 ? atoi(argv[2]) : 200000;
		int m = argc > 3 ? atoi(argv[3]) : 200000;
		printf("%d %d\n", n, m);
		for (int i = 1; i <= n; i++) {
			printf("%d%c", rint(1, 1000000000), i == n ? '\n' : ' ');
		}
		for (int i = 1; i <= m; i++) {
			int l = rint(1, n), r = rint(1, n);
			if (l > r) {
				int t = l;
				l = r;
				r = t;
			}
			printf("%d %d %d\n", l, r, rint(1, r - l + 1));
		}
	} else if (mode == 2) {
		int n = argc > 2 ? atoi(argv[2]) : 500;
		int q = argc > 3 ? atoi(argv[3]) : 60000;
		printf("%d %d\n", n, q);
		for (int i = 1; i <= n; i++) {
			for (int j = 1; j <= n; j++) {
				printf("%d%c", rint(0, 1000000000), j == n ? '\n' : ' ');
			}
		}
		for (int i = 1; i <= q; i++) {
			int a = rint(1, n), c = rint(1, n);
			if (a > c) {
				int t = a;
				a = c;
				c = t;
			}
			int b = rint(1, n), d = rint(1, n);
			if (b > d) {
				int t = b;
				b = d;
				d = t;
			}
			printf("%d %d %d %d %d\n", a, b, c, d, rint(1, (c - a + 1) * (d - b + 1)));
		}
	} else {
		int n = argc > 2 ? atoi(argv[2]) : 300000;
		int m = argc > 3 ? atoi(argv[3]) : 300000;
		int k = argc > 4 ? atoi(argv[4]) : 300000;
		printf("%d %d\n", n, m);
		for (int i = 1; i <= m; i++) {
			printf("%d%c", rint(1, n), i == m ? '\n' : ' ');
		}
		for (int i = 1; i <= n; i++) {
			printf("%d%c", rint(1, 1000000000), i == n ? '\n' : ' ');
		}
		printf("%d\n", k);
		for (int i = 1; i <= k; i++) {
			// 一半正向区间、一半跨环区间，num 取到 1e9
			int l = rint(1, m), r = rint(1, m);
			if (i % 2 == 0 && r < l) {
				int t = l;
				l = r;
				r = t;
			}
			printf("%d %d %d\n", l, r, rint(1, 1000000000));
		}
	}
	return 0;
}