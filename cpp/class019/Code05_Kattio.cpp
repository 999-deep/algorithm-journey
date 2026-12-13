// ============================================================
// 第 019 集【必备】算法笔试中处理输入和输出  ·  Code05_Kattio
// 题目：Kattio 类的使用（课上没讲，输入处理的补充）
//   演示 StreamTokenizer 读超大 long / 科学计数法 double 会失真，
//   而 Kattio（按字符串切分再解析）不会。
// 题目链接：(无，本文件是输入输出工具演示)
// 原文件  ：src/class019/Code05_Kattio.java
// 编译    ：g++ -std=c++17 -O2 -Wall Code05_Kattio.cpp -o Code05
//
// 说明：C++ 里 cin 读 long long 本来就不失真，没有 Java StreamTokenizer
//       的精度坑；为了保留原课的演示意图，solve() 里用 double 中转模拟
//       StreamTokenizer 把数字读成 nval 的行为。
// ============================================================
#include <bits/stdc++.h>
using namespace std;

// 保留原 Java 类名
struct Code05_Kattio {

    // 原 Java main 的逻辑
    static void solve() {
        // ---- 模拟 StreamTokenizer：数字先落到 double，再转 long ----
        cout << "请输入 : 131237128371723187\n";
        cout << "并按回车\n";
        long long tmp;
        cin >> tmp;
        // Java 的 StreamTokenizer 把数字读进 double nval，(long) nval 就失真了
        long long long1 = (long long)(double)tmp;
        cout << "StreamTokenizer读取到的数字 : \n";
        cout << long1 << '\n';
        cout << '\n';

        cout << "请输入 : 5.6920E+0001\n";
        cout << "并按回车\n";
        double double1;
        cin >> double1;
        cout << "StreamTokenizer读取到的数字 : \n";
        cout << double1 << '\n';

        cout << "============================\n";

        // ---- Kattio：按字符串读，再解析，不会失真 ----
        Kattio io;
        cout << "请输入 : 131237128371723187\n";
        cout << "并按回车\n";
        long long long2 = io.nextLong();
        cout << "Kattio读取到的数字 : \n";
        cout << long2 << '\n';
        cout << '\n';

        cout << "请输入 : 5.6920E+0001\n";
        cout << "并按回车\n";
        double double2 = io.nextDouble();
        cout << "Kattio读取到的数字 : \n";
        cout << double2 << '\n';
        io.close();
    }

    // 如何使用Kattio的简单示例
    // 可以找个一些具体题目试一试
    // 这里就是罗列了一下
    static void show() {
        Kattio io;              // 自动接入输入输出流
        io.next();              // 读取下一个字符串，注意不是整行，是以空格或回车分割的字符串，一个一个读取
        io.nextInt();           // 读取下一个int
        io.nextDouble();        // 读取下一个double
        io.nextLong();          // 读取下一个long
        io.println("ans");      // 答案进入输出流
        io.flush();             // 答案刷给后台
        io.close();             // 关闭io
    }

    // Kattio类IO效率很好，但还是不如StreamTokenizer
    // 只有StreamTokenizer无法正确处理时，才考虑使用这个类
    // 参考链接 : https://oi-wiki.org/lang/java-pro/
    // C++ 版：istream 当 BufferedReader，逐行取再按空白切分成 token。
    class Kattio {
    public:
        istream* r = &cin;
        ostream* out = &cout;
        istringstream st;
        string line;

        Kattio() {}

        Kattio(istream& i, ostream& o = cout) : r(&i), out(&o) {}

        // 读取下一个 token；读到文件尾返回空串（原版返回 null）
        string next() {
            string token;
            while (!(st >> token)) {
                st.clear();
                if (!getline(*r, line)) {
                    return string();
                }
                st.str(line);
            }
            return token;
        }

        int nextInt() {
            return stoi(next());
        }

        double nextDouble() {
            return stod(next());
        }

        long long nextLong() {
            return stoll(next());
        }

        template <typename T>
        void println(const T& v) {
            (*out) << v << '\n';
        }

        void println() {
            (*out) << '\n';
        }

        void flush() {
            out->flush();
        }

        void close() {
            out->flush();
        }
    };

};

#ifndef NO_MAIN
int main() {
    Code05_Kattio::solve();
    return 0;
}
#endif