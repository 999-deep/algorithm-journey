// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  Code05_PersistentFHQTreap1
// 可持久化平衡树，FHQ-Treap实现，不用词频压缩，java版（洛谷 P3835）
// 认为一开始是0版本的树，为空树，实现如下操作，操作一共发生n次
// v 1 x : 基于v版本的树，增加一个x，生成新版本的树
// v 2 x : 基于v版本的树，删除一个x，生成新版本的树
// v 3 x : 基于v版本的树，查询x的排名，生成新版本的树状况=v版本状况
// v 4 x : 基于v版本的树，查询数据中排名为x的数，生成新版本的树状况=v版本状况
// v 5 x : 基于v版本的树，查询x的前驱，生成新版本的树状况=v版本状况
// v 6 x : 基于v版本的树，查询x的后继，生成新版本的树状况=v版本状况
// 不管什么操作，都基于某个v版本，操作完成后得到新版本的树，但v版本不会变化
// 如果x的前驱不存在，返回-2^31 + 1，如果x的后继不存在，返回+2^31 - 1
// 1 <= n <= 5 * 10^5
// -10^9 <= x <= +10^9
// 测试链接 : https://www.luogu.com.cn/problem/P3835
// 原文件  ：src/class152/Code05_PersistentFHQTreap1.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_PersistentFHQTreap1.cpp -o c05a
//           （节点上限 500001*50，数组偏大，建议加 -Wl,--stack,268435456）
// 输入    ：第一行 n，之后 n 行 v op x（无强制在线，x 直接读）
// 移植说明：java 的 InputStream/OutputStream 换 FILE*；FastWriter 的三个 java
//           构造（Writer、文件路径）在 C++ 里合并成一个 FILE* 构造。
// ============================================================
#include <cstdio>
#include <cstdlib>
#include <ctime>
#include <climits>
#include <algorithm>

using namespace std;

// 保留原 Java 类名，类写成 struct，字段全 public
//
// 数组上限沿用原版 500001 / 500001*50；对拍时可用 CLASS152_MAXN / CLASS152_MAXM
// 在 include 之前覆盖，避免四个可持久化版本的大静态数组加起来超过 PE 的 2GB
// 静态段重定位上限（单独编译本文件时用默认值，与原版完全一致）。
#ifndef CLASS152_MAXN
#define CLASS152_MAXN 500001
#endif
#ifndef CLASS152_MAXM
#define CLASS152_MAXM (CLASS152_MAXN * 50)
#endif

struct Code05_PersistentFHQTreap1 {

	static const int MAXN = CLASS152_MAXN;

	static const int MAXM = CLASS152_MAXM;

	inline static int cnt = 0;

	inline static int head[MAXN];

	inline static int key[MAXM];

	inline static int left[MAXM];

	inline static int right[MAXM];

	inline static int size[MAXM];

	inline static double priority[MAXM];

	// 静态数组统一在 init() 里清零，算法函数里不 memset
	static void init() {
		for (int i = 0; i <= cnt; i++) {
			key[i] = 0;
			left[i] = 0;
			right[i] = 0;
			size[i] = 0;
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
		priority[cnt] = priority[i];
		return cnt;
	}

	static void up(int i) {
		size[i] = size[left[i]] + size[right[i]] + 1;
	}

	static void split(int l, int r, int i, int num) {
		if (i == 0) {
			right[l] = left[r] = 0;
		} else {
			i = copy(i);
			if (key[i] <= num) {
				right[l] = i;
				split(i, r, right[i], num);
			} else {
				left[r] = i;
				split(l, i, left[i], num);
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
			right[l] = merge(right[l], r);
			up(l);
			return l;
		} else {
			r = copy(r);
			left[r] = merge(l, left[r]);
			up(r);
			return r;
		}
	}

	// v : 新生成的版本编号
	// i : 基于的历史版本，树的头节点编号
	// num : 加入的数字
	static void add(int v, int i, int num) {
		split(0, 0, i, num);
		int l = right[0];
		int r = left[0];
		// 后续可能基于0版本，去生成新版本的树，所以一定要清空，保证0版本始终是空树
		left[0] = right[0] = 0;
		key[++cnt] = num;
		size[cnt] = 1;
		priority[cnt] = (double) rand() / RAND_MAX;
		head[v] = merge(merge(l, cnt), r);
	}

	// v : 新生成的版本编号
	// i : 基于的历史版本，树的头节点编号
	// num : 加入的数字
	static void remove(int v, int i, int num) {
		split(0, 0, i, num);
		int lm = right[0];
		int r = left[0];
		split(0, 0, lm, num - 1);
		int l = right[0];
		int m = left[0];
		// 后续可能基于0版本，去生成新版本的树，所以一定要清空，保证0版本始终是空树
		left[0] = right[0] = 0;
		head[v] = merge(merge(l, merge(left[m], right[m])), r);
	}

	static int small(int i, int num) {
		if (i == 0) {
			return 0;
		}
		if (key[i] >= num) {
			return small(left[i], num);
		} else {
			return size[left[i]] + 1 + small(right[i], num);
		}
	}

	static int index(int i, int x) {
		if (size[left[i]] >= x) {
			return index(left[i], x);
		} else if (size[left[i]] + 1 < x) {
			return index(right[i], x - size[left[i]] - 1);
		} else {
			return key[i];
		}
	}

	static int pre(int i, int num) {
		if (i == 0) {
			return INT_MIN + 1;
		}
		if (key[i] >= num) {
			return pre(left[i], num);
		} else {
			return max(key[i], pre(right[i], num));
		}
	}

	static int post(int i, int num) {
		if (i == 0) {
			return INT_MAX;
		}
		if (key[i] <= num) {
			return post(right[i], num);
		} else {
			return min(key[i], post(left[i], num));
		}
	}

	static void solve(FILE* src = stdin, FILE* dst = stdout) {
		FastReader in(src);
		FastWriter out(dst);
		srand((unsigned) time(nullptr));
		int n = in.readInt();
		for (int i = 1, version, op, x; i <= n; i++) {
			version = in.readInt();
			op = in.readInt();
			x = in.readInt();
			if (op == 1) {
				add(i, head[version], x);
			} else if (op == 2) {
				remove(i, head[version], x);
			} else {
				head[i] = head[version];
				if (op == 3) {
					out.println(small(head[i], x) + 1);
				} else if (op == 4) {
					out.println(index(head[i], x));
				} else if (op == 5) {
					out.println(pre(head[i], x));
				} else {
					out.println(post(head[i], x));
				}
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
			// java 版这里抛 InputMismatchException，C++ 里直接返回 -1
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

		int readInt() {
			return (int) readLong();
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
		FILE* out;
		int ptr = 0;

		FastWriter(FILE* f = stdout) : out(f), ptr(0) {
			for (int i = 0; i < BUF_SIZE; i++) {
				buf[i] = 0;
			}
		}

		FastWriter& write(char b) {
			buf[ptr++] = b;
			if (ptr == BUF_SIZE) {
				innerflush();
			}
			return *this;
		}

		FastWriter& write(const char* s) {
			for (int i = 0; s[i] != '\0'; i++) {
				buf[ptr++] = s[i];
				if (ptr == BUF_SIZE) {
					innerflush();
				}
			}
			return *this;
		}

		static int countDigits(long long l) {
			if (l >= 1000000000000000000LL) {
				return 19;
			}
			if (l >= 100000000000000000LL) {
				return 18;
			}
			if (l >= 10000000000000000LL) {
				return 17;
			}
			if (l >= 1000000000000000LL) {
				return 16;
			}
			if (l >= 100000000000000LL) {
				return 15;
			}
			if (l >= 10000000000000LL) {
				return 14;
			}
			if (l >= 1000000000000LL) {
				return 13;
			}
			if (l >= 100000000000LL) {
				return 12;
			}
			if (l >= 10000000000LL) {
				return 11;
			}
			if (l >= 1000000000LL) {
				return 10;
			}
			if (l >= 100000000LL) {
				return 9;
			}
			if (l >= 10000000LL) {
				return 8;
			}
			if (l >= 1000000LL) {
				return 7;
			}
			if (l >= 100000LL) {
				return 6;
			}
			if (l >= 10000LL) {
				return 5;
			}
			if (l >= 1000LL) {
				return 4;
			}
			if (l >= 100LL) {
				return 3;
			}
			if (l >= 10LL) {
				return 2;
			}
			return 1;
		}

		FastWriter& write(long long x) {
			if (ptr + 21 >= BUF_SIZE) {
				innerflush();
			}
			if (x < 0) {
				write((char) '-');
				x = -x;
			}
			int d = countDigits(x);
			for (int i = ptr + d - 1; i >= ptr; i--) {
				buf[i] = (char) ('0' + (int) (x % 10));
				x /= 10;
			}
			ptr += d;
			return *this;
		}

		FastWriter& writeln(long long x) {
			return write(x).writeln();
		}

		FastWriter& writeln() {
			return write((char) '\n');
		}

		void innerflush() {
			fwrite(buf, 1, (size_t) ptr, out);
			ptr = 0;
		}

		void flush() {
			innerflush();
			fflush(out);
		}

		FastWriter& println(long long x) {
			return writeln(x);
		}
	};
};

#ifndef NO_MAIN
int main() {
	Code05_PersistentFHQTreap1::init();
	Code05_PersistentFHQTreap1::solve();
	return 0;
}
#endif