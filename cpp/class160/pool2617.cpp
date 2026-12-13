// 节点池实测：P2617（Code05_DynamicRankings1.cpp）
// 编译：g++ -std=c++17 -O2 -Wall -Wextra -Wno-unused-function -o pool2617.exe pool2617.cpp

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <algorithm>

#define NO_MAIN
#include "Code05_DynamicRankings1.cpp"
#undef NO_MAIN

static uint64_t st = 0xA4093822299F31D0ULL;

static int ri(int lo, int hi) {
	st ^= st << 7;
	st ^= st >> 9;
	return lo + (int) (st % (uint64_t) (hi - lo + 1));
}

int main() {
	n = 100000;
	m = 100000;
	for (int i = 1; i <= n; i++) {
		arr[i] = ri(0, 1000000000);
	}
	for (int i = 1; i <= m; i++) {
		if (ri(0, 1) == 0) {
			ques[i][0] = 1;
			ques[i][1] = ri(1, n);
			ques[i][2] = n;
			ques[i][3] = ri(1, n - ques[i][1] + 1);
		} else {
			ques[i][0] = 2;
			ques[i][1] = ri(1, n);
			ques[i][2] = ri(0, 1000000000);
		}
	}
	std::printf("2617 setup...\n");
	std::fflush(stdout);
	prepare();
	for (int i = 1; i <= m; i++) {
		if (ques[i][0] == 1) {
			number(ques[i][1], ques[i][2], ques[i][3]);
		} else {
			update(ques[i][1], ques[i][2]);
		}
	}
	std::printf("2617 pool: nodes=%d / MAXT=%d %s\n", cntt, MAXT, cntt > MAXT ? "OVERFLOW" : "ok");
	return 0;
}