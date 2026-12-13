// class169 测试与对拍
// 用法：
//   tests.exe            跑 6 道题的小数据随机对拍 + Codeforces 官方样例
//   tests.exe big        额外跑大数据（规模贴题面上限）并计时
//   tests.exe seed N     指定随机种子
// 机制：每个实现都被编成独立 exe，本程序生成输入、算出暴力答案，
// 再用 std::system 把输入喂给 exe、读回输出做比对。
// 这样 tests.cpp 不需要把 12 个实现文件 include 进来（避免 std::cin 重定向被
// 实现里的 sync_with_stdio(false) 冲掉），对拍的是"真·最终产物"。

#include <iostream>
#include <sstream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <random>
#include <chrono>
#include <cstdio>
#include <cstdlib>

struct Case {
	std::string in;
	std::string out;
};

static std::string g_dir = "t169";

static std::string readAll(const std::string& path) {
	std::ifstream fin(path, std::ios::binary);
	std::ostringstream oss;
	oss << fin.rdbuf();
	return oss.str();
}

static void writeAll(const std::string& path, const std::string& s) {
	std::ofstream fout(path, std::ios::binary);
	fout << s;
}

// 把 input 喂给 exe，返回它的 stdout，去掉 \r
static std::string runExe(const std::string& exe, const std::string& input) {
	std::string inPath = g_dir + "/in.txt";
	std::string outPath = g_dir + "/out.txt";
	writeAll(inPath, input);
	writeAll(outPath, "");
	std::string cmd = "cmd /c \"" + exe + "\" < " + inPath + " > " + outPath;
	int code = std::system(cmd.c_str());
	(void) code;
	std::string res = readAll(outPath);
	std::string clean;
	clean.reserve(res.size());
	for (char c : res) {
		if (c != '\r') {
			clean.push_back(c);
		}
	}
	return clean;
}

// 把多行 token 化的答案统一成 "一行一个" 便于比对
static std::vector<std::string> tokens(const std::string& s) {
	std::vector<std::string> r;
	std::string cur;
	for (char c : s) {
		if (c == ' ' || c == '\n' || c == '\t' || c == '\r') {
			if (!cur.empty()) {
				r.push_back(cur);
				cur.clear();
			}
		} else {
			cur.push_back(c);
		}
	}
	if (!cur.empty()) {
		r.push_back(cur);
	}
	return r;
}

static int g_pass = 0;
static int g_fail = 0;

static void report(bool ok, const std::string& name, const std::string& detail) {
	if (ok) {
		g_pass++;
		return;
	}
	g_fail++;
	std::cout << "FAIL [" << name << "]\n" << detail << "\n";
	if (g_fail <= 3) {
		std::string bad = g_dir + "/fail_" + std::to_string(g_fail) + ".txt";
		writeAll(bad, detail);
	}
}

static void check(const std::string& exe, const std::vector<Case>& cases, const std::string& tag) {
	for (size_t i = 0; i < cases.size(); i++) {
		std::string got = runExe(exe, cases[i].in);
		std::vector<std::string> a = tokens(got);
		std::vector<std::string> b = tokens(cases[i].out);
		bool ok = (a == b);
		if (!ok) {
			std::ostringstream os;
			os << "exe=" << exe << " case=" << i << "\n--input--\n" << cases[i].in << "--expect--\n" << cases[i].out << "--got--\n" << got;
			report(false, tag, os.str());
		} else {
			g_pass++;
		}
	}
}

// ---------------------------------------------------------------- 通用图工具

static std::vector<int> pathOf(const std::vector<std::vector<int>>& g, int u, int v) {
	int n = (int) g.size() - 1;
	std::vector<int> par(n + 1, 0);
	std::vector<int> st;
	st.push_back(u);
	par[u] = -1;
	while (!st.empty()) {
		int x = st.back();
		st.pop_back();
		for (int y : g[x]) {
			if (par[y] == 0) {
				par[y] = x;
				st.push_back(y);
			}
		}
	}
	std::vector<int> p;
	int cur = v;
	while (cur != -1 && cur != 0) {
		p.push_back(cur);
		if (cur == u) {
			break;
		}
		cur = par[cur];
	}
	return p;
}

// --------------------------------------------------------------- 1. 混合果汁

static std::vector<Case> genJuice(std::mt19937& rng, int cnt) {
	std::vector<Case> cs;
	std::uniform_int_distribution<int> dD(1, 5), dPL(1, 6), dN(1, 4), dM(1, 3);
	std::uniform_int_distribution<long long> dML(1, 20);
	for (int t = 0; t < cnt; t++) {
		int n = dN(rng), m = dM(rng);
		std::vector<int> d(n), p(n), l(n);
		std::ostringstream in;
		in << n << ' ' << m << '\n';
		for (int i = 0; i < n; i++) {
			d[i] = dD(rng);
			p[i] = dPL(rng);
			l[i] = dPL(rng);
			in << d[i] << ' ' << p[i] << ' ' << l[i] << '\n';
		}
		std::ostringstream out;
		for (int j = 0; j < m; j++) {
			long long money = dML(rng);
			long long least = dML(rng);
			in << money << ' ' << least << '\n';
			// 暴力：按 d 从大到小枚举候选最低美味度
			std::vector<int> ds = d;
			std::sort(ds.begin(), ds.end());
			ds.erase(std::unique(ds.begin(), ds.end()), ds.end());
			long long best = -1;
			for (int idx = (int) ds.size() - 1; idx >= 0 && best < 0; idx--) {
				int low = ds[idx];
				std::vector<std::pair<int, int>> cand;
				long long total = 0;
				for (int i = 0; i < n; i++) {
					if (d[i] >= low) {
						cand.push_back({p[i], l[i]});
						total += l[i];
					}
				}
				if (total < least) {
					continue;
				}
				std::sort(cand.begin(), cand.end());
				long long need = least, cost = 0;
				for (auto& e : cand) {
					if (need <= 0) {
						break;
					}
					long long take = std::min<long long>(need, e.second);
					cost += take * e.first;
					need -= take;
				}
				if (cost <= money) {
					best = low;
				}
			}
			out << best << '\n';
		}
		cs.push_back({in.str(), out.str()});
	}
	return cs;
}

// ---------------------------------------------------- 2. 带修改区间第 k 小

static std::vector<Case> genRankings(std::mt19937& rng, int cnt) {
	std::vector<Case> cs;
	std::uniform_int_distribution<int> dN(1, 6), dVal(0, 9), dOp(1, 8), dPos(1, 6);
	for (int t = 0; t < cnt; t++) {
		int n = dN(rng), m = dOp(rng);
		std::vector<int> a(n + 1);
		std::ostringstream in, out;
		in << n << ' ' << m << '\n';
		for (int i = 1; i <= n; i++) {
			a[i] = dVal(rng);
			in << a[i] << (i == n ? '\n' : ' ');
		}
		for (int k = 0; k < m; k++) {
			bool isQ = (rng() & 1) != 0;
			if (isQ) {
				int x = std::min(dPos(rng), n), y = dPos(rng);
				if (y > n) {
					y = n;
				}
				if (x > y) {
					std::swap(x, y);
				}
				int len = y - x + 1;
				int v = (int) (rng() % (unsigned) len) + 1;
				in << "Q " << x << ' ' << y << ' ' << v << '\n';
				std::vector<int> seg(a.begin() + x, a.begin() + y + 1);
				std::sort(seg.begin(), seg.end());
				out << seg[v - 1] << '\n';
			} else {
				int x = std::min(dPos(rng), n);
				int y = dVal(rng);
				in << "C " << x << ' ' << y << '\n';
				a[x] = y;
			}
		}
		cs.push_back({in.str(), out.str()});
	}
	return cs;
}

// ----------------------------------------------------------------- 3. 网络

static std::vector<Case> genNetwork(std::mt19937& rng, int cnt) {
	std::vector<Case> cs;
	std::uniform_int_distribution<int> dN(2, 6), dV(1, 9);
	for (int t = 0; t < cnt; t++) {
		int n = dN(rng);
		std::vector<std::vector<int>> g(n + 1);
		std::vector<int> dep(n + 1, 0), fa(n + 1, 0);
		std::ostringstream in;
		int m = 2 * n + (int) (rng() % 4);
		// 题面输入：第一行 n m，再 n-1 条边，再 m 条操作
		in << n << ' ' << m << '\n';
		for (int i = 2; i <= n; i++) {
			int f = (int) (rng() % (unsigned) (i - 1)) + 1;
			fa[i] = f;
			dep[i] = dep[f] + 1;
			g[f].push_back(i);
			g[i].push_back(f);
			in << f << ' ' << i << '\n';
		}
		struct Req {
			int x, y, v;
		};
		std::vector<Req> req(1);
		std::vector<bool> alive(1, false);
		std::vector<int> startTimes;
		std::ostringstream out;
		for (int k = 0; k < m; k++) {
			int roll = (int) (rng() % 10);
			bool canAdd = true;
			bool canEnd = !startTimes.empty();
			bool doAdd = canAdd && (!canEnd || roll < 6);
			if (doAdd) {
				int x = (int) (rng() % (unsigned) n) + 1;
				int y = (int) (rng() % (unsigned) n) + 1;
				int v = dV(rng);
				in << "0 " << x << ' ' << y << ' ' << (v + 1000) << '\n';
				req.push_back({x, y, v + 1000});
				alive.push_back(true);
				startTimes.push_back((int) req.size() - 1);
			} else if (canEnd) {
				size_t pick = rng() % startTimes.size();
				int id = startTimes[pick];
				startTimes.erase(startTimes.begin() + (long) pick);
				alive[id] = false;
				in << "1 " << id << '\n';
			} else {
				int x = (int) (rng() % (unsigned) n) + 1;
				in << "2 " << x << '\n';
				int best = -1;
				for (int id = 1; id < (int) req.size(); id++) {
					if (!alive[id]) {
						continue;
					}
					std::vector<int> pv = pathOf(g, req[id].x, req[id].y);
					bool on = std::find(pv.begin(), pv.end(), x) != pv.end();
					if (!on) {
						best = std::max(best, req[id].v);
					}
				}
				out << (best < 0 ? -1 : best) << '\n';
			}
		}
		cs.push_back({in.str(), out.str()});
	}
	return cs;
}

// --------------------------------------------------------------- 4. 接水果

static std::vector<Case> genFruit(std::mt19937& rng, int cnt) {
	std::vector<Case> cs;
	std::uniform_int_distribution<int> dN(2, 7), dW(1, 9);
	for (int t = 0; t < cnt; t++) {
		int n = dN(rng);
		std::vector<std::vector<int>> g(n + 1);
		std::ostringstream in;
		int p = (int) (rng() % 5) + 1;
		// 题面输入：第一行 n p q，再 n-1 条边，再 p 个盘子，再 q 个水果（这里 q 固定为 1）
		in << n << ' ' << p << ' ' << 1 << '\n';
		for (int i = 2; i <= n; i++) {
			int f = (int) (rng() % (unsigned) (i - 1)) + 1;
			g[f].push_back(i);
			g[i].push_back(f);
			in << f << ' ' << i << '\n';
		}
		std::vector<int> pa(p), pb(p), pc(p);
		for (int i = 0; i < p; i++) {
			pa[i] = (int) (rng() % (unsigned) n) + 1;
			pb[i] = (int) (rng() % (unsigned) n) + 1;
			// 原题盘子端点不同；端点相同时「路径恰好是一个点」不会退化成 dfn 平面上的矩形，
			// 整体二分的标准做法（含 java 原版）不覆盖这种输入，这里对齐数据范围不生成
			while (pb[i] == pa[i] && n > 1) {
				pb[i] = (int) (rng() % (unsigned) n) + 1;
			}
			pc[i] = dW(rng);
			in << pa[i] << ' ' << pb[i] << ' ' << pc[i] << '\n';
		}
		// 找一条水果路径，保证至少有 1 个盘子在内部
		int u = (int) (rng() % (unsigned) n) + 1;
		int v = (int) (rng() % (unsigned) n) + 1;
		std::vector<int> fv = pathOf(g, u, v);
		std::vector<int> inside;
		for (int i = 0; i < p; i++) {
			std::vector<int> pv = pathOf(g, pa[i], pb[i]);
			bool sub = true;
			for (int x : pv) {
				if (std::find(fv.begin(), fv.end(), x) == fv.end()) {
					sub = false;
					break;
				}
			}
			if (sub) {
				inside.push_back(pc[i]);
			}
		}
		if (inside.empty()) {
			continue;
		}
		std::sort(inside.begin(), inside.end());
		int k = (int) (rng() % (unsigned) inside.size()) + 1;
		in << u << ' ' << v << ' ' << k << '\n';
		std::ostringstream out;
		out << inside[k - 1] << '\n';
		cs.push_back({in.str(), out.str()});
	}
	return cs;
}

// ------------------------------------------------ 5. 点的度都是奇数的最小瓶颈

static std::vector<Case> genPastoral(std::mt19937& rng, int cnt) {
	std::vector<Case> cs;
	std::uniform_int_distribution<int> dW(1, 9);
	for (int t = 0; t < cnt; t++) {
		int n = (rng() & 1) ? 4 : 2;
		int m = (int) (rng() % 7) + 1;
		std::vector<int> ex(m), ey(m), ew(m);
		std::ostringstream in;
		in << n << ' ' << m << '\n';
		for (int i = 0; i < m; i++) {
			ex[i] = (int) (rng() % (unsigned) n) + 1;
			ey[i] = (int) (rng() % (unsigned) n) + 1;
			while (ey[i] == ex[i] && n > 1) {
				ey[i] = (int) (rng() % (unsigned) n) + 1;
			}
			ew[i] = dW(rng);
			in << ex[i] << ' ' << ey[i] << ' ' << ew[i] << '\n';
		}
		std::ostringstream out;
		long long ans = -1;
		bool has = false;
		for (int pre = 1; pre <= m; pre++) {
			if (pre == 1 || true) {
				// 对前缀 pre 暴力枚举边子集
				has = false;
				ans = -1;
				for (int mask = 0; mask < (1 << pre); mask++) {
					std::vector<int> deg(n + 1, 0);
					int mx = 0;
					for (int i = 0; i < pre; i++) {
						if (mask >> i & 1) {
							deg[ex[i]]++;
							deg[ey[i]]++;
							mx = std::max(mx, ew[i]);
						}
					}
					bool ok = true;
					for (int v = 1; v <= n; v++) {
						if ((deg[v] & 1) == 0) {
							ok = false;
							break;
						}
					}
					if (ok && (!has || mx < ans)) {
						has = true;
						ans = mx;
					}
				}
			}
			out << (has ? ans : -1) << '\n';
		}
		cs.push_back({in.str(), out.str()});
	}
	return cs;
}

// --------------------------------------------------------- 6. 范围最大异或和

static std::vector<Case> genBurgers(std::mt19937& rng, int cnt) {
	std::vector<Case> cs;
	std::uniform_int_distribution<int> dN(1, 12), dV(0, 63), dQ(1, 8);
	for (int t = 0; t < cnt; t++) {
		int n = dN(rng), q = dQ(rng);
		std::vector<int> a(n + 1);
		std::ostringstream in;
		in << n << '\n';
		for (int i = 1; i <= n; i++) {
			a[i] = dV(rng);
			in << a[i] << (i == n ? '\n' : ' ');
		}
		in << q << '\n';
		std::ostringstream out;
		for (int i = 0; i < q; i++) {
			int l = (int) (rng() % (unsigned) n) + 1;
			int r = (int) (rng() % (unsigned) n) + 1;
			if (l > r) {
				std::swap(l, r);
			}
			in << l << ' ' << r << '\n';
			// 暴力：子集枚举
			std::vector<int> seg(a.begin() + l, a.begin() + r + 1);
			int len = (int) seg.size();
			int best = 0;
			if (len <= 16) {
				for (int mask = 0; mask < (1 << len); mask++) {
					int x = 0;
					for (int b = 0; b < len; b++) {
						if (mask >> b & 1) {
							x ^= seg[b];
						}
					}
					best = std::max(best, x);
				}
			} else {
				// 小线性基
				std::vector<int> bs(8, 0);
				for (int x : seg) {
					for (int b = 7; b >= 0; b--) {
						if ((x >> b) & 1) {
							if (!bs[b]) {
								bs[b] = x;
								break;
							}
							x ^= bs[b];
						}
					}
				}
				int ret = 0;
				for (int b = 7; b >= 0; b--) {
					ret = std::max(ret, ret ^ bs[b]);
				}
				best = ret;
			}
			out << best << '\n';
		}
		cs.push_back({in.str(), out.str()});
	}
	return cs;
}

// ------------------------------------------------------------ 官方样例

static std::vector<Case> cfBurgersSamples() {
	std::vector<Case> cs;
	cs.push_back({"4\n7 2 3 4\n3\n1 4\n2 3\n1 3\n", "7\n3\n7\n"});
	cs.push_back({"5\n12 14 23 13 7\n15\n1 1\n1 2\n1 3\n1 4\n1 5\n2 2\n2 3\n2 4\n2 5\n3 3\n3 4\n3 5\n4 4\n4 5\n5 5\n",
				  "12\n14\n27\n27\n31\n14\n25\n26\n30\n23\n26\n29\n13\n13\n7\n"});
	return cs;
}

static std::vector<Case> cfPastoralSamples() {
	std::vector<Case> cs;
	cs.push_back({"4 4\n1 3 4\n2 4 8\n1 2 2\n3 4 3\n", "-1\n8\n8\n3\n"});
	cs.push_back({"3 2\n1 2 3\n2 3 4\n", "-1\n-1\n"});
	cs.push_back({"4 10\n2 1 987\n3 2 829\n4 1 768\n4 2 608\n3 4 593\n3 2 488\n4 2 334\n2 1 204\n1 3 114\n1 4 39\n",
				  "-1\n-1\n829\n829\n768\n768\n768\n488\n334\n204\n"});
	return cs;
}

// -------------------------------------------------------------- 大数据

struct BigJob {
	std::string name;
	std::string in;
};

static long long timeExe(const std::string& exe, const std::string& input, std::string& got) {
	std::string inPath = g_dir + "/big_in.txt";
	std::string outPath = g_dir + "/big_out.txt";
	writeAll(inPath, input);
	std::string cmd = "cmd /c \"" + exe + "\" < " + inPath + " > " + outPath;
	auto t0 = std::chrono::steady_clock::now();
	std::system(cmd.c_str());
	auto t1 = std::chrono::steady_clock::now();
	got = readAll(outPath);
	return (long long) std::chrono::duration_cast<std::chrono::milliseconds>(t1 - t0).count();
}

static std::string bigJuice(int n, int m) {
	std::mt19937 rng(20250601);
	std::ostringstream in;
	in << n << ' ' << m << '\n';
	for (int i = 0; i < n; i++) {
		in << (int) (rng() % 100000) + 1 << ' ' << (int) (rng() % 100000) + 1 << ' ' << (int) (rng() % 100000) + 1 << '\n';
	}
	for (int i = 0; i < m; i++) {
		in << (long long) (rng() % 100000000) * 100000000LL + 1 << ' ' << (long long) (rng() % 100000) + 1 << '\n';
	}
	return in.str();
}

static std::string bigRankings(int n, int m) {
	std::mt19937 rng(20250602);
	std::ostringstream in;
	in << n << ' ' << m << '\n';
	for (int i = 1; i <= n; i++) {
		in << (int) (rng() % 1000000001) << (i == n ? '\n' : ' ');
	}
	for (int i = 0; i < m; i++) {
		if (rng() & 1) {
			int x = (int) (rng() % (unsigned) n) + 1, y = (int) (rng() % (unsigned) n) + 1;
			if (x > y) {
				std::swap(x, y);
			}
			int v = (int) (rng() % (unsigned) (y - x + 1)) + 1;
			in << "Q " << x << ' ' << y << ' ' << v << '\n';
		} else {
			in << "C " << (int) (rng() % (unsigned) n) + 1 << ' ' << (int) (rng() % 1000000001) << '\n';
		}
	}
	return in.str();
}

static std::string bigNetwork(int n, int m) {
	std::mt19937 rng(20250603);
	std::ostringstream in;
	in << n << ' ' << m << '\n';
	for (int i = 2; i <= n; i++) {
		int f = (int) (rng() % (unsigned) (i - 1)) + 1;
		in << f << ' ' << i << '\n';
	}
	int made = 0;
	std::vector<int> starts;
	for (int k = 0; k < m; k++) {
		int roll = (int) (rng() % 10);
		if ((roll < 6 || starts.empty()) && made < m - 1) {
			made++;
			starts.push_back(made);
			in << "0 " << (int) (rng() % (unsigned) n) + 1 << ' ' << (int) (rng() % (unsigned) n) + 1 << ' ' << (int) (rng() % 1000000000) + 1 << '\n';
		} else if (!starts.empty() && roll < 9) {
			size_t p = rng() % starts.size();
			in << "1 " << starts[p] << '\n';
			starts.erase(starts.begin() + (long) p);
		} else {
			in << "2 " << (int) (rng() % (unsigned) n) + 1 << '\n';
		}
	}
	return in.str();
}

static std::string bigFruit(int n, int p, int q) {
	std::mt19937 rng(20250604);
	std::ostringstream in;
	in << n << ' ' << p << ' ' << q << '\n';
	for (int i = 2; i <= n; i++) {
		int f = (int) (rng() % (unsigned) (i - 1)) + 1;
		in << f << ' ' << i << '\n';
	}
	for (int i = 0; i < p; i++) {
		int a = (int) (rng() % (unsigned) n) + 1, b = (int) (rng() % (unsigned) n) + 1;
		while (b == a && n > 1) {
			b = (int) (rng() % (unsigned) n) + 1;
		}
		in << a << ' ' << b << ' ' << (int) (rng() % 1000000000) << '\n';
	}
	for (int i = 0; i < q; i++) {
		in << (int) (rng() % (unsigned) n) + 1 << ' ' << (int) (rng() % (unsigned) n) + 1 << ' ' << 1 << '\n';
	}
	return in.str();
}

static std::string bigPastoral(int n, int m) {
	std::mt19937 rng(20250605);
	std::ostringstream in;
	in << n << ' ' << m << '\n';
	for (int i = 0; i < m; i++) {
		int x = (int) (rng() % (unsigned) n) + 1;
		int y = (int) (rng() % (unsigned) n) + 1;
		while (y == x) {
			y = (int) (rng() % (unsigned) n) + 1;
		}
		in << x << ' ' << y << ' ' << (int) (rng() % 1000000000) + 1 << '\n';
	}
	return in.str();
}

static std::string bigBurgers(int n, int q) {
	std::mt19937 rng(20250606);
	std::ostringstream in;
	in << n << '\n';
	for (int i = 1; i <= n; i++) {
		in << (int) (rng() % 1000001) << (i == n ? '\n' : ' ');
	}
	in << q << '\n';
	for (int i = 0; i < q; i++) {
		int l = (int) (rng() % (unsigned) n) + 1, r = (int) (rng() % (unsigned) n) + 1;
		if (l > r) {
			std::swap(l, r);
		}
		in << l << ' ' << r << '\n';
	}
	return in.str();
}

static void bigCheck(const std::string& exe1, const std::string& exe2, const std::string& name, const std::string& input) {
	std::string o1, o2;
	long long t1 = timeExe(exe1, input, o1);
	long long t2 = timeExe(exe2, input, o2);
	bool ok = (tokens(o1) == tokens(o2));
	report(ok, "big:" + name, "版本1/v2 大数据输出不一致");
	std::cout << "[big] " << name << "  v1=" << t1 << "ms  v2=" << t2 << "ms  "
			  << (ok ? "两版一致" : "不一致") << "\n";
}

int main(int argc, char** argv) {
	bool big = false;
	unsigned seed = 20251212;
	for (int i = 1; i < argc; i++) {
		std::string a = argv[i];
		if (a == "big") {
			big = true;
		} else if (a == "seed" && i + 1 < argc) {
			seed = (unsigned) std::atoi(argv[++i]);
		}
	}
	std::system(("if not exist " + g_dir + " mkdir " + g_dir).c_str());
	std::mt19937 rng(seed);

	std::vector<Case> cJuice = genJuice(rng, 120);
	std::vector<Case> cRank = genRankings(rng, 120);
	std::vector<Case> cNet = genNetwork(rng, 90);
	std::vector<Case> cFruit = genFruit(rng, 90);
	std::vector<Case> cPast = genPastoral(rng, 120);
	std::vector<Case> cBurg = genBurgers(rng, 120);

	std::vector<Case> sBurg = cfBurgersSamples();
	std::vector<Case> sPast = cfPastoralSamples();

	std::vector<std::string> paths;
	const std::vector<std::string> exe = {"juice1", "juice2", "rankings1", "rankings2", "network1", "network2",
										  "fruit1", "fruit2", "pastoral1", "pastoral2", "burgers1", "burgers2"};
	for (const std::string& e : exe) {
		paths.push_back(std::string(".\\") + e + ".exe");
	}

	check(paths[0], cJuice, "juice1");
	check(paths[1], cJuice, "juice2");
	check(paths[2], cRank, "rankings1");
	check(paths[3], cRank, "rankings2");
	check(paths[4], cNet, "network1");
	check(paths[5], cNet, "network2");
	check(paths[6], cFruit, "fruit1");
	check(paths[7], cFruit, "fruit2");
	check(paths[8], cPast, "pastoral1");
	check(paths[9], cPast, "pastoral2");
	check(paths[10], cBurg, "burgers1");
	check(paths[11], cBurg, "burgers2");
	check(paths[8], sPast, "pastoral1-sample");
	check(paths[9], sPast, "pastoral2-sample");
	check(paths[10], sBurg, "burgers1-sample");
	check(paths[11], sBurg, "burgers2-sample");

	if (big) {
		bigCheck(paths[0], paths[1], "juice n=m=1e5", bigJuice(100000, 100000));
		bigCheck(paths[2], paths[3], "rankings n=m=1e5", bigRankings(100000, 100000));
		bigCheck(paths[4], paths[5], "network n=1e5 m=2e5", bigNetwork(100000, 200000));
		bigCheck(paths[6], paths[7], "fruit n=p=q=40000", bigFruit(40000, 40000, 40000));
		bigCheck(paths[8], paths[9], "pastoral n=1e5 m=3e5", bigPastoral(100000, 300000));
		bigCheck(paths[10], paths[11], "burgers n=q=5e5", bigBurgers(500000, 500000));
	}

	std::cout << "PASS " << g_pass << "  FAIL " << g_fail << "\n";
	return g_fail == 0 ? 0 : 1;
}