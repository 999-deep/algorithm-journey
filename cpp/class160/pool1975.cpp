// 节点池实测：P1975（Code06_LineUp1.cpp）
// 编译：g++ -std=c++17 -O2 -Wall -Wextra -Wno-unused-function -o pool1975.exe pool1975.cpp

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <algorithm>

#define NO_MAIN
#include "Code06_LineUp1.cpp"
#undef NO_MAIN

static uint64_t st = 0x082EFA98EC4E6C89ULL;

static int ri(int lo, int hi) {
	st ^= st << 7;
	st ^= st >> 9;
	return lo + (int) (st % (uint64_t) (hi - lo + 1));
}

int main() {
	n = 20000;
	m = 2000;
	for (int i = 1; i <= n; i++) {
		arr[i] = ri(1, 1000000000);
	}
	std::printf("1975 setup...\n");
	std::fflush(stdout);
	prepare();
	for (int i = 2; i <= n; i++) {
		ans += query(1, i - 1, arr[i] + 1, s);
	}
	for (int i = 1; i <= m; i++) {
		int a = ri(1, n), b = ri(1, n);
		if (a > b) {
			std::swap(a, b);
		}
		compute(a, b);
	}
	std::printf("1975 pool: nodes=%d / MAXT=%d %s (ans=%d)\n", cnt, MAXT, cnt > MAXT ? "OVERFLOW" : "ok", ans);
	return 0;
}