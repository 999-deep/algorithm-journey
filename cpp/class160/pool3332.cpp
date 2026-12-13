// 节点池实测：P3332（Code02_QueryKthMaximum1.cpp）用掉多少线段树节点
// 用法：pool3332.exe <n> <m>
// 数据：50% 区间加、50% 区间第 k 大，区间和 k 都随机合法（贴近真实数据）
//
// 这些静态数组不能和别的题放进同一个 exe（合起来 BSS 超过 2GB，Windows 加载失败），
// 所以每个题单独一个小驱动来跑。
// 编译：g++ -std=c++17 -O2 -Wall -Wextra -Wno-unused-function -o pool3332.exe pool3332.cpp

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <algorithm>

#define NO_MAIN
#include "Code02_QueryKthMaximum1.cpp"
#undef NO_MAIN

static uint64_t st = 0x9E3779B97F4A7C15ULL;

static int ri(int lo, int hi) {
	st ^= st << 7;
	st ^= st >> 9;
	return lo + (int) (st % (uint64_t) (hi - lo + 1));
}

int main(int argc, char **argv) {
	n = argc > 1 ? std::atoi(argv[1]) : 50000;
	m = argc > 2 ? std::atoi(argv[2]) : 50000;
	int adds = 0;
	for (int i = 1; i <= m; i++) {
		if (i % 2 == 1) {
			ques[i][0] = 1;
			ques[i][1] = ri(1, n);
			ques[i][2] = ri(ques[i][1], n);
			ques[i][3] = ri(-n, n);
			adds++;
		} else {
			ques[i][0] = 2;
			ques[i][1] = 1;
			ques[i][2] = n;
			ques[i][3] = 1; // k=1 永远合法，且查询会走满整棵外层树
		}
	}
	std::printf("n=%d m=%d adds=%d MAXT=%d\n", n, m, adds, MAXT);
	std::fflush(stdout);
	prepare();
	std::printf("prepare done, s=%d\n", s);
	std::fflush(stdout);
	for (int i = 1; i <= m; i++) {
		if (ques[i][0] == 1) {
			outerAdd((int) ques[i][1], (int) ques[i][2], (int) ques[i][3], 1, s, 1);
		} else {
			outerQuery((int) ques[i][1], (int) ques[i][2], 1, 1, s, 1);
		}
		if (i % (m / 10 == 0 ? 1 : m / 10) == 0) {
			std::printf("  after %d ops: nodes=%d (%.1f%% of MAXT)\n", i, cnt, 100.0 * cnt / MAXT);
			std::fflush(stdout);
		}
	}
	std::printf("3332 pool: nodes=%d / MAXT=%d %s\n", cnt, MAXT, cnt > MAXT ? "OVERFLOW" : "ok");
	return 0;
}