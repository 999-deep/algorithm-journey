// tests.cpp —— class172 分块专题：暴力对拍 + 大数据生成
// 编译（在 cpp/class172 目录下）：
//   g++ -std=c++17 -O2 -Wall -Wextra tests.cpp -o tests.exe
// 用法：
//   tests.exe check        : 六个题、12 个实现全部与暴力对拍
//   tests.exe big  <dir>   : 在 dir 下生成大数据 .in 与期望 .out
//
// 说明：每个实现文件都被包进独立的 namespace 里引入，实现代码本身一字不改。
// 注意：Violet / Poem 的 freq 前缀和是全局数组，同一个进程里多次 prepare()
// 会累加，所以每次 prepare() 之前把「上一次用到的那些列」清掉，等价于新进程。

#define NO_MAIN

#include <cstdio>
#include <cstring>
#include <cstdlib>
#include <cmath>
#include <algorithm>
#include <string>
#include <vector>
#include <iostream>

namespace p01a {
#include "Code01_GiveAway1.cpp"
}
namespace p01b {
#include "Code01_GiveAway2.cpp"
}
namespace p02a {
#include "Code02_Magic1.cpp"
}
namespace p02b {
#include "Code02_Magic2.cpp"
}
namespace p03a {
#include "Code03_Violet1.cpp"
}
namespace p03b {
#include "Code03_Violet2.cpp"
}
namespace p04a {
#include "Code04_ModeCnt1.cpp"
}
namespace p04b {
#include "Code04_ModeCnt2.cpp"
}
namespace p05a {
#include "Code05_Poem1.cpp"
}
namespace p05b {
#include "Code05_Poem2.cpp"
}
namespace p06a {
#include "Code06_TextEditor1.cpp"
}
namespace p06b {
#include "Code06_TextEditor2.cpp"
}

// ---------------- 随机数 ----------------

static unsigned long long rngState = 0x9E3779B97F4A7C15ULL;

static inline unsigned int rnd32() {
	rngState ^= rngState << 7;
	rngState ^= rngState >> 9;
	return (unsigned int) (rngState >> 16);
}

// 闭区间 [lo, hi]
static inline int rndInt(int lo, int hi) {
	return lo + (int) (rnd32() % (unsigned int) (hi - lo + 1));
}

// ---------------- 1) Give Away ----------------

static int checkGiveAway() {
	static int a[1005];
	for (int rep = 0; rep < 40; rep++) {
		int n = (rep == 0) ? 1 : rndInt(1, 300);
		int m = (rep == 0) ? 1 : rndInt(1, 300);
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(1, 1000000000);
		}
		p01a::n = n; p01b::n = n;
		for (int i = 1; i <= n; i++) {
			p01a::arr[i] = a[i]; p01b::arr[i] = a[i];
		}
		p01a::build(); p01b::build();
		for (int q = 1; q <= m; q++) {
			int l = rndInt(1, n), r = rndInt(1, n);
			if (l > r) { int t = l; l = r; r = t; }
			if ((rnd32() & 1) == 0) {
				int v = rndInt(1, 1000000000);
				int want = 0;
				for (int i = l; i <= r; i++) {
					want += (a[i] >= v) ? 1 : 0;
				}
				int g1 = p01a::query(l, r, v);
				int g2 = p01b::query(l, r, v);
				if (g1 != want || g2 != want) {
					std::printf("[FAIL] GiveAway rep=%d n=%d l=%d r=%d v=%d want=%d v1=%d v2=%d\n",
						rep, n, l, r, v, want, g1, g2);
					return 1;
				}
			} else {
				int v = rndInt(1, 1000000000);
				a[l] = v;
				p01a::update(l, v);
				p01b::update(l, v);
			}
		}
	}
	std::printf("[PASS] GiveAway 对拍 40 组（n <= 300，m <= 300，含 n = 1 边界）\n");
	return 0;
}

// ---------------- 2) 教主的魔法 ----------------

static int checkMagic() {
	static int a[1005];
	for (int rep = 0; rep < 40; rep++) {
		int n = (rep == 0) ? 1 : rndInt(1, 300);
		int m = (rep == 0) ? 1 : rndInt(1, 300);
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(1, 1000);
		}
		p02a::n = n; p02b::n = n;
		for (int i = 1; i <= n; i++) {
			p02a::arr[i] = a[i]; p02b::arr[i] = a[i];
		}
		// 每个 rep 都要把上一轮的整块偏移清干净
		std::fill(p02a::lazy, p02a::lazy + p02a::MAXB, 0);
		std::fill(p02b::lazy, p02b::lazy + p02b::MAXB, 0);
		p02a::build(); p02b::build();
		for (int q = 1; q <= m; q++) {
			int l = rndInt(1, n), r = rndInt(1, n);
			if (l > r) { int t = l; l = r; r = t; }
			if ((rnd32() & 1) == 0) {
				int v = rndInt(1, 2000000000);
				int want = 0;
				for (int i = l; i <= r; i++) {
					want += (a[i] >= v) ? 1 : 0;
				}
				int g1 = p02a::query(l, r, v);
				int g2 = p02b::query(l, r, v);
				if (g1 != want || g2 != want) {
					std::printf("[FAIL] Magic rep=%d n=%d l=%d r=%d v=%d want=%d v1=%d v2=%d\n",
						rep, n, l, r, v, want, g1, g2);
					return 1;
				}
			} else {
				int v = rndInt(1, 1000);
				for (int i = l; i <= r; i++) {
					a[i] += v;
				}
				p02a::add(l, r, v);
				p02b::add(l, r, v);
			}
		}
	}
	std::printf("[PASS] Magic 对拍 40 组（n <= 300，m <= 300，含 n = 1 边界）\n");
	return 0;
}

// ---------------- 3) 蒲公英 ----------------

static int checkViolet() {
	static int a[405];
	static int cnt[1005];
	const int sizes[8] = { 1, 2, 5, 17, 64, 150, 400, 400 };
	for (int rep = 0; rep < 20; rep++) {
		int n = sizes[rep % 8];
		int maxv = rndInt(1, 50);
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(1, maxv);
		}
		// 清掉上一轮用到的 freq 列（前缀和不能累加）
		{
			int colsA = std::min(p03a::s + 1, p03a::MAXN);
			for (int i = 0; i <= p03a::bnum; i++) {
				std::memset(p03a::freq[i], 0, sizeof(int) * (size_t) colsA);
			}
			int colsB = std::min(p03b::s + 1, p03b::MAXN);
			for (int i = 0; i <= p03b::bnum; i++) {
				std::memset(p03b::freq[i], 0, sizeof(int) * (size_t) colsB);
			}
		}
		p03a::n = n; p03b::n = n;
		for (int i = 1; i <= n; i++) {
			p03a::arr[i] = a[i]; p03b::arr[i] = a[i];
		}
		p03a::prepare(); p03b::prepare();
		for (int q = 1; q <= 300; q++) {
			int l = rndInt(1, n), r = rndInt(1, n);
			if (l > r) { int t = l; l = r; r = t; }
			std::memset(cnt, 0, sizeof(cnt));
			for (int i = l; i <= r; i++) {
				cnt[a[i]]++;
			}
			int best = 0, bestCnt = 0;
			for (int v = 1; v <= maxv; v++) {
				if (cnt[v] > bestCnt) { bestCnt = cnt[v]; best = v; }
			}
			int g1 = p03a::query(l, r);
			int g2 = p03b::query(l, r);
			if (g1 != best || g2 != best) {
				std::printf("[FAIL] Violet rep=%d n=%d l=%d r=%d want=%d v1=%d v2=%d\n",
					rep, n, l, r, best, g1, g2);
				return 1;
			}
		}
	}
	std::printf("[PASS] Violet 对拍 20 组 x 300 询问（n 取 1/2/5/17/64/150/400）\n");
	return 0;
}

// ---------------- 4) 空间少求众数的次数 ----------------

static int checkModeCnt() {
	static int a[405];
	static int cnt[405];
	for (int rep = 0; rep < 40; rep++) {
		int n = (rep == 0) ? 1 : rndInt(1, 400);
		int maxv = std::min(n, 20);
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(1, maxv);
		}
		p04a::n = n; p04b::n = n;
		for (int i = 1; i <= n; i++) {
			p04a::arr[i] = a[i]; p04b::arr[i] = a[i];
		}
		p04a::prepare(); p04b::prepare();
		for (int q = 1; q <= 300; q++) {
			int l = rndInt(1, n), r = rndInt(1, n);
			if (l > r) { int t = l; l = r; r = t; }
			std::memset(cnt, 0, sizeof(cnt));
			int want = 0;
			for (int i = l; i <= r; i++) {
				cnt[a[i]]++;
				if (cnt[a[i]] > want) { want = cnt[a[i]]; }
			}
			int g1 = p04a::query(l, r);
			int g2 = p04b::query(l, r);
			if (g1 != want || g2 != want) {
				std::printf("[FAIL] ModeCnt rep=%d n=%d l=%d r=%d want=%d v1=%d v2=%d\n",
					rep, n, l, r, want, g1, g2);
				return 1;
			}
		}
	}
	std::printf("[PASS] ModeCnt 对拍 40 组 x 300 询问（n <= 400，含 n = 1 边界）\n");
	return 0;
}

// ---------------- 5) 作诗 ----------------

static int checkPoem() {
	static int a[405];
	static int cnt[405];
	const int sizes[6] = { 1, 3, 20, 100, 400, 400 };
	for (int rep = 0; rep < 18; rep++) {
		int n = sizes[rep % 6];
		int c = rndInt(1, 60);
		for (int i = 1; i <= n; i++) {
			a[i] = rndInt(1, c);
		}
		{
			int colsA = std::min(p05a::c + 1, p05a::MAXN);
			for (int i = 0; i <= p05a::bnum; i++) {
				std::memset(p05a::freq[i], 0, sizeof(int) * (size_t) colsA);
			}
			int colsB = std::min(p05b::c + 1, p05b::MAXN);
			for (int i = 0; i <= p05b::bnum; i++) {
				std::memset(p05b::freq[i], 0, sizeof(int) * (size_t) colsB);
			}
		}
		p05a::n = n; p05b::n = n;
		p05a::c = c; p05b::c = c;
		for (int i = 1; i <= n; i++) {
			p05a::arr[i] = a[i]; p05b::arr[i] = a[i];
		}
		p05a::prepare(); p05b::prepare();
		for (int q = 1; q <= 300; q++) {
			int l = rndInt(1, n), r = rndInt(1, n);
			if (l > r) { int t = l; l = r; r = t; }
			std::memset(cnt, 0, sizeof(cnt));
			for (int i = l; i <= r; i++) {
				cnt[a[i]]++;
			}
			int want = 0;
			for (int v = 1; v <= c; v++) {
				if (cnt[v] > 0 && (cnt[v] & 1) == 0) { want++; }
			}
			int g1 = p05a::query(l, r);
			int g2 = p05b::query(l, r);
			if (g1 != want || g2 != want) {
				std::printf("[FAIL] Poem rep=%d n=%d l=%d r=%d want=%d v1=%d v2=%d\n",
					rep, n, l, r, want, g1, g2);
				return 1;
			}
		}
	}
	std::printf("[PASS] Poem 对拍 18 组 x 300 询问（n 取 1/3/20/100/400）\n");
	return 0;
}

// ---------------- 6) 文本编辑器 ----------------

static int checkTextEditor() {
	for (int rep = 0; rep < 60; rep++) {
		p06a::prepare();
		p06b::prepare();
		std::string t;
		int pos = 0;
		int ops = rndInt(1, 300);
		for (int q = 1; q <= ops; q++) {
			int kind = rndInt(0, 5);
			if (kind == 0) {
				// Insert
				int len = rndInt(1, 8);
				std::string s;
				for (int j = 0; j < len; j++) {
					s.push_back((char) rndInt(32, 126));
				}
				for (int j = 0; j < len; j++) {
					p06a::str[j] = s[(size_t) j];
					p06b::str[j] = s[(size_t) j];
				}
				p06a::insert(pos, len);
				p06b::insert(pos, len);
				t.insert((size_t) pos, s);
			} else if (kind == 1) {
				// Delete
				int rest = (int) t.size() - pos;
				if (rest <= 0) { continue; }
				int len = rndInt(1, std::min(rest, 8));
				p06a::erase(pos, len);
				p06b::erase(pos, len);
				t.erase((size_t) pos, (size_t) len);
			} else if (kind == 2) {
				// Get
				int rest = (int) t.size() - pos;
				if (rest <= 0) { continue; }
				int len = rndInt(1, rest);
				p06a::get(pos, len);
				std::string g1(p06a::str, (size_t) len);
				if (g1 != t.substr((size_t) pos, (size_t) len)) {
					std::printf("[FAIL] TextEditor v1 rep=%d pos=%d len=%d\n", rep, pos, len);
					return 1;
				}
				p06b::get(pos, len);
				std::string g2(p06b::str, (size_t) len);
				if (g2 != t.substr((size_t) pos, (size_t) len)) {
					std::printf("[FAIL] TextEditor v2 rep=%d pos=%d len=%d\n", rep, pos, len);
					return 1;
				}
			} else if (kind == 3) {
				// Move
				pos = rndInt(0, (int) t.size());
			} else if (kind == 4) {
				// Prev
				if (pos > 0) { pos--; }
			} else {
				// Next
				if (pos < (int) t.size()) { pos++; }
			}
		}
	}
	std::printf("[PASS] TextEditor 对拍 60 组（每组 <= 300 条随机操作，含首尾光标）\n");
	return 0;
}

// ---------------- 大数据生成 ----------------

static FILE *openOut(const std::string &path) {
	FILE *f = std::fopen(path.c_str(), "wb");
	if (f == nullptr) {
		std::printf("[FAIL] 打不开 %s\n", path.c_str());
		std::exit(1);
	}
	return f;
}

// SP18185：n = 5e5，m = 1e5，查询/单点改混着来；期望值用暴力算（长区间占比很低）
static void genGiveAwayBig(const std::string &dir) {
	const int n = 500000;
	const int m = 100000;
	std::vector<int> a((size_t) n + 1);
	FILE *fi = openOut(dir + "/sp18185.in");
	FILE *fo = openOut(dir + "/sp18185.out");
	std::fprintf(fi, "%d\n", n);
	for (int i = 1; i <= n; i++) {
		a[(size_t) i] = rndInt(1, 1000000000);
		std::fprintf(fi, "%d%c", a[(size_t) i], i == n ? '\n' : ' ');
	}
	std::fprintf(fi, "%d\n", m);
	for (int q = 1; q <= m; q++) {
		int l = rndInt(1, n), r = rndInt(1, n);
		if (l > r) { int t = l; l = r; r = t; }
		if (rnd32() % 200 != 0) {
			// 短区间，暴力便宜
			int len = rndInt(1, 100);
			if (l + len - 1 <= n) { r = l + len - 1; } else { l = r - len + 1; }
		}
		if (rnd32() & 1) {
			int c = rndInt(1, 1000000000);
			std::fprintf(fi, "0 %d %d %d\n", l, r, c);
			int cnt = 0;
			for (int i = l; i <= r; i++) {
				cnt += (a[(size_t) i] >= c) ? 1 : 0;
			}
			std::fprintf(fo, "%d\n", cnt);
		} else {
			int b = rndInt(1, 1000000000);
			std::fprintf(fi, "1 %d %d\n", l, b);
			a[(size_t) l] = b;
		}
	}
	std::fclose(fi);
	std::fclose(fo);
}

// P2801：n = 1e6，m = 3000，期望值用暴力算（长区间只占 1%）
static void genMagicBig(const std::string &dir) {
	const int n = 1000000;
	const int m = 3000;
	std::vector<int> a((size_t) n + 1);
	FILE *fi = openOut(dir + "/p2801.in");
	FILE *fo = openOut(dir + "/p2801.out");
	std::fprintf(fi, "%d %d\n", n, m);
	for (int i = 1; i <= n; i++) {
		a[(size_t) i] = rndInt(1, 1000);
		std::fprintf(fi, "%d%c", a[(size_t) i], i == n ? '\n' : ' ');
	}
	for (int q = 1; q <= m; q++) {
		int l = rndInt(1, n), r = rndInt(1, n);
		if (l > r) { int t = l; l = r; r = t; }
		if (rnd32() % 100 != 0) {
			int len = rndInt(1, 1000);
			if (l + len - 1 <= n) { r = l + len - 1; } else { l = r - len + 1; }
		}
		if (rnd32() & 1) {
			int c = rndInt(1, 1000000000);
			std::fprintf(fi, "A %d %d %d\n", l, r, c);
			int cnt = 0;
			for (int i = l; i <= r; i++) {
				cnt += (a[(size_t) i] >= c) ? 1 : 0;
			}
			std::fprintf(fo, "%d\n", cnt);
		} else {
			int w = rndInt(1, 1000);
			std::fprintf(fi, "M %d %d %d\n", l, r, w);
			for (int i = l; i <= r; i++) {
				a[(size_t) i] += w;
			}
		}
	}
	std::fclose(fi);
	std::fclose(fo);
}

// P4168：n = 40000，m = 50000，数组全是 7，所以答案恒为 7，可以精确造加密询问
static void genVioletBig(const std::string &dir) {
	const int n = 40000;
	const int m = 50000;
	FILE *fi = openOut(dir + "/p4168.in");
	FILE *fo = openOut(dir + "/p4168.out");
	std::fprintf(fi, "%d %d\n", n, m);
	for (int i = 1; i <= n; i++) {
		std::fprintf(fi, "7%c", i == n ? '\n' : ' ');
	}
	int x = 0;
	for (int q = 1; q <= m; q++) {
		int l = rndInt(1, n), r = rndInt(1, n);
		if (l > r) { int t = l; l = r; r = t; }
		// 解密是 l = ((l0 + x - 1) % n) + 1，反解 l0
		int l0 = ((l - x - 1) % n + n) % n + 1;
		int r0 = ((r - x - 1) % n + n) % n + 1;
		std::fprintf(fi, "%d %d\n", l0, r0);
		std::fprintf(fo, "7\n");
		x = 7;
	}
	std::fclose(fi);
	std::fclose(fo);
}

// P4135：n = 1e5，m = 1e5，数组全是 3，答案只和区间长度奇偶有关
static void genPoemBig(const std::string &dir) {
	const int n = 100000;
	const int m = 100000;
	const int c = 10;
	FILE *fi = openOut(dir + "/p4135.in");
	FILE *fo = openOut(dir + "/p4135.out");
	std::fprintf(fi, "%d %d %d\n", n, c, m);
	for (int i = 1; i <= n; i++) {
		std::fprintf(fi, "3%c", i == n ? '\n' : ' ');
	}
	int x = 0;
	for (int q = 1; q <= m; q++) {
		int l = rndInt(1, n), r = rndInt(1, n);
		if (l > r) { int t = l; l = r; r = t; }
		// 解密是 l = ((l0 + x) % n) + 1，反解 l0
		int l0 = ((l - 1 - x) % n + n) % n + 1;
		int r0 = ((r - 1 - x) % n + n) % n + 1;
		std::fprintf(fi, "%d %d\n", l0, r0);
		int ans = (((r - l + 1) & 1) == 0) ? 1 : 0;
		std::fprintf(fo, "%d\n", ans);
		x = ans;
	}
	std::fclose(fi);
	std::fclose(fo);
}

// P5048：n = 5e5，m = 5e5，数组全是 1，答案就是区间长度
static void genModeCntBig(const std::string &dir) {
	const int n = 500000;
	const int m = 500000;
	FILE *fi = openOut(dir + "/p5048.in");
	FILE *fo = openOut(dir + "/p5048.out");
	std::fprintf(fi, "%d %d\n", n, m);
	for (int i = 1; i <= n; i++) {
		std::fprintf(fi, "1%c", i == n ? '\n' : ' ');
	}
	int lastAns = 0;
	for (int q = 1; q <= m; q++) {
		int l = rndInt(1, n), r = rndInt(1, n);
		if (l > r) { int t = l; l = r; r = t; }
		std::fprintf(fi, "%d %d\n", l ^ lastAns, r ^ lastAns);
		lastAns = r - l + 1;
		std::fprintf(fo, "%d\n", lastAns);
	}
	std::fclose(fi);
	std::fclose(fo);
}

// P4008：1e5 条操作，没有独立期望输出，用两个版本互校
// 注意：第一行要写操作条数，所以先把操作攒进 buffer，最后再补条数
static void genTextEditorBig(const std::string &dir) {
	const int target = 100000;
	std::string buf;
	int ops = 0;
	char tmp[64];
	int len = 0, pos = 0;
	for (int q = 1; q <= target - 2; q++) {
		int kind = rndInt(0, 9);
		int rest = len - pos;
		if (kind < 4) {
			// Insert：一半落在末尾，一半随机位置，锻炼 split
			int ilen = rndInt(1, 200);
			if (rnd32() & 1) { pos = len; } else { pos = rndInt(0, len); }
			std::snprintf(tmp, sizeof(tmp), "Insert %d\n", ilen);
			buf += tmp;
			for (int j = 0; j < ilen; j++) {
				buf.push_back((char) rndInt(33, 126));
			}
			buf.push_back('\n');
			len += ilen;
			ops++;
		} else if (kind < 7 && rest >= 1) {
			// Delete
			int dlen = rndInt(1, std::min(rest, 200));
			std::snprintf(tmp, sizeof(tmp), "Delete %d\n", dlen);
			buf += tmp;
			len -= dlen;
			ops++;
		} else if (kind < 9 && rest >= 1) {
			// Get
			int glen = rndInt(1, std::min(rest, 300));
			std::snprintf(tmp, sizeof(tmp), "Get %d\n", glen);
			buf += tmp;
			ops++;
		} else {
			// Move（也作为无效 Delete/Get 的兜底，保证条数对得上）
			pos = rndInt(0, len);
			std::snprintf(tmp, sizeof(tmp), "Move %d\n", pos);
			buf += tmp;
			ops++;
		}
	}
	// 末尾补一次全文 Get，覆盖整条链的遍历
	if (len > 0) {
		std::snprintf(tmp, sizeof(tmp), "Move 0\nGet %d\n", len);
		buf += tmp;
		ops += 2;
	} else {
		buf += "Move 0\nMove 0\n";
		ops += 2;
	}
	FILE *fi = openOut(dir + "/p4008.in");
	std::fprintf(fi, "%d\n", ops);
	std::fwrite(buf.data(), 1, buf.size(), fi);
	std::fclose(fi);
}

// ---------------- main ----------------

int main(int argc, char *argv[]) {
	if (argc < 2) {
		std::printf("用法: tests.exe check | tests.exe big <目录>\n");
		return 1;
	}
	if (std::strcmp(argv[1], "check") == 0) {
		int fail = 0;
		fail += checkGiveAway();
		fail += checkMagic();
		fail += checkViolet();
		fail += checkModeCnt();
		fail += checkPoem();
		fail += checkTextEditor();
		std::printf(fail == 0 ? "==== 全部对拍通过 ====\n" : "==== 有失败用例 ====\n");
		return fail == 0 ? 0 : 1;
	}
	if (std::strcmp(argv[1], "big") == 0) {
		if (argc < 3) {
			std::printf("需要输出目录\n");
			return 1;
		}
		std::string dir = argv[2];
		genGiveAwayBig(dir);
		std::printf("生成 sp18185.in / sp18185.out\n");
		genMagicBig(dir);
		std::printf("生成 p2801.in / p2801.out\n");
		genVioletBig(dir);
		std::printf("生成 p4168.in / p4168.out\n");
		genPoemBig(dir);
		std::printf("生成 p4135.in / p4135.out\n");
		genModeCntBig(dir);
		std::printf("生成 p5048.in / p5048.out\n");
		genTextEditorBig(dir);
		std::printf("生成 p4008.in（无独立期望）\n");
		return 0;
	}
	std::printf("未知模式\n");
	return 1;
}