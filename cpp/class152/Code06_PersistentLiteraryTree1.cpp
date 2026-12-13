// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  Code06_PersistentLiteraryTree1
// 可持久化文艺平衡树，FHQ-Treap实现，java版（洛谷 P5055）
// 一开始序列为空，实现如下操作，操作一共发生n次
// v 1 x y : 基于v版本的序列，在第x个数后插入y，生成新版本的序列
// v 2 x   : 基于v版本的序列，删除第x个数，生成新版本的序列
// v 3 x y : 基于v版本的序列，范围[x,y]所有数字翻转，生成新版本的序列
// v 4 x y : 基于v版本的序列，查询范围[x,y]所有数字的和，生成新版本的序列状况=v版本状况
// 不管什么操作，都基于某个v版本，操作完成后得到新版本的序列，但v版本不会变化
// 每种操作给定的参数都是有效的，插入数字的范围[-10^6, +10^6]
// 1 <= n <= 2 * 10^5
// 本题目要求强制在线，具体规则可以打开测试链接查看
// 测试链接 : https://www.luogu.com.cn/problem/P5055
// 原文件  ：src/class152/Code06_PersistentLiteraryTree1.java（提交时类名改 Main）
// 编译    ：g++ -std=c++17 -O2 -Wall Code06_PersistentLiteraryTree1.cpp -o c06a
// 说明    ：成员名 reverse 与 std::reverse 重名，但类作用域内成员优先，
//           不会冲突，按原 Java 名字保留。java 的 long 一律换成 long long。
// ============================================================
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <algorithm>

using namespace std;

// 保留原 Java 类名
//
// 数组上限沿用原版；对拍时可用 CLASS152_MAXN / CLASS152_MAXM 在 include 之前
// 覆盖，避免四个可持久化版本的大静态数组超过 PE 的 2GB 静态段重定位上限。
#ifndef CLASS152_MAXN
#define CLASS152_MAXN 200001
#endif
#ifndef CLASS152_MAXM
#define CLASS152_MAXM (CLASS152_MAXN * 100)
#endif

struct Code06_PersistentLiteraryTree1 {

	static const int MAXN = CLASS152_MAXN;

	static const int MAXM = CLASS152_MAXM;

	inline static int cnt = 0;

	inline static int head[MAXN];

	inline static int key[MAXM];

	inline static int left[MAXM];

	inline static int right[MAXM];

	inline static int size[MAXM];

	inline static bool reverse[MAXM];

	inline static long long sum[MAXM];

	inline static double priority[MAXM];

	// 静态数组统一在 init() 里清零，算法函数里不 memset
	static void init() {
		for (int i = 0; i <= cnt; i++) {
			key[i] = 0;
			left[i] = 0;
			right[i] = 0;
			size[i] = 0;
			reverse[i] = false;
			sum[i] = 0;
			priority[i] = 0.0;
		}
		cnt = 0;
		head[0] = 0;
	}

	static int copy(int i) {
		key[++cnt] = key[i];
		left[cnt] = left[i];
		right[cnt] = right[i];
		size[cnt] = size[i];
		reverse[cnt] = reverse[i];
		sum[cnt] = sum[i];
		priority[cnt] = priority[i];
		return cnt;
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
		sum[i] = sum[left[i]] + sum[right[i]] + key[i];
	}

	static void down(int i) {
		if (reverse[i]) {
			if (left[i] != 0) {
				left[i] = copy(left[i]);
				reverse[left[i]] = !reverse[left[i]];
			}
			if (right[i] != 0) {
				right[i] = copy(right[i]);
				reverse[right[i]] = !reverse[right[i]];
			}
			int tmp = left[i];
			left[i] = right[i];
			right[i] = tmp;
			reverse[i] = false;
		}
	}

	static void split(int l, int r, int i, int rank) {
		if (i == 0) {
			right[l] = left[r] = 0;
		} else {
			i = copy(i);
			down(i);
			if (size[left[i]] + 1 <= rank) {
				right[l] = i;
				split(i, r, right[i], rank - size[left[i]] - 1);
			} else {
				left[r] = i;
				split(l, i, left[i], rank);
			}
			up(i);
		}
	}

	static int merge(int l, int r) {
		if (l == 0 || r == 0) {
			return l + r;
		}
		if (priority[l] >= priority[r]) {
			l = copy(l);
			down(l);
			right[l] = merge(right[l], r);
			up(l);
			return l;
		} else {
			r = copy(r);
			down(r);
			left[r] = merge(l, left[r]);
			up(r);
			return r;
		}
	}

	static void solve(FILE* src = stdin, FILE* dst = stdout) {
		FastReader in(src);
		FastWriter out(dst);
		srand((unsigned) time(nullptr));
		int n = (int) in.readLong();
		long long lastAns = 0;
		for (int i = 1, version, op, x = 0, y = 0, l, m, lm, r; i <= n; i++) {
			version = (int) in.readLong();
			op = (int) in.readLong();
			x = (int) (in.readLong() ^ lastAns); // 强制在线的规则
			if (op != 2) {
				y = (int) (in.readLong() ^ lastAns); // 强制在线的规则
			}
			if (op == 1) {
				split(0, 0, head[version], x);
				l = right[0];
				r = left[0];
				left[0] = right[0] = 0; // 保证0版本始终是空树
				key[++cnt] = (int) y;
				size[cnt] = 1;
				sum[cnt] = y;
				priority[cnt] = (double) rand() / RAND_MAX;
				head[i] = merge(merge(l, cnt), r);
			} else if (op == 2) {
				split(0, 0, head[version], x);
				lm = right[0];
				r = left[0];
				split(0, 0, lm, x - 1);
				l = right[0];
				m = left[0];
				left[0] = right[0] = 0; // 保证0版本始终是空树
				head[i] = merge(l, r);
			} else if (op == 3) {
				split(0, 0, head[version], y);
				lm = right[0];
				r = left[0];
				split(0, 0, lm, x - 1);
				l = right[0];
				m = left[0];
				left[0] = right[0] = 0; // 保证0版本始终是空树
				reverse[m] = !reverse[m];
				head[i] = merge(merge(l, m), r);
			} else {
				split(0, 0, head[version], y);
				lm = right[0];
				r = left[0];
				split(0, 0, lm, x - 1);
				l = right[0];
				m = left[0];
				left[0] = right[0] = 0; // 保证0版本始终是空树
				lastAns = sum[m];
				out.println(lastAns);
				head[i] = merge(merge(l, m), r);
			}
		}
		out.flush();
	}

	// 快读
	struct FastReader {
		FILE* is;
		char inbuf[1024];
		int lenbuf = 0;
		int ptrbuf = 0;

		FastReader(FILE* f = stdin) : is(f), lenbuf(0), ptrbuf(0) {
		}

		int readByte() {
			if (lenbuf == -1) {
				return -1;
			}
			if (ptrbuf >= lenbuf) {
				ptrbuf = 0;
				lenbuf = (int) fread(inbuf, 1, 1024, is);
				if (lenbuf <= 0) {
					return -1;
				}
			}
			return (unsigned char) inbuf[ptrbuf++];
		}

		long long readLong() {
			long long num = 0;
			int b;
			bool minus = false;
			while ((b = readByte()) != -1 && !((b >= '0' && b <= '9') || b == '-'))
				;
			if (b == '-') {
				minus = true;
				b = readByte();
			}
			while (true) {
				if (b >= '0' && b <= '9') {
					num = num * 10 + (b - '0');
				} else {
					return minus ? -num : num;
				}
				b = readByte();
			}
		}
	};

	// 快写
	struct FastWriter {
		static const int BUF_SIZE = 1 << 13;
		char buf[BUF_SIZE];
		FILE* os;
		int cur = 0;

		FastWriter(FILE* f = stdout) : os(f), cur(0) {
		}

		// 移植 bug 修正（2026-12-11）：原生成版缓冲写满时只调了 fflush(os)，
		// 没有把 buf 里已缓冲的字节 fwrite 出去，缓冲满之后的数据会整体丢掉。
		// 这里改成「先写出 cur 字节、再清零」，与 java 的 innerflush 一致。
		void write(char c) {
			if (cur == BUF_SIZE) {
				fwrite(buf, 1, (size_t) cur, os);
				cur = 0;
			}
			buf[cur++] = c;
		}

		void write(long long num) {
			if (cur > BUF_SIZE - 21) {
				fwrite(buf, 1, (size_t) cur, os);
				cur = 0;
			}
			if (num == 0) {
				buf[cur++] = '0';
				return;
			}
			if (num < 0) {
				buf[cur++] = '-';
				num = -num;
			}
			char tmp[21];
			int len = 0;
			while (num > 0) {
				tmp[len++] = (char) ('0' + (int) (num % 10));
				num /= 10;
			}
			while (len > 0) {
				buf[cur++] = tmp[--len];
			}
		}

		void println(long long num) {
			write(num);
			write('\n');
		}

		void flush() {
			fwrite(buf, 1, (size_t) cur, os);
			cur = 0;
			fflush(os);
		}
	};
};

#ifndef NO_MAIN
int main() {
	Code06_PersistentLiteraryTree1::init();
	Code06_PersistentLiteraryTree1::solve();
	return 0;
}
#endif