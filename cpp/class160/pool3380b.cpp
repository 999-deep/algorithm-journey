// 节点池实测：P3380 线段树套替罪羊树（Code03_SegmentWithBalanced1.cpp）
// 编译：g++ -std=c++17 -O2 -Wall -Wextra -Wno-unused-function -o pool3380b.exe pool3380b.cpp

#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <algorithm>

#define NO_MAIN
#include "Code03_SegmentWithBalanced1.cpp"
#undef NO_MAIN

static uint64_t st = 0x243F6A8885A308D3ULL;

static int ri(int lo, int hi) {
	st ^= st << 7;
	st ^= st >> 9;
	return lo + (int) (st % (uint64_t) (hi - lo + 1));
}

int main() {
	n = 200000;
	m = 200000;
	for (int i = 1; i <= n; i++) {
		arr[i] = ri(0, 100000000);
	}
	std::printf("3380(balanced) setup...\n");
	std::fflush(stdout);
	for (int i = 1; i <= n; i++) {
		add(i, arr[i], 1, n, 1);
	}
	for (int i = 1; i <= m; i++) {
		int t = ri(1, 4);
		int x = ri(1, n);
		if (t == 3) {
			int v = ri(0, 100000000);
			update(x, v, 1, n, 1);
			arr[x] = v; // 和 main 里保持一致
		} else if (t == 4) {
			pre(x, n, ri(0, 100000000), 1, n, 1);
		} else {
			small(x, n, ri(0, 100000000), 1, n, 1);
		}
	}
	std::printf("3380(balanced) pool: nodes=%d / MAXT=%d %s\n", cntn, MAXT, cntn > MAXT ? "OVERFLOW" : "ok");
	return 0;
}