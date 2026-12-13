// ============================================================
// 第 152 集【扩展】有序表专题5-FHQ Treap  ·  Code03_TextEditor3
// 文本编辑器，能通过的java版本（洛谷 P4008「文本编辑器」）
// 一开始文本为空，光标在文本开头，也就是1位置，请实现如下6种操作
// Move k     : 将光标移动到第k个字符之后，操作保证光标不会到非法位置
// Insert n s : 在光标处插入长度为n的字符串s，光标位置不变
// Delete n   : 删除光标后的n个字符，光标位置不变，操作保证有足够字符
// Get n      : 输出光标后的n个字符，光标位置不变，操作保证有足够字符
// Prev       : 光标前移一个字符，操作保证光标不会到非法位置
// Next       : 光标后移一个字符，操作保证光标不会到非法位置
// Insert操作时，字符串s中ASCII码在[32,126]范围上的字符一定有n个，其他字符请过滤掉
// 测试链接 : https://www.luogu.com.cn/problem/P4008
// 提交以下的code，提交时请把类名改成"Main"，可以通过所有测试用例
// 一个能通过的版本，连数组都自己写扩容逻辑，IO彻底重写，看看就好
// 讲解172，讲解块状链表时，本题又讲了一遍，分块的方法，可以通过所有测试用例，更有学习意义
// 原文件  ：src/class152/Code03_TextEditor3.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code03_TextEditor3.cpp -o c03c
//           （2e6 个节点递归较深，建议加 -Wl,--stack,268435456）
// 移植说明：
//  1) java 的 InputStream/OutputStream 换成 FILE*，solve(src, dst) 带默认参数，
//     tests.cpp 可以用临时文件端到端验证；
//  2) java 的 Arrays.copyOf 扩容写成同语义的 grow()（新数组其余位置补 0），
//     用 cap 记住当前容量（java 里是 key.length）；
//  3) 原版 case 'D' / case 'G' 里的 `l = i + 1; r = i + n;` 是赋值后从不使用的
//     废代码，C++ 开 -Wall 会报 unused-but-set-variable，已删除并保留此说明。
// ============================================================
#include <cstdio>
#include <cstdlib>
#include <cmath>
#include <climits>
#include <ctime>

using namespace std;

// 保留原 Java 类名，类写成 struct，字段全 public
struct Code03_TextEditor3 {

	inline static FILE* is = stdin;
	inline static char inbuf[1024];
	inline static char str[16];
	inline static int lenbuf = 0, ptrbuf = 0, b = 0;
	// 说明：原文里 out 声明在 FastWriter 之前，C++ 的静态数据成员要求类型完整，
	// 所以 out 的声明挪到文件后面（FastWriter 定义之后），语义完全一样。

	inline static char* key = nullptr;
	inline static int* lc = nullptr;
	inline static int* rc = nullptr;
	inline static int* sz = nullptr;
	inline static double* priority = nullptr;
	inline static int head = 0, no = 0;
	// 数组当前容量，对应 java 里的 key.length
	inline static int cap = 1;

	// 静态数组不在算法函数里 memset：数组是 new 出来的，统一在 init() 里重建
	static void init() {
		delete[] key;
		delete[] lc;
		delete[] rc;
		delete[] sz;
		delete[] priority;
		cap = 1;
		key = new char[cap]();
		lc = new int[cap]();
		rc = new int[cap]();
		sz = new int[cap]();
		priority = new double[cap]();
		head = 0;
		no = 0;
		lenbuf = 0;
		ptrbuf = 0;
		b = 0;
		out.tr = 0;
		out.os = stdout;
		is = stdin;
	}

	// java: Arrays.copyOf(x, no << 1)，多出来的位置补 0
	static int create(char k) {
		if (++no == cap) {
			int newCap = no << 1;
			char* nk = new char[newCap]();
			int* nlc = new int[newCap]();
			int* nrc = new int[newCap]();
			int* nsz = new int[newCap]();
			double* npr = new double[newCap]();
			for (int i = 0; i < no; i++) {
				nk[i] = key[i];
				nlc[i] = lc[i];
				nrc[i] = rc[i];
				nsz[i] = sz[i];
				npr[i] = priority[i];
			}
			delete[] key;
			delete[] lc;
			delete[] rc;
			delete[] sz;
			delete[] priority;
			key = nk;
			lc = nlc;
			rc = nrc;
			sz = nsz;
			priority = npr;
			cap = newCap;
		}
		key[no] = k;
		sz[no] = 1;
		priority[no] = (double) rand() / RAND_MAX;
		return no;
	}

	static void up(int i) {
		sz[i] = sz[lc[i]] + sz[rc[i]] + 1;
	}

	static void split(int l, int r, int i, int rk) {
		if (i == 0) {
			rc[l] = lc[r] = 0;
			return;
		}
		if (sz[lc[i]] + 1 <= rk) {
			rc[l] = i;
			split(i, r, rc[i], rk - sz[lc[i]] - 1);
		} else {
			lc[r] = i;
			split(l, i, lc[i], rk);
		}
		up(i);
	}

	static int merge(int l, int r) {
		if (l == 0 || r == 0) {
			return l + r;
		}
		if (priority[l] >= priority[r]) {
			rc[l] = merge(rc[l], r);
			up(l);
			return l;
		} else {
			lc[r] = merge(l, lc[r]);
			up(r);
			return r;
		}
	}

	static void inorder(int i) {
		if (i == 0) {
			return;
		}
		inorder(lc[i]);
		out.write(key[i]);
		inorder(rc[i]);
	}

	static void solve(FILE* src = stdin, FILE* dst = stdout) {
		is = src;
		out.os = dst;
		srand((unsigned) time(nullptr));
		int i = 0, n, l, r, lx, mx, rx;
		char c;
		int op = nextInt();
		while (op-- > 0) {
			switch (next()) {
			case 'M':
				i = nextInt();
				break;
			case 'I':
				split(0, 0, head, i);
				l = rc[0];
				r = lc[0];
				n = nextInt();
				while (n > 0) {
					c = (char) readByte();
					if (c < 32) {
						continue;
					}
					l = merge(l, create(c));
					n--;
				}
				head = merge(l, r);
				break;
			case 'D':
				n = nextInt();
				split(0, 0, head, i);
				lx = rc[0];
				mx = lc[0];
				split(0, 0, mx, n);
				mx = rc[0];
				rx = lc[0];
				head = merge(lx, rx);
				break;
			case 'G':
				n = nextInt();
				split(0, 0, head, i);
				lx = rc[0];
				mx = lc[0];
				split(0, 0, mx, n);
				mx = rc[0];
				rx = lc[0];
				inorder(mx);
				out.writeln();
				head = merge(merge(lx, mx), rx);
				break;
			case 'P':
				i--;
				break;
			default:
				i++;
				break;
			}
		}
		out.flush();
	}

	static int readByte() {
		if (ptrbuf == lenbuf) {
			ptrbuf = 0;
			lenbuf = (int) fread(inbuf, 1, 1024, is);
			if (lenbuf <= 0)
				return -1;
		}
		return (unsigned char) inbuf[ptrbuf++];
	}

	static char next() {
		while ((b = readByte()) < 33)
			;
		int i = 0;
		while (b > 32) {
			str[i++] = (char) b;
			b = readByte();
		}
		return str[0];
	}

	static int nextInt() {
		while ((b = readByte()) < 33)
			;
		int num = b - '0';
		while ((b = readByte()) > 32)
			num = num * 10 + (b - '0');
		return num;
	}

	struct FastWriter {
		FILE* os;
		int tr;
		static const int BUF_SIZE = 8192;
		char buf[BUF_SIZE];

		// java 里 os/tr/buf 都用字段初值；C++ 嵌套类带默认成员初始化时，
		// 类内的静态成员 out 会触发编译限制，这里改成构造函数，行为一致
		FastWriter() : os(stdout), tr(0) {
			for (int i = 0; i < BUF_SIZE; i++) {
				buf[i] = 0;
			}
		}

		int countDigits(int v) {
			if (v >= 100000) {
				if (v >= 10000000) {
					return v >= 100000000 ? (v >= 1000000000 ? 10 : 9) : 8;
				}
				return v >= 1000000 ? 7 : 6;
			}
			if (v >= 1000) {
				return v >= 10000 ? 5 : 4;
			}
			return v >= 100 ? 3 : (v >= 10 ? 2 : 1);
		}

		int countDigits(long long v) {
			return v >= 10000000000LL ? 10 + countDigits((int) (v / 10000000000LL))
					: v >= 1000000000 ? 10 : countDigits((int) v);
		}

		FastWriter& write(char ch) {
			buf[tr++] = ch;
			if (tr == BUF_SIZE)
				innerflush();
			return *this;
		}

		FastWriter& write(int x) {
			if (x == INT_MIN) {
				return write((long long) x);
			}
			if (tr + 12 >= BUF_SIZE)
				innerflush();
			if (x < 0) {
				write((char) '-');
				x = -x;
			}
			int d = countDigits(x);
			for (int i = tr + d - 1; i >= tr; i--) {
				buf[i] = (char) ('0' + x % 10);
				x /= 10;
			}
			tr += d;
			return *this;
		}

		FastWriter& write(long long x) {
			if (tr + 21 >= BUF_SIZE)
				innerflush();
			if (x < 0) {
				write((char) '-');
				x = -x;
			}
			int d = countDigits(x);
			for (int i = tr + d - 1; i >= tr; i--) {
				buf[i] = (char) ('0' + (int) (x % 10));
				x /= 10;
			}
			tr += d;
			return *this;
		}

		FastWriter& write(double x, int precision) {
			if (x < 0) {
				write((char) '-');
				x = -x;
			}
			x += pow(10, -precision) / 2;
			write((long long) x).write(".");
			x -= (long long) x;
			for (int i = 0; i < precision; i++) {
				x *= 10;
				write((char) ('0' + (int) x));
				x -= (int) x;
			}
			return *this;
		}

		FastWriter& write(const char* s) {
			for (int i = 0; s[i] != '\0'; i++) {
				buf[tr++] = s[i];
				if (tr == BUF_SIZE)
					innerflush();
			}
			return *this;
		}

		void print(char ch) {
			write(ch);
		}

		void print(const char* s) {
			write(s);
		}

		void print(int x) {
			write(x);
		}

		void print(long long x) {
			write(x);
		}

		void print(double x, int precision) {
			write(x, precision);
		}

		void writeln() {
			write((char) '\n');
		}

		void println(char ch) {
			write(ch).writeln();
		}

		void println(int x) {
			write(x).writeln();
		}

		void println(long long x) {
			write(x).writeln();
		}

		void println(double x, int precision) {
			write(x, precision).writeln();
		}

		void println(const char* s) {
			write(s).writeln();
		}

		void innerflush() {
			fwrite(buf, 1, (size_t) tr, os);
			tr = 0;
		}

		void flush() {
			innerflush();
			fflush(os);
		}
	};

		inline static FastWriter out;
};

#ifndef NO_MAIN
int main() {
	Code03_TextEditor3::init();
	Code03_TextEditor3::solve();
	return 0;
}
#endif