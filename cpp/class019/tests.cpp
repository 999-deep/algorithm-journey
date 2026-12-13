// ============================================================
// 第 019 集【必备】算法笔试中处理输入和输出  ·  tests.cpp
// 编译：g++ -std=c++17 -O2 -Wall tests.cpp -o tests
// 内容：暴力对拍（子矩阵最大和）+ 最大数据边界 + 输入输出工具类验证
// ============================================================
#define NO_MAIN
#include "Code01_FillFunction.cpp"
#include "Code02_SpecifyAmount.cpp"
#include "Code03_StaticSpace.cpp"
#include "Code04_ReadByLine.cpp"
#include "Code05_Kattio.cpp"
#include "Code06_FastReaderWriter.cpp"

#include <random>

static int bruteMaxSubMatrix(const vector<vector<int>>& a, int n, int m) {
    int best = INT_MIN;
    for (int r1 = 0; r1 < n; r1++) {
        for (int r2 = r1; r2 < n; r2++) {
            for (int c1 = 0; c1 < m; c1++) {
                for (int c2 = c1; c2 < m; c2++) {
                    int s = 0;
                    for (int i = r1; i <= r2; i++) {
                        for (int j = c1; j <= c2; j++) {
                            s += a[i][j];
                        }
                    }
                    best = max(best, s);
                }
            }
        }
    }
    return best;
}

// 独立实现：二维前缀和 + 枚举上下界 + 列和的最大子段和（long long）
static long long crossMaxSubMatrix(const vector<vector<int>>& a, int n, int m) {
    vector<vector<long long>> pre(n + 1, vector<long long>(m + 1, 0));
    for (int i = 1; i <= n; i++) {
        for (int j = 1; j <= m; j++) {
            pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + a[i - 1][j - 1];
        }
    }
    long long best = LLONG_MIN;
    vector<long long> col(m);
    for (int r1 = 1; r1 <= n; r1++) {
        for (int r2 = r1; r2 <= n; r2++) {
            for (int c = 1; c <= m; c++) {
                col[c - 1] = pre[r2][c] - pre[r1 - 1][c] - pre[r2][c - 1] + pre[r1 - 1][c - 1];
            }
            long long cur = 0;
            for (int c = 0; c < m; c++) {
                cur = max(cur + col[c], col[c]);
                best = max(best, cur);
            }
        }
    }
    return best;
}

static void check(bool ok, const string& what) {
    if (!ok) {
        cout << "FAIL: " << what << '\n';
        exit(1);
    }
}

// ---------- 1. 子矩阵最大和：小数据暴力对拍 ----------
static void testSubMatrixSmall() {
    mt19937 rng(20261211);
    for (int iter = 0; iter < 3000; iter++) {
        int n = (int)(rng() % 5) + 1;
        int m = (int)(rng() % 5) + 1;
        vector<vector<int>> a(n, vector<int>(m));
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                a[i][j] = (int)(rng() % 21) - 10;
            }
        }
        int expect = bruteMaxSubMatrix(a, n, m);

        int got1 = Code01_FillFunction::maxSumSubmatrix(a, n, m);
        int got2 = Code02_SpecifyAmount::maxSumSubmatrix(a, n, m);

        Code03_StaticSpace::n = n;
        Code03_StaticSpace::m = m;
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) {
                Code03_StaticSpace::mat[i][j] = a[i][j];
            }
        }
        int got3 = Code03_StaticSpace::maxSumSubmatrix();

        check(got1 == expect, "Code01 small iter " + to_string(iter));
        check(got2 == expect, "Code02 small iter " + to_string(iter));
        check(got3 == expect, "Code03 small iter " + to_string(iter));
    }

    // 方阵版本 sumOfSubMatrix
    vector<vector<int>> sq = {{1, 2, -3}, {4, -5, 6}, {-7, 8, 9}};
    check(Code01_FillFunction::sumOfSubMatrix(sq, 3) == bruteMaxSubMatrix(sq, 3, 3),
          "Code01 sumOfSubMatrix");

    // 全负数：答案是最大单元素
    vector<vector<int>> neg = {{-5, -2, -9}, {-7, -3, -4}};
    check(Code01_FillFunction::maxSumSubmatrix(neg, 2, 3) == -2, "all negative 1x1 answer");
    cout << "  [1] submatrix small: 3000 random + edge  ok\n";
}

// ---------- 2. 子矩阵最大和：200x200 最大边界 ----------
static void testSubMatrixMax() {
    const int N = 200, M = 200;

    // 全 1000：答案就是整个矩阵
    vector<vector<int>> allPos(N, vector<int>(M, 1000));
    check(Code01_FillFunction::maxSumSubmatrix(allPos, N, M) == 40000000, "200x200 all 1000");

    // 全 -1000：答案是单个元素
    vector<vector<int>> allNeg(N, vector<int>(M, -1000));
    check(Code01_FillFunction::maxSumSubmatrix(allNeg, N, M) == -1000, "200x200 all -1000");

    // 随机 200x200，三份实现交叉验证
    mt19937 rng(777);
    vector<vector<int>> a(N, vector<int>(M));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            a[i][j] = (int)(rng() % 2001) - 1000;
        }
    }
    int got1 = Code01_FillFunction::maxSumSubmatrix(a, N, M);
    int got2 = Code02_SpecifyAmount::maxSumSubmatrix(a, N, M);

    Code03_StaticSpace::n = N;
    Code03_StaticSpace::m = M;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < M; j++) {
            Code03_StaticSpace::mat[i][j] = a[i][j];
        }
    }
    int got3 = Code03_StaticSpace::maxSumSubmatrix();

    long long expect = crossMaxSubMatrix(a, N, M);
    check(expect >= INT_MIN && expect <= INT_MAX, "200x200 cross in int range");
    check(got1 == (int)expect, "200x200 Code01 vs cross");
    check(got2 == (int)expect, "200x200 Code02 vs cross");
    check(got3 == (int)expect, "200x200 Code03 vs cross");

    // 1x1 边界
    vector<vector<int>> one = {{-42}};
    check(Code01_FillFunction::maxSumSubmatrix(one, 1, 1) == -42, "1x1");
    cout << "  [2] submatrix 200x200 boundary: 40000000 / -1000 / cross  ok\n";
}

// ---------- 3. Code04 按行求和 ----------
static void testReadByLine() {
    mt19937 rng(999);
    for (int iter = 0; iter < 1000; iter++) {
        int cnt = (int)(rng() % 8) + 1;
        long long expect = 0;
        string line;
        for (int i = 0; i < cnt; i++) {
            int v = (int)(rng() % 200001) - 100000;
            expect += v;
            if (i) {
                line += ' ';
            }
            line += to_string(v);
        }
        int got = Code04_ReadByLine::sumOfLine(line);
        check((long long)got == expect, "Code04 line iter " + to_string(iter));
        check((int)Code04_ReadByLine::parts.size() == cnt, "Code04 parts count");
    }
    // 多个连续空格（原版 split(" ") 会切出空串，这里的写法仍然正确）
    check(Code04_ReadByLine::sumOfLine("1   2    3") == 6, "Code04 multi space");
    check(Code04_ReadByLine::sumOfLine("") == 0, "Code04 empty line");
    check(Code04_ReadByLine::sumOfLine("-5 5") == 0, "Code04 cancel");
    cout << "  [3] Code04 read by line: 1000 random + spacing edge  ok\n";
}

// ---------- 4. Code05 Kattio ----------
static void testKattio() {
    istringstream in("131237128371723187 5.6920E+0001 abc 42 -7");
    ostringstream out;
    Code05_Kattio::Kattio io(in, out);

    check(io.nextLong() == 131237128371723187LL, "Kattio nextLong big");
    check(fabs(io.nextDouble() - 56.92) < 1e-9, "Kattio nextDouble sci");
    check(io.next() == "abc", "Kattio next string");
    check(io.nextInt() == 42, "Kattio nextInt");
    check(io.nextLong() == -7LL, "Kattio nextLong negative");

    io.println("ans");
    io.println(123);
    io.println();
    io.flush();
    check(out.str() == "ans\n123\n\n", "Kattio println output");

    // 跨行取 token
    istringstream in2("1 2\n3\n\n4");
    Code05_Kattio::Kattio io2(in2, out);
    int s = 0;
    for (int i = 0; i < 4; i++) {
        s += io2.nextInt();
    }
    check(s == 10, "Kattio across lines");

    // 对照：double 中转会把 18 位数字读失真（Java StreamTokenizer 的坑）
    long long lossy = (long long)(double)131237128371723187LL;
    check(lossy != 131237128371723187LL, "double round-trip loses precision");
    cout << "  [4] Code05 Kattio: long/double/string/println  ok\n";
}

// ---------- 5. Code06 FastReader / FastWriter ----------
static void testFastReaderWriter() {
    // 读字符 ASCII + int + long
    {
        istringstream in("A 123 -4567890123456789");
        Code06_FastReaderWriter::FastReader reader(in);
        check(reader.readByte() == 'A', "FastReader readByte");
        check(reader.readInt() == 123, "FastReader readInt");
        check(reader.readLong() == -4567890123456789LL, "FastReader readLong negative");
    }
    // 超过 1024 字节缓冲区，强制多次 refill
    {
        ostringstream src;
        long long expect = 0;
        for (int i = 0; i < 3000; i++) {
            int v = i % 97 - 48;
            src << v << ' ';
            expect += v;
        }
        istringstream in(src.str());
        Code06_FastReaderWriter::FastReader reader(in);
        long long sum = 0;
        for (int i = 0; i < 3000; i++) {
            sum += reader.readInt();
        }
        check(sum == expect, "FastReader refill 3000 ints");
    }
    // 快写：对照 ostringstream
    {
        ostringstream expect;
        ostringstream got;
        vector<long long> vals = {0, 1, -1, 9, 10, -10, 99, 100, -100, 1234567890123LL,
                                  LLONG_MAX, LLONG_MIN, -4567890123456789LL};
        for (long long v : vals) {
            expect << v << '\n';
        }
        Code06_FastReaderWriter::FastWriter writer(got);
        for (long long v : vals) {
            writer.println(v);
        }
        writer.close();
        check(got.str() == expect.str(), "FastWriter values");
    }
    // 快写：输出量超过 8192 缓冲区，强制 innerflush
    {
        ostringstream expect;
        ostringstream got;
        for (int i = 0; i < 2000; i++) {
            int v = (i * 37) % 100000 - 50000;
            expect << v << '\n';
        }
        Code06_FastReaderWriter::FastWriter writer(got);
        for (int i = 0; i < 2000; i++) {
            int v = (i * 37) % 100000 - 50000;
            writer.println(v);
        }
        writer.close();
        check(got.str() == expect.str(), "FastWriter buffer flush 2000 numbers");
    }
    // 快写连带写法：writer.write(1).write(2).writeln(3)
    {
        ostringstream got;
        Code06_FastReaderWriter::FastWriter writer(got);
        writer.write((char)'x').write(string("yz")).writeln(7LL);
        writer.flush();
        check(got.str() == "xyz7\n", "FastWriter chaining");
    }
    cout << "  [5] Code06 FastReader/FastWriter: parse + buffer flush  ok\n";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    testSubMatrixSmall();
    testSubMatrixMax();
    testReadByLine();
    testKattio();
    testFastReaderWriter();

    cout << "all pass\n";
    return 0;
}