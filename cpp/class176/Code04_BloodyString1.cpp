// 大爷的字符串题，java版
// 给定一个长度为n的数组arr，一共有m条查询，格式如下
// 查询 l r : arr[l..r]范围上，众数出现了几次，打印次数的相反数
// 1 <= n、m <= 2 * 10^5
// 1 <= arr[i] <= 10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3709
//
// C++ 移植说明：
// 1）static 字段改 struct 内 inline static
// 2）先离散化到 1..len，再跑普通莫队；kth 用左闭右闭二分
// 3）Comparator 改静态函数，FastReader 用 fread 手写

#include <cstdio>
#include <algorithm>
#include <cmath>

struct Code04_BloodyString1 {

	inline static const int MAXN = 200001;

	struct Query {
		int l, r, id;
	};

	inline static int n, m;
	inline static int arr[MAXN];
	inline static int sorted[MAXN];
	inline static Query query[MAXN];
	inline static int bi[MAXN];

	// cnt1[i] = j，表示窗口内，数字i出现了j次
	// cnt2[i] = j，表示窗口内，出现了i次的数，有j种
	// maxCnt，表示窗口内，众数的次数
	inline static int cnt1[MAXN];
	inline static int cnt2[MAXN];
	inline static int maxCnt = 0;

	inline static int ans[MAXN];

	static bool QueryCmp(const Query &a, const Query &b) {
		if (bi[a.l] != bi[b.l]) {
			return bi[a.l] < bi[b.l];
		}
		return a.r < b.r;
	}

	static int kth(int len, int num) {
		int left = 1, right = len, mid, ret = 0;
		while (left <= right) {
			mid = (left + right) >> 1;
			if (sorted[mid] <= num) {
				ret = mid;
				left = mid + 1;
			} else {
				right = mid - 1;
			}
		}
		return ret;
	}

	static void del(int num) {
		if (cnt1[num] == maxCnt && cnt2[cnt1[num]] == 1) {
			maxCnt--;
		}
		cnt2[cnt1[num]]--;
		cnt1[num]--;
		cnt2[cnt1[num]]++;
	}

	static void add(int num) {
		cnt2[cnt1[num]]--;
		cnt1[num]++;
		cnt2[cnt1[num]]++;
		maxCnt = std::max(maxCnt, cnt1[num]);
	}

	static void prepare() {
		for (int i = 1; i <= n; i++) {
			sorted[i] = arr[i];
		}
		std::sort(sorted + 1, sorted + n + 1);
		int len = 1;
		for (int i = 2; i <= n; i++) {
			if (sorted[len] != sorted[i]) {
				sorted[++len] = sorted[i];
			}
		}
		for (int i = 1; i <= n; i++) {
			arr[i] = kth(len, arr[i]);
		}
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
			ans[query[i].id] = maxCnt;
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
			printf("%d\n", -ans[i]);
		}
	}

};

#ifndef NO_MAIN

int main() {
	Code04_BloodyString1::mainIO();
	return 0;
}

#endif
