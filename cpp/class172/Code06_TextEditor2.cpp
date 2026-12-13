// 文本编辑器，块状链表实现，C++版
// 一开始文本为空，光标在文本开头，也就是1位置，请实现如下6种操作
// Move k     : 将光标移动到第k个字符之后，操作保证光标不会到非法位置
// Insert n s : 在光标处插入长度为n的字符串s，光标位置不变
// Delete n   : 删除光标后的n个字符，光标位置不变，操作保证有足够字符
// Get n      : 输出光标后的n个字符，光标位置不变，操作保证有足够字符
// Prev       : 光标前移一个字符，操作保证光标不会到非法位置
// Next       : 光标后移一个字符，操作保证光标不会到非法位置
// Insert操作时，字符串s中ASCII码在[32,126]范围上的字符一定有n个，其他字符请过滤掉
// 测试链接 : https://www.luogu.com.cn/problem/P4008
// 如下实现是C++的版本，C++版本和java版本逻辑完全一样
// 提交如下代码，可以通过所有测试用例
//
// 说明：这是原 Java 文件里被注释掉的那段 C++ 放开后整理的版本
// 1）只用 cin / cout，靠 sync_with_stdio(false) 提速
// 2）读插入内容用 cin.get() 逐字节过滤 [32,126]，和 Java 的 nextChar 口径一致
// 3）操作名用 char[10] + op[0] 分派，'P'/'N'/'M'/'I'/'D'，其余当 Get

#include <iostream>
#include <cstring>
#include <algorithm>

const int MAXN = 3000001;

const int BLEN = 3001;

const int BNUM = (MAXN / BLEN) << 1;

char space[BNUM][BLEN];

int pool[BNUM];

int top = 0;

int nxt[BNUM];

int siz[BNUM];

char str[MAXN];

void prepare() {
	for (int i = 1, id = BNUM - 1; i < BNUM; i++, id--) {
		pool[i] = id;
	}
	top = BNUM - 1;
	siz[0] = 0;
	nxt[0] = -1;
}

int assign() {
	return pool[top--];
}

void recycle(int id) {
	pool[++top] = id;
}

int bi, pi;

void find(int pos) {
	int curb = 0;
	while (curb != -1 && pos > siz[curb]) {
		pos -= siz[curb];
		curb = nxt[curb];
	}
	bi = curb;
	pi = pos;
}

void linkAndWrite(int curb, int nextb, const char *src, int pos, int len) {
	nxt[nextb] = nxt[curb];
	nxt[curb] = nextb;
	std::memcpy(space[nextb], src + pos, (size_t) len);
	siz[nextb] = len;
}

void merge(int curb, int nextb) {
	std::memcpy(space[curb] + siz[curb], space[nextb], (size_t) siz[nextb]);
	siz[curb] += siz[nextb];
	nxt[curb] = nxt[nextb];
	recycle(nextb);
}

void split(int curb, int pos) {
	if (curb == -1 || pos == siz[curb]) {
		return;
	}
	int nextb = assign();
	linkAndWrite(curb, nextb, space[curb], pos, siz[curb] - pos);
	siz[curb] = pos;
}

void maintain() {
	for (int curb = 0, nextb; curb != -1; curb = nxt[curb]) {
		nextb = nxt[curb];
		while (nextb != -1 && siz[curb] + siz[nextb] <= BLEN) {
			merge(curb, nextb);
			nextb = nxt[curb];
		}
	}
}

void insert(int pos, int len) {
	find(pos);
	split(bi, pi);
	int curb = bi, newb, done = 0;
	while (done + BLEN <= len) {
		newb = assign();
		linkAndWrite(curb, newb, str, done, BLEN);
		done += BLEN;
		curb = newb;
	}
	if (len > done) {
		newb = assign();
		linkAndWrite(curb, newb, str, done, len - done);
	}
	maintain();
}

void erase(int pos, int len) {
	find(pos);
	split(bi, pi);
	int curb = bi;
	int nextb = nxt[curb];
	while (nextb != -1 && len > siz[nextb]) {
		len -= siz[nextb];
		recycle(nextb);
		nextb = nxt[nextb];
	}
	if (nextb != -1) {
		split(nextb, len);
		recycle(nextb);
		nxt[curb] = nxt[nextb];
	} else {
		nxt[curb] = -1;
	}
	maintain();
}

void get(int pos, int len) {
	find(pos);
	int curb = bi;
	pos = pi;
	int done = (len < siz[curb] - pos) ? len : (siz[curb] - pos);
	std::memcpy(str, space[curb] + pos, (size_t) done);
	curb = nxt[curb];
	while (curb != -1 && done + siz[curb] <= len) {
		std::memcpy(str + done, space[curb], (size_t) siz[curb]);
		done += siz[curb];
		curb = nxt[curb];
	}
	if (curb != -1 && done < len) {
		std::memcpy(str + done, space[curb], (size_t) (len - done));
	}
}

#ifndef NO_MAIN

int main() {
	std::ios::sync_with_stdio(false);
	std::cin.tie(nullptr);
	int n;
	std::cin >> n;
	int pos = 0, len;
	char op[10];
	prepare();
	for (int i = 1; i <= n; i++) {
		std::cin >> op;
		if (op[0] == 'P') {
			pos--;
		} else if (op[0] == 'N') {
			pos++;
		} else if (op[0] == 'M') {
			std::cin >> pos;
		} else if (op[0] == 'I') {
			std::cin >> len;
			for (int j = 0; j < len;) {
				int ch = std::cin.get();
				if (ch == -1) {
					break;
				}
				if (ch >= 32 && ch <= 126) {
					str[j++] = (char) ch;
				}
			}
			insert(pos, len);
		} else if (op[0] == 'D') {
			std::cin >> len;
			erase(pos, len);
		} else {
			std::cin >> len;
			get(pos, len);
			std::cout.write(str, len);
			std::cout.put('\n');
		}
	}
	return 0;
}

#endif