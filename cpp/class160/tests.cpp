// class160 的测试与对拍程序（不属于提交代码，仅用于验证 14 个 cpp 的移植正确性）
//
// 这个程序自己**不 include** 那 14 个源文件，而是把它们当成黑盒：把数据写进 t_in.txt，
// 用 system() 拉起对应的 exe，再把 t_out.txt 读回来比较。
// 原因见笔记"完整测试与对拍"一节：14 份静态数组加起来 BSS 超过 2GB，
// 合成一个 exe 后 Windows 根本加载不起来（Access is denied / 不是有效的 Win32 程序）。
//
// 模式（命令行第一个参数）：
//   sample : 手写小样例，期望输出由本文件里的暴力解算出
//   rand   : 60 轮随机小数据，与暴力解逐行对拍（两个版本都跑）
//   big    : 满数据规模，只比较两个版本输出是否一致 + 报告耗时
//   all    : sample + rand（默认）
//
// 编译：g++ -std=c++17 -O2 -Wall -Wextra -o tests.exe tests.cpp
// 运行：在 class160 目录里跑 tests.exe sample / rand / big

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <climits>
#include <cstdint>
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <chrono>

// ------------------------------- 随机数 ----------------------------------
static uint64_t rngState = 0x2545F4914F6CDD1DULL;

static uint64_t rnd() {
	rngState ^= rngState << 7;
	rngState ^= rngState >> 9;
	return rngState;
}

static int rndInt(long long lo, long long hi) {
	if (hi <= lo) {
		return (int) lo;
	}
	return (int) (lo + (long long) (rnd() % (uint64_t) (hi - lo + 1)));
}

// ------------------------------- 跑 exe ----------------------------------
static std::string runExe(const std::string &exe, const std::string &input, int &code, double *sec = nullptr) {
	FILE *f = std::fopen("t_in.txt", "wb");
	std::fwrite(input.data(), 1, input.size(), f);
	std::fclose(f);
	std::string cmd = exe + " < t_in.txt > t_out.txt";
	auto t0 = std::chrono::steady_clock::now();
	code = std::system(cmd.c_str());
	auto t1 = std::chrono::steady_clock::now();
	if (sec != nullptr) {
		*sec = std::chrono::duration<double>(t1 - t0).count();
	}
	std::string out;
	FILE *g = std::fopen("t_out.txt", "rb");
	if (g == nullptr) {
		return out;
	}
	char buf[1 << 16];
	size_t got;
	while ((got = std::fread(buf, 1, sizeof(buf), g)) > 0) {
		out.append(buf, got);
	}
	std::fclose(g);
	// mingw 的 stdout 是文本模式，会把 \n 写成 \r\n，这里统一掉再比较
	std::string clean;
	clean.reserve(out.size());
	for (char ch : out) {
		if (ch != '\r') {
			clean.push_back(ch);
		}
	}
	return clean;
}

static int gPass = 0;
static int gFail = 0;

static void report(const char *tag, bool ok, const std::string &exe, const std::string &got,
                   const std::string &want, const std::string &in) {
	if (ok) {
		gPass++;
		return;
	}
	gFail++;
	std::printf("[FAIL] %s exe=%s\n", tag, exe.c_str());
	std::printf("--- input ---\n%s\n", in.c_str());
	std::printf("--- want ---\n%s\n", want.c_str());
	std::printf("--- got ----\n%s\n", got.c_str());
}

static void checkAll(const char *tag, const std::vector<std::string> &exes, const std::string &input,
                     const std::string &want) {
	for (const std::string &exe : exes) {
		int code = 0;
		std::string got = runExe(exe, input, code);
		report(tag, code == 0 && got == want, exe, got, want, input);
	}
}

static void checkSame(const char *tag, const std::vector<std::string> &exes, const std::string &input) {
	std::string first;
	for (size_t k = 0; k < exes.size(); k++) {
		int code = 0;
		double sec = 0;
		std::string got = runExe(exes[k], input, code, &sec);
		std::printf("   %-34s %6.2fs exit=%d out=%d bytes\n", exes[k].c_str(), sec, code, (int) got.size());
		if (k == 0) {
			first = got;
			if (code != 0) {
				gFail++;
			}
		} else if (got != first || code != 0) {
			report(tag, false, exes[k], got, first, std::string("<big input omitted>"));
		} else {
			gPass++;
		}
	}
}

// 区间加、区间求和的树状数组（big 模式里给 3332 算 k 的合法上界用）
struct FenwickRange {
	int n = 0;
	std::vector<long long> b1, b2;
	void init(int n_) {
		n = n_;
		b1.assign(n + 2, 0);
		b2.assign(n + 2, 0);
	}
	void addOne(std::vector<long long> &b, int i, long long v) {
		for (; i <= n; i += i & -i) {
			b[i] += v;
		}
	}
	void rangeAdd(int l, int r, long long v) {
		addOne(b1, l, v);
		addOne(b1, r + 1, -v);
		addOne(b2, l, v * (l - 1));
		addOne(b2, r + 1, -v * r);
	}
	long long pre(std::vector<long long> &b, int i) {
		long long s = 0;
		for (; i > 0; i -= i & -i) {
			s += b[i];
		}
		return s;
	}
	long long prefixSum(int i) {
		return pre(b1, i) * i - pre(b2, i);
	}
	long long rangeSum(int l, int r) {
		return prefixSum(r) - prefixSum(l - 1);
	}
};

// =========================== 题目1 : HDU 1823 ============================
struct Case1823 {
	std::vector<std::vector<int>> ops; // {0,a,b,c} 加入 ; {1,a,b,c,d} 查询 (b,c,d 已 *10)
};

static Case1823 gen1823(int q) {
	Case1823 c;
	for (int i = 0; i < q; i++) {
		if (rndInt(0, 2) != 0) {
			int x = rndInt(100, 200);
			int y = rndInt(0, 1000);
			int z = rndInt(0, 1000);
			c.ops.push_back({0, x, y, z});
		} else {
			int a = rndInt(100, 200), b = rndInt(100, 200);
			int cc = rndInt(0, 1000), dd = rndInt(0, 1000);
			if (rndInt(0, 1)) {
				std::swap(a, b);
			}
			if (rndInt(0, 1)) {
				std::swap(cc, dd);
			}
			c.ops.push_back({1, a, b, cc, dd});
		}
	}
	return c;
}

static void build1823(const std::vector<Case1823> &cases, std::string &input, std::string &want) {
	char line[128];
	input.clear();
	want.clear();
	for (const Case1823 &c : cases) {
		std::snprintf(line, sizeof(line), "%d\n", (int) c.ops.size());
		input += line;
		std::vector<std::vector<int>> people; // {x,y,z}
		for (const std::vector<int> &op : c.ops) {
			if (op[0] == 0) {
				std::snprintf(line, sizeof(line), "I %d %d.%d %d.%d\n", op[1], op[2] / 10, op[2] % 10,
				              op[3] / 10, op[3] % 10);
				input += line;
				people.push_back({op[1], op[2], op[3]});
			} else {
				std::snprintf(line, sizeof(line), "Q %d %d %d.%d %d.%d\n", op[1], op[2], op[3] / 10, op[3] % 10,
				              op[4] / 10, op[4] % 10);
				input += line;
				int xl = std::min(op[1], op[2]), xr = std::max(op[1], op[2]);
				int yl = std::min(op[3], op[4]), yr = std::max(op[3], op[4]);
				int best = -1;
				for (const std::vector<int> &p : people) {
					if (p[0] >= xl && p[0] <= xr && p[1] >= yl && p[1] <= yr && p[2] > best) {
						best = p[2];
					}
				}
				if (best == -1) {
					want += "-1\n";
				} else {
					std::snprintf(line, sizeof(line), "%.1f\n", best / 10.0);
					want += line;
				}
			}
		}
	}
	input += "0\n";
}

// =========================== 题目2 : 洛谷 P3332 ==========================
struct Case3332 {
	int n;
	std::vector<std::vector<long long>> ops; // {1,l,r,v} / {2,l,r,k}
};

static Case3332 gen3332(int n, int mc) {
	Case3332 c;
	c.n = n;
	std::vector<std::vector<long long>> sets(n + 1);
	for (int i = 0; i < mc; i++) {
		int l = rndInt(1, n), r = rndInt(1, n);
		if (l > r) {
			std::swap(l, r);
		}
		if (rndInt(0, 1) == 0) {
			long long v = rndInt(-n, n);
			c.ops.push_back({1, l, r, v});
			for (int j = l; j <= r; j++) {
				sets[j].push_back(v);
			}
		} else {
			long long total = 0;
			for (int j = l; j <= r; j++) {
				total += (long long) sets[j].size();
			}
			if (total == 0) {
				continue;
			}
			long long k = rndInt(1, std::min<long long>(total, 1000));
			c.ops.push_back({2, l, r, k});
		}
	}
	return c;
}

static void build3332(const Case3332 &c, std::string &input, std::string &want) {
	char line[128];
	input.clear();
	want.clear();
	std::snprintf(line, sizeof(line), "%d %d\n", c.n, (int) c.ops.size());
	input += line;
	std::vector<std::vector<long long>> sets(c.n + 1);
	for (const std::vector<long long> &op : c.ops) {
		if (op[0] == 1) {
			std::snprintf(line, sizeof(line), "1 %lld %lld %lld\n", op[1], op[2], op[3]);
			input += line;
			for (long long j = op[1]; j <= op[2]; j++) {
				sets[(int) j].push_back(op[3]);
			}
		} else {
			std::snprintf(line, sizeof(line), "2 %lld %lld %lld\n", op[1], op[2], op[3]);
			input += line;
			std::vector<long long> all;
			for (long long j = op[1]; j <= op[2]; j++) {
				for (long long v : sets[(int) j]) {
					all.push_back(v);
				}
			}
			std::sort(all.begin(), all.end(), [](long long a, long long b) { return a > b; });
			std::snprintf(line, sizeof(line), "%lld\n", all[(size_t) op[3] - 1]);
			want += line;
		}
	}
}

// =========================== 题目3/4 : 洛谷 P3380 ========================
struct Case3380 {
	int n;
	std::vector<int> arr;
	std::vector<std::vector<int>> ops; // {1,x,y,z} {2,x,y,z} {3,x,y} {4,x,y,z} {5,x,y,z}
};

static Case3380 gen3380(int n, int mc, int maxv) {
	Case3380 c;
	c.n = n;
	c.arr.assign(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		c.arr[i] = rndInt(0, maxv);
	}
	for (int i = 0; i < mc; i++) {
		int t = rndInt(1, 5);
		int x = rndInt(1, n), y = rndInt(1, n);
		if (x > y) {
			std::swap(x, y);
		}
		if (t == 2) {
			int z = rndInt(1, y - x + 1);
			c.ops.push_back({2, x, y, z});
		} else if (t == 3) {
			c.ops.push_back({3, x, rndInt(0, maxv)});
		} else {
			c.ops.push_back({t, x, y, rndInt(0, maxv)});
		}
	}
	return c;
}

static void build3380(const Case3380 &c, std::string &input, std::string &want) {
	char line[128];
	input.clear();
	want.clear();
	std::snprintf(line, sizeof(line), "%d %d\n", c.n, (int) c.ops.size());
	input += line;
	for (int i = 1; i <= c.n; i++) {
		std::snprintf(line, sizeof(line), "%d%c", c.arr[i], i == c.n ? '\n' : ' ');
		input += line;
	}
	std::vector<int> a = c.arr;
	for (const std::vector<int> &op : c.ops) {
		if (op[0] == 3) {
			std::snprintf(line, sizeof(line), "3 %d %d\n", op[1], op[2]);
			input += line;
			a[op[1]] = op[2];
		} else {
			std::snprintf(line, sizeof(line), "%d %d %d %d\n", op[0], op[1], op[2], op[3]);
			input += line;
			int l = op[1], r = op[2], z = op[3];
			if (op[0] == 1) {
				int cnt = 0;
				for (int i = l; i <= r; i++) {
					cnt += a[i] < z;
				}
				std::snprintf(line, sizeof(line), "%d\n", cnt + 1);
				want += line;
			} else if (op[0] == 2) {
				std::vector<int> seg(a.begin() + l, a.begin() + r + 1);
				std::sort(seg.begin(), seg.end());
				std::snprintf(line, sizeof(line), "%d\n", seg[z - 1]);
				want += line;
			} else if (op[0] == 4) {
				int best = INT_MIN;
				bool has = false;
				for (int i = l; i <= r; i++) {
					if (a[i] < z && (!has || a[i] > best)) {
						best = a[i];
						has = true;
					}
				}
				std::snprintf(line, sizeof(line), has ? "%d\n" : "-2147483647\n", best);
				want += line;
			} else {
				int best = INT_MAX;
				bool has = false;
				for (int i = l; i <= r; i++) {
					if (a[i] > z && (!has || a[i] < best)) {
						best = a[i];
						has = true;
					}
				}
				std::snprintf(line, sizeof(line), has ? "%d\n" : "2147483647\n", best);
				want += line;
			}
		}
	}
}

// =========================== 题目5 : 洛谷 P2617 ==========================
struct Case2617 {
	int n;
	std::vector<int> arr;
	std::vector<std::vector<int>> ops; // {1,x,y,z} 查询 ; {2,x,y} 修改
};

static Case2617 gen2617(int n, int mc, int maxv) {
	Case2617 c;
	c.n = n;
	c.arr.assign(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		c.arr[i] = rndInt(0, maxv);
	}
	for (int i = 0; i < mc; i++) {
		if (rndInt(0, 1) == 0) {
			int x = rndInt(1, n), y = rndInt(1, n);
			if (x > y) {
				std::swap(x, y);
			}
			c.ops.push_back({1, x, y, rndInt(1, y - x + 1)});
		} else {
			c.ops.push_back({2, rndInt(1, n), rndInt(0, maxv)});
		}
	}
	return c;
}

static void build2617(const Case2617 &c, std::string &input, std::string &want) {
	char line[128];
	input.clear();
	want.clear();
	std::snprintf(line, sizeof(line), "%d %d\n", c.n, (int) c.ops.size());
	input += line;
	for (int i = 1; i <= c.n; i++) {
		std::snprintf(line, sizeof(line), "%d%c", c.arr[i], i == c.n ? '\n' : ' ');
		input += line;
	}
	std::vector<int> a = c.arr;
	for (const std::vector<int> &op : c.ops) {
		if (op[0] == 1) {
			std::snprintf(line, sizeof(line), "Q %d %d %d\n", op[1], op[2], op[3]);
			input += line;
			std::vector<int> seg(a.begin() + op[1], a.begin() + op[2] + 1);
			std::sort(seg.begin(), seg.end());
			std::snprintf(line, sizeof(line), "%d\n", seg[op[3] - 1]);
			want += line;
		} else {
			std::snprintf(line, sizeof(line), "C %d %d\n", op[1], op[2]);
			input += line;
			a[op[1]] = op[2];
		}
	}
}

// =========================== 题目6 : 洛谷 P1975 ==========================
struct Case1975 {
	int n;
	std::vector<int> arr;
	std::vector<std::pair<int, int>> swp;
};

static Case1975 gen1975(int n, int mc, int maxv) {
	Case1975 c;
	c.n = n;
	c.arr.assign(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		c.arr[i] = rndInt(1, maxv);
	}
	for (int i = 0; i < mc; i++) {
		c.swp.push_back({rndInt(1, n), rndInt(1, n)});
	}
	return c;
}

static long long invCount(const std::vector<int> &a, int n) {
	long long r = 0;
	for (int i = 1; i <= n; i++) {
		for (int j = i + 1; j <= n; j++) {
			if (a[i] > a[j]) {
				r++;
			}
		}
	}
	return r;
}

static void build1975(const Case1975 &c, std::string &input, std::string &want) {
	char line[128];
	input.clear();
	want.clear();
	std::snprintf(line, sizeof(line), "%d\n", c.n);
	input += line;
	for (int i = 1; i <= c.n; i++) {
		std::snprintf(line, sizeof(line), "%d%c", c.arr[i], i == c.n ? '\n' : ' ');
		input += line;
	}
	std::vector<int> a = c.arr;
	std::snprintf(line, sizeof(line), "%lld\n", invCount(a, c.n));
	want += line;
	std::snprintf(line, sizeof(line), "%d\n", (int) c.swp.size());
	input += line;
	for (const std::pair<int, int> &p : c.swp) {
		std::snprintf(line, sizeof(line), "%d %d\n", p.first, p.second);
		input += line;
		std::swap(a[p.first], a[p.second]);
		std::snprintf(line, sizeof(line), "%lld\n", invCount(a, c.n));
		want += line;
	}
}

// =========================== 题目7 : 洛谷 P4175 ==========================
struct Case4175 {
	int n;
	std::vector<int> val;
	std::vector<std::pair<int, int>> edges;
	std::vector<std::vector<int>> ops; // {0,x,y} / {k,x,y}
};

static void dfsTree(int u, int fa, const std::vector<std::vector<int>> &adj, std::vector<int> &par,
                    std::vector<int> &dep) {
	par[u] = fa;
	dep[u] = dep[fa] + 1;
	for (int v : adj[u]) {
		if (v != fa) {
			dfsTree(v, u, adj, par, dep);
		}
	}
}

static Case4175 gen4175(int n, int mc, int maxv) {
	Case4175 c;
	c.n = n;
	c.val.assign(n + 1, 0);
	for (int i = 1; i <= n; i++) {
		c.val[i] = rndInt(0, maxv);
	}
	std::vector<int> perm(n + 1);
	for (int i = 1; i <= n; i++) {
		perm[i] = i;
	}
	for (int i = n; i >= 2; i--) {
		std::swap(perm[i], perm[rndInt(1, i)]);
	}
	std::vector<std::vector<int>> adj(n + 1);
	for (int i = 2; i <= n; i++) {
		int p = perm[rndInt(1, i - 1)];
		c.edges.push_back({p, perm[i]});
		adj[p].push_back(perm[i]);
		adj[perm[i]].push_back(p);
	}
	std::vector<int> par(n + 1, 0), dep(n + 1, 0);
	dfsTree(perm[1], 0, adj, par, dep);
	for (int i = 0; i < mc; i++) {
		int x = rndInt(1, n), y = rndInt(1, n);
		if (rndInt(0, 1) == 0) {
			c.ops.push_back({0, x, rndInt(0, maxv)});
		} else {
			int a = x, b = y;
			while (dep[a] > dep[b]) {
				a = par[a];
			}
			while (dep[b] > dep[a]) {
				b = par[b];
			}
			while (a != b) {
				a = par[a];
				b = par[b];
			}
			int len = dep[x] + dep[y] - 2 * dep[a] + 1;
			int k = rndInt(1, len);
			if (rndInt(0, 5) == 0) {
				k = len + rndInt(1, 3); // 造 "invalid request!"
			}
			c.ops.push_back({k, x, y});
		}
	}
	return c;
}

static void build4175(const Case4175 &c, std::string &input, std::string &want) {
	char line[128];
	input.clear();
	want.clear();
	std::snprintf(line, sizeof(line), "%d %d\n", c.n, (int) c.ops.size());
	input += line;
	for (int i = 1; i <= c.n; i++) {
		std::snprintf(line, sizeof(line), "%d%c", c.val[i], i == c.n ? '\n' : ' ');
		input += line;
	}
	std::vector<std::vector<int>> adj(c.n + 1);
	for (const std::pair<int, int> &e : c.edges) {
		std::snprintf(line, sizeof(line), "%d %d\n", e.first, e.second);
		input += line;
		adj[e.first].push_back(e.second);
		adj[e.second].push_back(e.first);
	}
	std::vector<int> par(c.n + 1, 0), dep(c.n + 1, 0);
	dfsTree(1, 0, adj, par, dep);
	std::vector<int> a = c.val;
	for (const std::vector<int> &op : c.ops) {
		if (op[0] == 0) {
			std::snprintf(line, sizeof(line), "0 %d %d\n", op[1], op[2]);
			input += line;
			a[op[1]] = op[2];
		} else {
			std::snprintf(line, sizeof(line), "%d %d %d\n", op[0], op[1], op[2]);
			input += line;
			int x = op[1], y = op[2], k = op[0];
			std::vector<int> nodes;
			int p = x, q = y;
			while (dep[p] > dep[q]) {
				nodes.push_back(a[p]);
				p = par[p];
			}
			while (dep[q] > dep[p]) {
				nodes.push_back(a[q]);
				q = par[q];
			}
			while (p != q) {
				nodes.push_back(a[p]);
				nodes.push_back(a[q]);
				p = par[p];
				q = par[q];
			}
			nodes.push_back(a[p]);
			if ((int) nodes.size() < k) {
				want += "invalid request!\n";
			} else {
				std::sort(nodes.begin(), nodes.end(), [](int u, int v) { return u > v; });
				std::snprintf(line, sizeof(line), "%d\n", nodes[k - 1]);
				want += line;
			}
		}
	}
}

// ---------------------------------- 样例 ---------------------------------
static void modeSample() {
	std::printf("== sample ==\n");

	// 1823：3 组 test case，覆盖"有/无答案"和"a>b、c>d 要交换"
	{
		Case1823 c1, c2, c3;
		c1.ops = {{0, 160, 505, 600}, {0, 170, 505, 700}, {1, 160, 170, 500, 510}, {1, 100, 160, 0, 1000}};
		c2.ops = {{1, 180, 140, 900, 100}, {0, 180, 3, 4}, {1, 140, 180, 0, 1000}};
		c3.ops = {{0, 150, 0, 0}, {1, 150, 150, 0, 0}, {1, 150, 150, 100, 100}};
		std::vector<Case1823> cases = {c1, c2, c3};
		std::string in, want;
		build1823(cases, in, want);
		checkAll("1823-sample", {"Code01_SegmentWithSegment1.exe", "Code01_SegmentWithSegment2.exe"}, in, want);
	}

	// 3332
	{
		Case3332 c;
		c.n = 3;
		c.ops = {{1, 1, 3, 5}, {1, 2, 3, -1}, {2, 1, 3, 1}, {2, 1, 3, 4},
		         {2, 2, 2, 1}, {1, 1, 2, 5}, {2, 1, 3, 1}};
		std::string in, want;
		build3332(c, in, want);
		checkAll("3332-sample", {"Code02_QueryKthMaximum1.exe", "Code02_QueryKthMaximum2.exe"}, in, want);
	}

	// 3380：五种操作全打一遍
	{
		Case3380 c;
		c.n = 5;
		c.arr = {0, 1, 5, 3, 3, 9};
		c.ops = {{1, 1, 5, 3}, {2, 1, 5, 2}, {3, 3, 7}, {4, 1, 5, 5}, {5, 1, 5, 3},
		         {4, 1, 2, 1}, {5, 4, 5, 9}, {2, 3, 3, 1}};
		std::string in, want;
		build3380(c, in, want);
		checkAll("3380-sample",
		         {"Code03_SegmentWithBalanced1.exe", "Code03_SegmentWithBalanced2.exe",
		          "Code04_IndexWithSegment1.exe", "Code04_IndexWithSegment2.exe"},
		         in, want);
	}

	// 2617
	{
		Case2617 c;
		c.n = 4;
		c.arr = {0, 3, 1, 4, 1};
		c.ops = {{1, 1, 4, 2}, {2, 1, 7}, {1, 1, 4, 1}, {2, 3, 0}, {1, 1, 3, 3}};
		std::string in, want;
		build2617(c, in, want);
		checkAll("2617-sample", {"Code05_DynamicRankings1.exe", "Code05_DynamicRankings2.exe"}, in, want);
	}

	// 1975
	{
		Case1975 c;
		c.n = 5;
		c.arr = {0, 5, 1, 4, 2, 3};
		c.swp = {{1, 5}, {2, 3}, {4, 4}, {3, 1}};
		std::string in, want;
		build1975(c, in, want);
		checkAll("1975-sample", {"Code06_LineUp1.exe", "Code06_LineUp2.exe"}, in, want);
	}

	// 4175：链 1-2-3-4，加一次改权
	{
		Case4175 c;
		c.n = 4;
		c.val = {0, 10, 20, 30, 40};
		c.edges = {{1, 2}, {2, 3}, {3, 4}};
		c.ops = {{1, 1, 4}, {2, 1, 4}, {4, 1, 4}, {0, 2, 100}, {1, 1, 4}, {2, 4, 4}, {1, 2, 3}};
		std::string in, want;
		build4175(c, in, want);
		checkAll("4175-sample", {"Code07_NetworkManagement1.exe", "Code07_NetworkManagement2.exe"}, in, want);
	}

	std::printf("sample: pass=%d fail=%d\n", gPass, gFail);
}

// ---------------------------------- 随机 ---------------------------------
static void modeRand() {
	std::printf("== rand ==\n");
	const int ROUNDS = 60;
	for (int r = 0; r < ROUNDS; r++) {
		{
			std::vector<Case1823> cases;
			int cn = rndInt(1, 3);
			for (int i = 0; i < cn; i++) {
				cases.push_back(gen1823(rndInt(1, 40)));
			}
			std::string in, want;
			build1823(cases, in, want);
			checkAll("1823-rand", {"Code01_SegmentWithSegment1.exe", "Code01_SegmentWithSegment2.exe"}, in, want);
		}
		{
			Case3332 c = gen3332(rndInt(2, 8), rndInt(1, 25));
			std::string in, want;
			build3332(c, in, want);
			checkAll("3332-rand", {"Code02_QueryKthMaximum1.exe", "Code02_QueryKthMaximum2.exe"}, in, want);
		}
		{
			Case3380 c = gen3380(rndInt(2, 10), rndInt(5, 30), rndInt(1, 20));
			std::string in, want;
			build3380(c, in, want);
			checkAll("3380-rand",
			         {"Code03_SegmentWithBalanced1.exe", "Code03_SegmentWithBalanced2.exe",
			          "Code04_IndexWithSegment1.exe", "Code04_IndexWithSegment2.exe"},
			         in, want);
		}
		{
			Case2617 c = gen2617(rndInt(2, 10), rndInt(5, 30), rndInt(1, 20));
			std::string in, want;
			build2617(c, in, want);
			checkAll("2617-rand", {"Code05_DynamicRankings1.exe", "Code05_DynamicRankings2.exe"}, in, want);
		}
		{
			Case1975 c = gen1975(rndInt(1, 12), rndInt(1, 10), rndInt(1, 8));
			std::string in, want;
			build1975(c, in, want);
			checkAll("1975-rand", {"Code06_LineUp1.exe", "Code06_LineUp2.exe"}, in, want);
		}
		{
			Case4175 c = gen4175(rndInt(1, 12), rndInt(1, 20), rndInt(1, 30));
			std::string in, want;
			build4175(c, in, want);
			checkAll("4175-rand", {"Code07_NetworkManagement1.exe", "Code07_NetworkManagement2.exe"}, in, want);
		}
	}
	std::printf("rand: pass=%d fail=%d\n", gPass, gFail);
}

// ---------------------------------- 大数据 --------------------------------
// 满数据只做"两个版本输出一致 + 不崩"，正确性靠 sample/rand 与暴力对拍保证。
static void modeBig() {
	std::printf("== big ==\n");
	char line[160];

	// 1823：1e5 次操作
	{
		std::string in;
		int q = 100000;
		std::snprintf(line, sizeof(line), "%d\n", q);
		in += line;
		for (int i = 0; i < q; i++) {
			if (rndInt(0, 2) != 0) {
				int x = rndInt(100, 200), y = rndInt(0, 1000), z = rndInt(0, 1000);
				std::snprintf(line, sizeof(line), "I %d %d.%d %d.%d\n", x, y / 10, y % 10, z / 10, z % 10);
			} else {
				int a = rndInt(100, 200), b = rndInt(100, 200);
				int cc = rndInt(0, 1000), dd = rndInt(0, 1000);
				std::snprintf(line, sizeof(line), "Q %d %d %d.%d %d.%d\n", a, b, cc / 10, cc % 10, dd / 10,
				              dd % 10);
			}
			in += line;
		}
		in += "0\n";
		checkSame("1823-big", {"Code01_SegmentWithSegment1.exe", "Code01_SegmentWithSegment2.exe"}, in);
	}

	// 3332：n=m=5e4，k 用树状数组算出的真实上界（会取到 2.5e9 级别，验 k 的 long long）
	{
		int n = 50000, m = 50000;
		std::string in;
		std::snprintf(line, sizeof(line), "%d %d\n", n, m);
		in += line;
		FenwickRange cnt;
		cnt.init(n);
		long long maxK = 0;
		for (int i = 0; i < m; i++) {
			int l = rndInt(1, n), r = rndInt(1, n);
			if (l > r) {
				std::swap(l, r);
			}
			if (rndInt(0, 1) == 0) {
				long long v = rndInt(-(long long) n, n);
				std::snprintf(line, sizeof(line), "1 %d %d %lld\n", l, r, v);
				in += line;
				cnt.rangeAdd(l, r, 1);
			} else {
				long long total = cnt.rangeSum(l, r);
				long long k = total == 0 ? 1 : rndInt(1, total);
				if (k > maxK) {
					maxK = k;
				}
				std::snprintf(line, sizeof(line), "2 %d %d %lld\n", l, r, k);
				in += line;
			}
		}
		std::printf("3332 big maxK=%lld\n", maxK);
		checkSame("3332-big", {"Code02_QueryKthMaximum1.exe", "Code02_QueryKthMaximum2.exe"}, in);
	}

	// 3380：n=m=2e5，四个版本
	{
		int n = 200000, m = 200000, maxv = 100000000;
		std::string in;
		std::snprintf(line, sizeof(line), "%d %d\n", n, m);
		in += line;
		for (int i = 1; i <= n; i++) {
			std::snprintf(line, sizeof(line), "%d%c", rndInt(0, maxv), i == n ? '\n' : ' ');
			in += line;
		}
		for (int i = 0; i < m; i++) {
			int t = rndInt(1, 5);
			int x = rndInt(1, n), y = rndInt(1, n);
			if (x > y) {
				std::swap(x, y);
			}
			if (t == 3) {
				std::snprintf(line, sizeof(line), "3 %d %d\n", x, rndInt(0, maxv));
			} else if (t == 2) {
				std::snprintf(line, sizeof(line), "2 %d %d %d\n", x, y, rndInt(1, y - x + 1));
			} else {
				std::snprintf(line, sizeof(line), "%d %d %d %d\n", t, x, y, rndInt(0, maxv));
			}
			in += line;
		}
		checkSame("3380-big", {"Code03_SegmentWithBalanced1.exe", "Code03_SegmentWithBalanced2.exe",
		                      "Code04_IndexWithSegment1.exe", "Code04_IndexWithSegment2.exe"}, in);
	}

	// 2617：n=m=1e5
	{
		int n = 100000, m = 100000, maxv = 1000000000;
		std::string in;
		std::snprintf(line, sizeof(line), "%d %d\n", n, m);
		in += line;
		for (int i = 1; i <= n; i++) {
			std::snprintf(line, sizeof(line), "%d%c", rndInt(0, maxv), i == n ? '\n' : ' ');
			in += line;
		}
		for (int i = 0; i < m; i++) {
			if (rndInt(0, 1) == 0) {
				int x = rndInt(1, n), y = rndInt(1, n);
				if (x > y) {
					std::swap(x, y);
				}
				std::snprintf(line, sizeof(line), "Q %d %d %d\n", x, y, rndInt(1, y - x + 1));
			} else {
				std::snprintf(line, sizeof(line), "C %d %d\n", rndInt(1, n), rndInt(0, maxv));
			}
			in += line;
		}
		checkSame("2617-big", {"Code05_DynamicRankings1.exe", "Code05_DynamicRankings2.exe"}, in);
	}

	// 1975：n=2e4，m=2e3
	{
		int n = 20000, m = 2000, maxv = 1000000000;
		std::string in;
		std::snprintf(line, sizeof(line), "%d\n", n);
		in += line;
		for (int i = 1; i <= n; i++) {
			std::snprintf(line, sizeof(line), "%d%c", rndInt(1, maxv), i == n ? '\n' : ' ');
			in += line;
		}
		std::snprintf(line, sizeof(line), "%d\n", m);
		in += line;
		for (int i = 0; i < m; i++) {
			std::snprintf(line, sizeof(line), "%d %d\n", rndInt(1, n), rndInt(1, n));
			in += line;
		}
		checkSame("1975-big", {"Code06_LineUp1.exe", "Code06_LineUp2.exe"}, in);
	}

	// 4175：n=m=8e4
	{
		int n = 80000, m = 80000, maxv = 100000000;
		std::string in;
		std::snprintf(line, sizeof(line), "%d %d\n", n, m);
		in += line;
		for (int i = 1; i <= n; i++) {
			std::snprintf(line, sizeof(line), "%d%c", rndInt(0, maxv), i == n ? '\n' : ' ');
			in += line;
		}
		std::vector<int> perm(n + 1);
		for (int i = 1; i <= n; i++) {
			perm[i] = i;
		}
		for (int i = n; i >= 2; i--) {
			std::swap(perm[i], perm[rndInt(1, i)]);
		}
		for (int i = 2; i <= n; i++) {
			std::snprintf(line, sizeof(line), "%d %d\n", perm[rndInt(1, i - 1)], perm[i]);
			in += line;
		}
		for (int i = 0; i < m; i++) {
			if (rndInt(0, 1) == 0) {
				std::snprintf(line, sizeof(line), "0 %d %d\n", rndInt(1, n), rndInt(0, maxv));
			} else {
				int k = rndInt(1, 4);
				if (rndInt(0, 5) == 0) {
					k = rndInt(40, 60); // 大概率越界 -> invalid request!
				}
				std::snprintf(line, sizeof(line), "%d %d %d\n", k, rndInt(1, n), rndInt(1, n));
			}
			in += line;
		}
		checkSame("4175-big", {"Code07_NetworkManagement1.exe", "Code07_NetworkManagement2.exe"}, in);
	}
	std::printf("big: fail=%d\n", gFail);
}

int main(int argc, char **argv) {
	std::string mode = argc > 1 ? argv[1] : "all";
	if (mode == "sample") {
		modeSample();
	} else if (mode == "rand") {
		modeRand();
	} else if (mode == "big") {
		modeBig();
	} else {
		modeSample();
		modeRand();
	}
	std::printf("TOTAL pass=%d fail=%d\n", gPass, gFail);
	return gFail == 0 ? 0 : 1;
}
