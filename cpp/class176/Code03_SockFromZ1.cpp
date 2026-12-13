// 小Z的袜子，java版
// 给定一个长度为n的数组arr，一共有m条查询，格式如下
// 查询 l r : arr[l..r]范围上，随机选不同位置的两个数，打印数值相同的概率
//            概率用分数的形式表达，并且约分到最简的形式
// 1 <= n、m、arr[i] <= 5 * 10^4
// 测试链接 : https://www.luogu.com.cn/problem/P1494
// java实现的逻辑一定是正确的，但是本题卡常，无法通过所有测试用例
// 想通过用C++实现，本节课Code03_SockFromZ2文件就是C++的实现
// 两个版本的逻辑完全一样，C++版本可以通过所有测试
//
// C++ 移植说明：
// 1）static 字段改 struct 内 inline static，Comparator 改静态函数
// 2）FastReader 用 fread 手写，printf 输出 %lld/%lld
// 3）sum 与 ans1/ans2 都是 long long，和原 Java 一致

#include <cstdio>
#include <algorithm>
#include <cmath>

struct Code03_SockFromZ1 {

	inline static const int MAXN = 50001;

	struct Query {
		int l, r, id;
	};

	inline static int n, m;
	inline static int arr[MAXN];
	inline static Query query[MAXN];

	inline static int bi[MAXN];
	inline static int cnt[MAXN];
	inline static long long sum = 0;

	// 每个查询的分子的值
	inline static long long ans1[MAXN];
	// 每个查询的分母的值
	inline static long long ans2[MAXN];

	static bool QueryCmp(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		return a.r < b.r;
	}

	static long long gcd(long long a, long long b) {
		return b == 0 ? a : gcd(b, a % b);
	}

	static void del(int num) {
		sum -= cnt[num] * cnt[num];
		cnt[num]--;
		sum += cnt[num] * cnt[num];
	}

	static void add(int num) {
		sum -= cnt[num] * cnt[num];
		cnt[num]++;
		sum += cnt[num] * cnt[num];
	}

	static void prepare() {
		int blen = (int) std::sqrt(n);
		for (int i = 1; i <= n; i++) {
			bi[i] = (i - 1) / blen + 1;
		}
		std::sort(query + 1, query + m + 1, QueryCmp);
	}

	static void compute() {
		int winl = 1, winr = 0;
		for (int i = 1; i <= m; i++) {
			int jobl = query[i].l;
			int jobr = query[i].r;
			int id = query[i].id;
			while (winl > jobl) {
				add(arr[--winl]);
			}
			while (winr < jobr) {
				add(arr[++winr]);
			}
			while (winl < jobl) {
				del(arr[winl++]);
			}
			while (winr > jobr) {
				del(arr[winr--]);
			}
			if (jobl == jobr) {
				ans1[id] = 0;
				ans2[id] = 1;
			} else {
				ans1[id] = sum - (jobr - jobl + 1);
				ans2[id] = 1LL * (jobr - jobl + 1) * (jobr - jobl);
				long long g = gcd(ans1[id], ans2[id]);
				ans1[id] /= g;
				ans2[id] /= g;
			}
		}
	}

	// 读写工具类
	struct FastReader {
		inline static const int SZ = 1 << 16;
		int idx = 0, len = 0;
		char buf[SZ];

		int readByte() {
			if (idx >= len) {
				len = (int) std::fread(buf, 1, SZ, stdin);
				idx = 0;
				if (len <= 0) {
					return -1;
				}
			}
			return (unsigned char) buf[idx++];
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

	static void mainIO() {
		FastReader in;
		n = in.nextInt();
		m = in.nextInt();
		for (int i = 1; i <= n; i++) {
			arr[i] = in.nextInt();
		}
		for (int i = 1; i <= m; i++) {
			query[i].l = in.nextInt();
			query[i].r = in.nextInt();
			query[i].id = i;
		}
		prepare();
		compute();
		for (int i = 1; i <= m; i++) {
			printf("%lld/%lld\n", ans1[i], ans2[i]);
		}
	}

};

#ifndef NO_MAIN

int main() {
	Code03_SockFromZ1::mainIO();
	return 0;
}

#endif
