// ============================================================
// 第 112 集【扩展】线段树专题3-线段树维护更多类型的信息  ·  Code04_DoubleString
// 题目：科学计数法 double 的读入（无评测链接，IO 工具演示）
//   演示「按行切词再 parse」可以正确读入 10.203E+0000 这类科学计数法数字。
// 题目链接：https://oi-wiki.org/lang/java-pro/（原 java 注释给出的参考链接）
// 原文件  ：src/class112/Code04_DoubleString.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code04_DoubleString.cpp -o Code04
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 读取科学计数法表达的double数字
// 如果输入的字符串代表double数字的科学计数法形式
// 用StreamTokenizer读取会出错
// 用StringTokenizer读取正确但比较费内存
// 参考链接 : https://oi-wiki.org/lang/java-pro/
//
// C++ 移植说明：
// C++ 没有 StreamTokenizer，而 cin / scanf("%lf") / stod 本身就能正确解析
// 1.0E+0003 这种科学计数法，所以原 java 里「StreamTokenizer 读错」的坑在 C++
// 不存在。下面仍然保留 test1 / test2 两个版本，方便对照：
//   test1 —— 对应原 java 的 StreamTokenizer 版本，这里用 scanf("%lf") 实现；
//   test2 —— 对应原 java 的 StringTokenizer 版本，这里用 Kattio 逐行切词实现。

struct Code04_DoubleString {

	public:
	// Kattio类IO效率很好，但还是不如StreamTokenizer
	// 只有StreamTokenizer无法正确处理时，才考虑使用这个类
	// 参考链接 : https://oi-wiki.org/lang/java-pro/
	struct Kattio {

		istream* r;
		istringstream st;
		string line;
		string tok;

		Kattio(istream& i) : r(&i) {}

		string next() {
			while (true) {
				if (st >> tok) {
					return tok;
				}
				if (!getline(*r, line)) {
					return string();
				}
				st.clear();
				st.str(line);
			}
		}

		int nextInt() {
			string s = next();
			return s.empty() ? 0 : stoi(s);
		}

		double nextDouble() {
			string s = next();
			return s.empty() ? 0.0 : stod(s);
		}

		long long nextLong() {
			string s = next();
			return s.empty() ? 0LL : stoll(s);
		}
	};

	/*
	输入如下
	5
	10.203E+0000
	5.6920E+0001
	30.888E-0001
	400.20E+0002
	0.2373E-0002
	 */
	static void main() {
		// test1();
		test2();
	}

	// StreamTokenizer无法正确读取
	// C++ 的 scanf("%lf") 能正确读取科学计数法，这里用它等价演示
	static void test1() {
		printf("测试StreamTokenizer\n");
		printf("输入 : \n");
		int n;
		if (scanf("%d", &n) != 1) {
			return;
		}
		double num;
		for (int i = 1; i <= n; i++) {
			if (scanf("%lf", &num) != 1) {
				return;
			}
			printf("%g\n", num);
		}
	}

	// StringTokenizer可以正确读取
	static void test2() {
		printf("测试StringTokenizer\n");
		printf("输入 : \n");
		Kattio io(cin);
		int n = io.nextInt();
		double num;
		for (int i = 1; i <= n; i++) {
			num = io.nextDouble();
			printf("%g\n", num);
		}
	}
};

#ifndef NO_MAIN
int main() {
	Code04_DoubleString::main();
	return 0;
}
#endif