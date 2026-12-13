// class176 莫队专题 自测：
// 直接 #define NO_MAIN 后 include 16 个实现，对拍“1”和“2”两个版本，
// 每题都用随机小数据 + 暴力，覆盖带修题的“按时间重放”暴力。
#define NO_MAIN

#include <cstdio>
#include <cstring>
#include <algorithm>
#include <vector>
#include <random>

#include "Code01_MoAlgorithm1.cpp"
#include "Code01_MoAlgorithm2.cpp"
#include "Code02_QueryFromB1.cpp"
#include "Code02_QueryFromB2.cpp"
#include "Code03_SockFromZ1.cpp"
#include "Code03_SockFromZ2.cpp"
#include "Code04_BloodyString1.cpp"
#include "Code04_BloodyString2.cpp"
#include "Code05_XorSequence1.cpp"
#include "Code05_XorSequence2.cpp"
#include "Code06_MoWithModify1.cpp"
#include "Code06_MoWithModify2.cpp"
#include "Code07_UniqueNumbers1.cpp"
#include "Code07_UniqueNumbers2.cpp"
#include "Code08_MachineLearning1.cpp"
#include "Code08_MachineLearning2.cpp"

static int rndInt(std::mt19937 &rng, int lo, int hi) {
	return lo + (int) (rng() % (unsigned) (hi - lo + 1));
}

// ---------- Code01 区间不同数个数 ----------
template <class T>
static bool checkCode01(std::mt19937 &rng) {
	for (int rep = 0; rep < 100; rep++) {
		int n = rndInt(rng, 1, 30);
		int m = rndInt(rng, 1, 30);
		int maxv = rndInt(rng, 1, 5);
		std::vector<int> a(n + 1);
		T::n = n;
		T::q = m;
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(rng, 1, maxv);
			T::arr[i] = a[i];
		}
		std::vector<int> ql(m + 1), qr(m + 1);
		for (int i = 1; i <= m; i++) {
			int l = rndInt(rng, 1, n);
			int r = rndInt(rng, 1, n);
			if (l > r) {
				std::swap(l, r);
			}
			ql[i] = l;
			qr[i] = r;
			T::query[i].l = l;
			T::query[i].r = r;
			T::query[i].id = i;
		}
		for (int v = 0; v <= maxv; v++) {
			T::cnt[v] = 0;
		}
		T::kind = 0;
		T::prepare();
		T::compute();
		for (int i = 1; i <= m; i++) {
			std::vector<int> c(maxv + 1, 0);
			int seen = 0;
			for (int j = ql[i]; j <= qr[i]; j++) {
				if (c[a[j]]++ == 0) {
					seen++;
				}
			}
			if (T::ans[i] != seen) {
				printf("Code01 mismatch n=%d m=%d query=%d got=%d want=%d\n",
						n, m, i, T::ans[i], seen);
				return false;
			}
		}
	}
	return true;
}

// ---------- Code02 区间 出现次数平方和 ----------
template <class T>
static bool checkCode02(std::mt19937 &rng) {
	for (int rep = 0; rep < 100; rep++) {
		int n = rndInt(rng, 1, 30);
		int m = rndInt(rng, 1, 30);
		int k = rndInt(rng, 1, 6);
		std::vector<int> a(n + 1);
		T::n = n;
		T::m = m;
		T::k = k;
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(rng, 1, k);
			T::arr[i] = a[i];
		}
		std::vector<int> ql(m + 1), qr(m + 1);
		for (int i = 1; i <= m; i++) {
			int l = rndInt(rng, 1, n);
			int r = rndInt(rng, 1, n);
			if (l > r) {
				std::swap(l, r);
			}
			ql[i] = l;
			qr[i] = r;
			T::query[i].l = l;
			T::query[i].r = r;
			T::query[i].id = i;
		}
		memset(T::cnt, 0, sizeof(T::cnt));
		T::sum = 0;
		T::prepare();
		T::compute();
		for (int i = 1; i <= m; i++) {
			std::vector<int> c(k + 1, 0);
			for (int j = ql[i]; j <= qr[i]; j++) {
				c[a[j]]++;
			}
			int want = 0;
			for (int v = 1; v <= k; v++) {
				want += c[v] * c[v];
			}
			if (T::ans[i] != want) {
				printf("Code02 mismatch n=%d m=%d query=%d got=%d want=%d\n",
						n, m, i, T::ans[i], want);
				return false;
			}
		}
	}
	return true;
}

// ---------- Code03 概率约分 ----------
template <class T>
static bool checkCode03(std::mt19937 &rng) {
	for (int rep = 0; rep < 100; rep++) {
		int n = rndInt(rng, 1, 30);
		int m = rndInt(rng, 1, 30);
		int maxv = rndInt(rng, 1, 5);
		std::vector<int> a(n + 1);
		T::n = n;
		T::m = m;
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(rng, 1, maxv);
			T::arr[i] = a[i];
		}
		std::vector<int> ql(m + 1), qr(m + 1);
		for (int i = 1; i <= m; i++) {
			int l = rndInt(rng, 1, n);
			int r = rndInt(rng, 1, n);
			if (l > r) {
				std::swap(l, r);
			}
			ql[i] = l;
			qr[i] = r;
			T::query[i].l = l;
			T::query[i].r = r;
			T::query[i].id = i;
		}
		memset(T::cnt, 0, sizeof(T::cnt));
		T::sum = 0;
		T::prepare();
		T::compute();
		for (int i = 1; i <= m; i++) {
			int len = qr[i] - ql[i] + 1;
			long long num = 0;
			std::vector<int> c(maxv + 1, 0);
			for (int j = ql[i]; j <= qr[i]; j++) {
				c[a[j]]++;
			}
			for (int v = 1; v <= maxv; v++) {
				num += 1LL * c[v] * (c[v] - 1) / 2;
			}
			long long den = 1LL * len * (len - 1) / 2;
			// 与暴力值交叉相乘比较
			if (T::ans1[i] * den != num * T::ans2[i]) {
				printf("Code03 mismatch n=%d m=%d query=%d got=%lld/%lld want=%lld/%lld\n",
						n, m, i, T::ans1[i], T::ans2[i], num, den);
				return false;
			}
		}
	}
	return true;
}

// ---------- Code04 区间众数出现次数（输出相反数） ----------
template <class T>
static bool checkCode04(std::mt19937 &rng) {
	for (int rep = 0; rep < 100; rep++) {
		int n = rndInt(rng, 1, 30);
		int m = rndInt(rng, 1, 30);
		int maxv = rndInt(rng, 1, 6);
		std::vector<int> a(n + 1);
		T::n = n;
		T::m = m;
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(rng, 1, maxv);
			T::arr[i] = a[i];
		}
		std::vector<int> ql(m + 1), qr(m + 1);
		for (int i = 1; i <= m; i++) {
			int l = rndInt(rng, 1, n);
			int r = rndInt(rng, 1, n);
			if (l > r) {
				std::swap(l, r);
			}
			ql[i] = l;
			qr[i] = r;
			T::query[i].l = l;
			T::query[i].r = r;
			T::query[i].id = i;
		}
		memset(T::cnt1, 0, sizeof(T::cnt1));
		memset(T::cnt2, 0, sizeof(T::cnt2));
		T::maxCnt = 0;
		T::prepare();
		T::compute();
		for (int i = 1; i <= m; i++) {
			std::vector<int> c(maxv + 1, 0);
			int want = 0;
			for (int j = ql[i]; j <= qr[i]; j++) {
				want = std::max(want, ++c[a[j]]);
			}
			if (T::ans[i] != want) {
				printf("Code04 mismatch n=%d m=%d query=%d got=%d want=%d\n",
						n, m, i, T::ans[i], want);
				return false;
			}
		}
	}
	return true;
}

// ---------- Code05 区间异或和为k的子数组个数 ----------
template <class T>
static bool checkCode05(std::mt19937 &rng) {
	for (int rep = 0; rep < 100; rep++) {
		int n = rndInt(rng, 1, 30);
		int m = rndInt(rng, 1, 30);
		int k = rndInt(rng, 0, 15);
		std::vector<int> a(n + 1);
		T::n = n;
		T::m = m;
		T::k = k;
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(rng, 0, 15);
			T::arr[i] = a[i];
		}
		std::vector<int> ql(m + 1), qr(m + 1);
		for (int i = 1; i <= m; i++) {
			int l = rndInt(rng, 1, n);
			int r = rndInt(rng, 1, n);
			if (l > r) {
				std::swap(l, r);
			}
			ql[i] = l;
			qr[i] = r;
			T::query[i].l = l;
			T::query[i].r = r;
			T::query[i].id = i;
		}
		memset(T::cnt, 0, sizeof(T::cnt));
		T::num = 0;
		T::prepare();
		T::compute();
		for (int i = 1; i <= m; i++) {
			long long want = 0;
			for (int x = ql[i]; x <= qr[i]; x++) {
				int cur = 0;
				for (int y = x; y <= qr[i]; y++) {
					cur ^= a[y];
					if (cur == k) {
						want++;
					}
				}
			}
			if (T::ans[i] != want) {
				printf("Code05 mismatch n=%d m=%d k=%d query=%d(%d,%d) got=%lld want=%lld\n",
						n, m, k, i, ql[i], qr[i], T::ans[i], want);
				return false;
			}
		}
	}
	return true;
}

// ---------- Code06 带修：区间不同数个数 ----------
template <class T>
static bool checkCode06(std::mt19937 &rng) {
	for (int rep = 0; rep < 100; rep++) {
		int n = rndInt(rng, 1, 20);
		int maxv = rndInt(rng, 1, 5);
		int ops = rndInt(rng, 1, 40);
		std::vector<int> a(n + 1), cur(n + 1);
		T::n = n;
		T::m = ops;
		T::cntq = 0;
		T::cntu = 0;
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(rng, 1, maxv);
			cur[i] = a[i];
			T::arr[i] = a[i];
		}
		std::vector<int> want;
		for (int i = 1; i <= ops; i++) {
			if (rndInt(rng, 0, 1) == 0) {
				int l = rndInt(rng, 1, n);
				int r = rndInt(rng, 1, n);
				if (l > r) {
					std::swap(l, r);
				}
				std::vector<int> c(maxv + 1, 0);
				int seen = 0;
				for (int j = l; j <= r; j++) {
					if (c[cur[j]]++ == 0) {
						seen++;
					}
				}
				want.push_back(seen);
				T::cntq++;
				T::query[T::cntq].l = l;
				T::query[T::cntq].r = r;
				T::query[T::cntq].t = T::cntu;
				T::query[T::cntq].id = T::cntq;
			} else {
				int pos = rndInt(rng, 1, n);
				int val = rndInt(rng, 1, maxv);
				cur[pos] = val;
				T::cntu++;
				T::update[T::cntu].pos = pos;
				T::update[T::cntu].val = val;
			}
		}
		memset(T::cnt, 0, sizeof(T::cnt));
		T::kind = 0;
		T::prepare();
		T::compute();
		for (int i = 1; i <= T::cntq; i++) {
			if (T::ans[i] != want[i - 1]) {
				printf("Code06 mismatch n=%d query=%d got=%d want=%d\n",
						n, i, T::ans[i], want[i - 1]);
				return false;
			}
		}
	}
	return true;
}

// ---------- Code07 带修：出现次数正好为1的种类数（0-based输入） ----------
template <class T>
static bool checkCode07(std::mt19937 &rng) {
	for (int rep = 0; rep < 100; rep++) {
		int n = rndInt(rng, 1, 20);
		int maxv = rndInt(rng, 1, 5);
		int ops = rndInt(rng, 1, 40);
		std::vector<int> a(n + 1), cur(n + 1);
		T::n = n;
		T::m = ops;
		T::cntq = 0;
		T::cntu = 0;
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(rng, 1, maxv);
			cur[i] = a[i];
			T::arr[i] = a[i];
		}
		std::vector<int> want;
		for (int i = 1; i <= ops; i++) {
			if (rndInt(rng, 0, 1) == 0) {
				int l = rndInt(rng, 0, n - 1);
				int r = rndInt(rng, 0, n - 1);
				if (l > r) {
					std::swap(l, r);
				}
				std::vector<int> c(maxv + 1, 0);
				int cntOnce = 0;
				for (int j = l; j <= r; j++) {
					c[cur[j + 1]]++;
				}
				for (int v = 1; v <= maxv; v++) {
					if (c[v] == 1) {
						cntOnce++;
					}
				}
				want.push_back(cntOnce);
				T::cntq++;
				T::query[T::cntq].l = l + 1;
				T::query[T::cntq].r = r + 1;
				T::query[T::cntq].t = T::cntu;
				T::query[T::cntq].id = T::cntq;
			} else {
				int pos = rndInt(rng, 0, n - 1);
				int val = rndInt(rng, 1, maxv);
				cur[pos + 1] = val;
				T::cntu++;
				T::update[T::cntu].pos = pos + 1;
				T::update[T::cntu].val = val;
			}
		}
		memset(T::cnt, 0, sizeof(T::cnt));
		T::curCnt = 0;
		T::prepare();
		T::compute();
		for (int i = 1; i <= T::cntq; i++) {
			if (T::ans[i] != want[i - 1]) {
				printf("Code07 mismatch n=%d query=%d got=%d want=%d\n",
						n, i, T::ans[i], want[i - 1]);
				return false;
			}
		}
	}
	return true;
}

// ---------- Code08 带修：出现次数集合的 mex ----------
template <class T>
static bool checkCode08(std::mt19937 &rng) {
	for (int rep = 0; rep < 100; rep++) {
		int n = rndInt(rng, 1, 20);
		int maxv = rndInt(rng, 1, 5);
		int ops = rndInt(rng, 1, 40);
		std::vector<int> a(n + 1), cur(n + 1);
		T::n = n;
		T::m = ops;
		T::cntq = 0;
		T::cntu = 0;
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(rng, 1, maxv);
			cur[i] = a[i];
			T::arr[i] = a[i];
		}
		std::vector<int> want;
		for (int i = 1; i <= ops; i++) {
			if (rndInt(rng, 0, 1) == 0) {
				int l = rndInt(rng, 1, n);
				int r = rndInt(rng, 1, n);
				if (l > r) {
					std::swap(l, r);
				}
				std::vector<int> c(maxv + 1, 0);
				for (int j = l; j <= r; j++) {
					c[cur[j]]++;
				}
				std::vector<int> times;
				for (int v = 1; v <= maxv; v++) {
					if (c[v] > 0) {
						times.push_back(c[v]);
					}
				}
				int mex = 1;
				while (true) {
					bool has = false;
					for (int t : times) {
						if (t == mex) {
							has = true;
							break;
						}
					}
					if (!has) {
						break;
					}
					mex++;
				}
				want.push_back(mex);
				T::cntq++;
				T::query[T::cntq].l = l;
				T::query[T::cntq].r = r;
				T::query[T::cntq].t = T::cntu;
				T::query[T::cntq].id = T::cntq;
			} else {
				int pos = rndInt(rng, 1, n);
				int val = rndInt(rng, 1, maxv);
				cur[pos] = val;
				T::cntu++;
				T::update[T::cntu].pos = pos;
				T::update[T::cntu].val = val;
			}
		}
		memset(T::cnt1, 0, sizeof(T::cnt1));
		memset(T::cnt2, 0, sizeof(T::cnt2));
		T::prepare();
		T::compute();
		for (int i = 1; i <= T::cntq; i++) {
			if (T::ans[i] != want[i - 1]) {
				printf("Code08 mismatch n=%d query=%d got=%d want=%d\n",
						n, i, T::ans[i], want[i - 1]);
				return false;
			}
		}
	}
	return true;
}

int main() {
	std::mt19937 rng(20261213u);
	bool ok = true;
	ok = checkCode01<Code01_MoAlgorithm1>(rng) && ok;
	ok = checkCode01<Code01_MoAlgorithm2>(rng) && ok;
	ok = checkCode02<Code02_QueryFromB1>(rng) && ok;
	ok = checkCode02<Code02_QueryFromB2>(rng) && ok;
	ok = checkCode03<Code03_SockFromZ1>(rng) && ok;
	ok = checkCode03<Code03_SockFromZ2>(rng) && ok;
	ok = checkCode04<Code04_BloodyString1>(rng) && ok;
	ok = checkCode04<Code04_BloodyString2>(rng) && ok;
	ok = checkCode05<Code05_XorSequence1>(rng) && ok;
	ok = checkCode05<Code05_XorSequence2>(rng) && ok;
	ok = checkCode06<Code06_MoWithModify1>(rng) && ok;
	ok = checkCode06<Code06_MoWithModify2>(rng) && ok;
	ok = checkCode07<Code07_UniqueNumbers1>(rng) && ok;
	ok = checkCode07<Code07_UniqueNumbers2>(rng) && ok;
	ok = checkCode08<Code08_MachineLearning1>(rng) && ok;
	ok = checkCode08<Code08_MachineLearning2>(rng) && ok;
	if (ok) {
		printf("all pass\n");
	}
	return ok ? 0 : 1;
}
