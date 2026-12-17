#!/usr/bin/env python3
"""给渲染后的讲义代码块补上「读代码提示」和逐行中文注释。

只处理 HTML 里的 <pre><code> 代码块：
- 输出样例、纯文本、公式不处理；
- 已有 `//` 注释的行保持原样；
- 已带 `【语法提示】` 标记的块跳过，因此重复执行不会叠加。
"""
from __future__ import annotations

import argparse
import html
import re
import sys
import unicodedata
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
NOTES = ROOT / "notes"

CPP_WORDS = re.compile(
    r"\b(void|int|long long|bool|char|double|float|string|vector|auto|struct|class|"
    r"for|while|if|else|return|using|namespace|const|unsigned|static|cout|cin|sort|swap)\b"
)


def split_comment(line: str) -> tuple[str, str]:
    """把一行分成「代码部分」和「// 注释部分」，不误伤字符串里的 //。"""
    quote = None
    escaped = False
    for i in range(len(line) - 1):
        ch = line[i]
        if escaped:
            escaped = False
            continue
        if ch == "\\" and quote:
            escaped = True
            continue
        if quote:
            if ch == quote:
                quote = None
            continue
        if ch in "\"'":
            quote = ch
            continue
        if ch == "/" and line[i + 1] == "/":
            return line[:i], line[i:]
    return line, ""


def is_cpp_block(code: str) -> bool:
    if re.search(r"^\s*#include\b", code, re.M):
        return True
    if re.search(r"\bint\s+main\s*\(", code):
        return True
    if ";" not in code:
        return False
    # 纯输出（如 0 : 0 / 1 : -1）没有 C++ 关键字，不算代码
    if re.search(r"^\s*\d+\s*:", code, re.M) and not re.search(r"\b(int|for|while|if|cout|return)\b", code):
        return False
    return bool(CPP_WORDS.search(code))


def syntax_tips(code: str) -> list[str]:
    """按本段实际出现的语法结构生成简短提示（最多 4 条，避免刷屏）。"""
    c = re.sub(r"//.*", "", code)
    tips: list[str] = []

    def add(x: str) -> None:
        if x not in tips:
            tips.append(x)

    if "#include" in c:
        add("#include 引入头文件")
    if "using namespace std" in c:
        add("using namespace std 后可直接写 cout / vector")
    if re.search(r"\blong long\b", c):
        add("long long 是 64 位整数（约 ±9×10^18），防溢出")
    if re.search(r"\bvector\s*<", c):
        add("vector 是可变长数组")
    if re.search(r"\bstring\b", c):
        add("string 是字符串类型")
    if re.search(r"\bfor\s*\(", c):
        add("for 按「初值；条件；更新」重复执行")
    elif re.search(r"\bwhile\s*\(", c):
        add("while 在条件成立时反复执行")
    if re.search(r"\bif\s*\(", c) or "else" in c:
        add("if / else 根据条件走不同分支")
    if re.search(r"\?[^:\n]+:", c):
        add("a ? b : c：条件真取 b，假取 c")
    if "%" in c:
        add("% 是取余")
    if re.search(r"(?<!/)/(?!/)", c):
        add("整数 / 整数是整除，小数部分丢掉")
    if re.search(r"\+\+|--", c):
        add("++ 加 1，-- 减 1")
    if re.search(r"\breturn\b", c):
        add("return 结束函数并返回结果")
    if re.search(r"\b(cout|cin)\b", c):
        add("cin 读入，cout 输出")
    if re.search(r"\bsort\s*\(", c):
        add("sort 排序")
    if re.search(r"\bswap\s*\(", c):
        add("swap 交换两个值")
    if re.search(r"\b(min|max)\s*\(", c):
        add("min / max 取较小 / 较大的值")
    if re.search(r"\bfill\s*\(", c):
        add("fill 把一段区间填成同一个值")
    if re.search(r"\babs\s*\(", c):
        add("abs 取绝对值")
    if re.search(r"\breverse\s*\(", c):
        add("reverse 反转一段区间")
    if re.search(r"\b(struct|class)\b", c):
        add("struct / class 把一组数据打包成新类型")
    return tips[:4]


def disp_width(s: str) -> int:
    """估算等宽字体下的显示宽度：中文按 2 列算。"""
    return sum(2 if unicodedata.east_asian_width(ch) in ("W", "F") else 1 for ch in s)


def comment_for_line(code: str) -> str | None:
    """按语句结构生成一句短注释；看不懂的语句返回 None，不乱加。"""
    s = code.strip()
    if not s or s in ("{", "}", "};", ");") or s.startswith("#"):
        return None
    if s.startswith("/*") or s.startswith("*"):
        return None

    # 控制结构：先判 else if，避免被 if 抢走
    m = re.match(r"else\s+if\s*\((.+?)\)\s*\{(?:\s*)$", s)
    if m:
        return f"否则如果 {m.group(1)} 成立"
    m = re.match(r"else\s+if\s*\((.+?)\)\s*(.+);$", s)
    if m:
        cond, body = m.group(1), m.group(2).strip()
        m2 = re.match(r"return\s*(.+)$", body)
        if m2:
            return f"否则如果 {cond} 成立，返回 {m2.group(1)}"
        return f"否则如果 {cond} 成立，执行 {body}"
    if s in ("} else {", "else {") or s.startswith("else {"):
        return "否则（上面条件不成立时）"
    if s == "do {":
        return "先执行一轮循环体，再判断条件（do-while）"
    m = re.match(r"if\s*\((.+?)\)\s*\{(?:\s*)$", s)
    if m:
        return f"如果 {m.group(1)} 成立，进入这个分支"
    # if (条件) 后面直接跟一句代码（没有换行的大括号）
    m = re.match(r"if\s*\((.+?)\)\s*(.+);$", s)
    if m:
        cond, body = m.group(1), m.group(2).strip()
        m2 = re.match(r"return\s*(.+)$", body)
        if m2:
            return f"如果 {cond} 成立，返回 {m2.group(1)}"
        if body == "break":
            return f"如果 {cond} 成立，跳出循环"
        if body == "continue":
            return f"如果 {cond} 成立，跳过本轮"
        if body.endswith("++") or body.endswith("--"):
            return f"如果 {cond} 成立，把 {body[:-2]} {'加' if body.endswith('++') else '减'} 1"
        return f"如果 {cond} 成立，执行 {body}"
    m = re.match(r"if\s*\((.+?)\)\s*\{.*\}$", s)
    if m:
        return f"如果 {m.group(1)} 成立，执行大括号里的语句"
    if re.match(r"else\b", s):
        return "否则走这个分支"
    m = re.match(r"while\s*\((.+?)\)\s*\{?\s*$", s)
    if m:
        return f"当 {m.group(1)} 成立时循环"
    m = re.match(r"while\s*\((.+?)\)\s*\{.*\}$", s)
    if m:
        return f"当 {m.group(1)} 成立时循环，执行大括号里的语句"
    m = re.match(r"do\s*\{.*\}\s*while\s*\((.+?)\);$", s)
    if m:
        return f"先执行一轮，再在 {m.group(1)} 成立时继续循环"
    m = re.match(r"for\s*\((.+)\)\s*\{?\s*$", s)
    if m:
        inner = m.group(1)
        if inner.count(";") >= 2:
            parts = inner.split(";")
            cond = parts[1].strip()
            upd = parts[2].strip()
            if cond and upd:
                return f"for 循环：{cond} 时执行，每轮 {upd}"
        return "for 循环：按括号里的规则重复执行"

    # 函数/结构体开头
    m = re.match(r"(?:struct|class)\s+(\w+)", s)
    if m:
        return f"定义 {m.group(1)} 这个类型"
    m = re.match(r"(?:[\w:<>,\*&]+\s+)+(\w+)\s*\([^;]*\)\s*\{$", s)
    if m:
        return f"定义函数 {m.group(1)}"
    if s == "using namespace std;":
        return "使用标准命名空间，后面可省略 std::"

    # 输入输出
    m = re.match(r"cin\s*>>\s*(.+?);$", s)
    if m:
        return f"读入 {m.group(1)}"
    m = re.match(r"cout\s*<<\s*(.+?);$", s)
    if m:
        return f"输出 {m.group(1)}"
    if s == "break;":
        return "跳出这个循环"
    if s == "continue;":
        return "跳过本轮，进入下一轮"

    # 常见库函数
    m = re.match(r"swap\s*\((.+?)\);$", s)
    if m:
        return f"交换 {m.group(1).replace(',', ' 和 ')}"
    if re.match(r"sort\s*\(", s):
        return "调用 sort 排序"
    if re.match(r"fill\s*\(", s):
        return "调用 fill 统一填值"
    if re.match(r"reverse\s*\(", s):
        return "调用 reverse 反转区间"

    # return
    m = re.match(r"return\s*(.*?)\s*;?$", s)
    if m:
        expr = m.group(1).strip()
        if not expr:
            return "结束函数，直接返回"
        if disp_width(expr) <= 46:
            return f"返回 {expr}"
        if "?" in expr and ":" in expr:
            return "返回三目表达式选出的结果"
        mm = re.match(r"(min|max)\s*\(", expr)
        if mm:
            return f"返回 {mm.group(1)} 算出的结果"
        return "返回这一行表达式的计算结果"

    # STL 容器声明：vector<int> a(n);、priority_queue<...> pq; 等
    m = re.match(r"(vector|queue|priority_queue|stack|deque|map|set|unordered_map|unordered_set|multiset|pair|array|bitset)\s*<.*>\s+(.+?);$", s)
    if m:
        body = m.group(2).strip()
        name_m = re.match(r"[*&]*(\w+)", body)
        return f"定义 {m.group(1)} 变量 {name_m.group(1) if name_m else body}"
    # 指针 / 引用声明：TreeNode *node = nq[l];
    m = re.match(r"(?:const\s+)?([A-Za-z_]\w*)\s*[*&]+\s*(\w+)(?:\s*=\s*(.+?))?;$", s)
    if m:
        if m.group(3):
            return f"定义 {m.group(1)} 指针/引用 {m.group(2)}，初值 = {m.group(3).strip()}"
        return f"定义 {m.group(1)} 指针/引用 {m.group(2)}"

    # 声明
    m = re.match(r"(?:static\s+)?(?:const\s+)?(?:unsigned\s+)?(?:(?:long long)|int|bool|char|double|float|string|auto)\s+(.+?);$", s)
    if m:
        body = m.group(1).strip()
        if "=" in body:
            names, first = body.split("=", 1)
            names = [x.strip() for x in names.split(",") if x.strip()]
            if len(names) == 1:
                init = first.strip()
                if disp_width(init) > 46:
                    return f"定义变量 {names[0]}，初值 = 右边表达式的结果"
                return f"定义 {names[0]}，初值 = {init}"
            return "定义变量 " + "、".join(names)
        return "定义变量 " + "、".join(x.strip() for x in body.split(","))

    # 复合赋值
    m = re.match(r"([\w\[\]\.]+)\s*(\+=|-=|\*=|/=|%=)\s*(.+?);$", s)
    if m:
        op = {"+=": "加上", "-=": "减去", "*=": "乘以", "/=": "除以", "%=": "对"}[m.group(2)]
        return f"{m.group(1)} {op} {m.group(3)}"
    # 自增自减
    m = re.match(r"(\+\+[\w\[\]\.]+|[\w\[\]\.]+\+\+|--[\w\[\]\.]+|[\w\[\]\.]+--);$", s)
    if m:
        expr = m.group(1)
        if expr.startswith("--") or expr.endswith("--"):
            return f"{expr.strip('-')} 减 1"
        return f"{expr.strip('+')} 加 1"
    # 普通赋值
    m = re.match(r"([\w\[\]\.]+)\s*=\s*(.+?);$", s)
    if m:
        lhs, rhs = m.group(1), m.group(2).strip()
        mm = re.match(r"(max|min)\s*\(\s*" + re.escape(lhs) + r"\s*,\s*(.+)\)$", rhs)
        if mm:
            word = "较大" if mm.group(1) == "max" else "较小"
            if disp_width(mm.group(2)) > 34:
                return f"更新 {lhs}：取 {lhs} 和右边式子中{word}的值"
            return f"更新 {lhs}：取 {lhs} 和 {mm.group(2)} 中{word}的值"
        if disp_width(rhs) > 46:
            return f"计算右边表达式的结果，赋给 {lhs}"
        return f"把 {rhs} 的结果赋给 {lhs}"
    # 单独函数调用
    if re.match(r"[\w:>.\[\]]+\([^;]*\);$", s) and s != ";":
        return f"调用 {s[:-1]}"
    return None


def build_header(tips: list[str]) -> list[str]:
    if not tips:
        return ["// 【语法提示】按右侧注释逐行读，先弄清变量含义再看流程"]
    lines: list[str] = []
    cur = "// 【语法提示】"
    for i, tip in enumerate(tips):
        piece = tip if i == 0 else "；" + tip
        if disp_width(cur) + disp_width(piece) > 96 and cur != "// 【语法提示】":
            # 按等宽字体列宽换行，约 96 列，避免代码块横向裁掉提示
            lines.append(cur + "；")
            cur = "//   " + tip
        else:
            cur += piece
    lines.append(cur)
    return lines


def annotate_block(code: str) -> str:
    lines = code.rstrip("\n").split("\n")
    header = build_header(syntax_tips(code))
    out = list(header)
    in_block_comment = False
    for raw in lines:
        line = raw.rstrip()
        stripped = line.strip()
        if in_block_comment:
            if "*/" in stripped:
                in_block_comment = False
            out.append(line)
            continue
        if stripped.startswith("/*") and "*/" not in stripped:
            in_block_comment = True
            out.append(line)
            continue
        code_part, comment_part = split_comment(line)
        if comment_part:
            out.append(line)
            continue
        cmt = comment_for_line(code_part)
        if cmt and code_part.strip():
            code_r = code_part.rstrip()
            trailing = code_r + "  // " + cmt
            if disp_width(trailing) > 100:
                # 行尾注释太长会被代码块横向裁掉，改放到这一行代码上方
                indent = code_r[:len(code_r) - len(code_r.lstrip())]
                out.append(indent + "// " + cmt)
                out.append(code_r)
            else:
                out.append(trailing)
        else:
            out.append(line)
    return "\n".join(out)


def process_html(text: str) -> tuple[str, int, int]:
    changed = 0
    skipped = 0

    def repl(m: re.Match) -> str:
        nonlocal changed, skipped
        inner = html.unescape(m.group(1))
        if "【语法提示】" in inner:
            skipped += 1
            return m.group(0)
        if not is_cpp_block(inner):
            return m.group(0)
        new_code = annotate_block(inner)
        changed += 1
        return "<pre><code>" + html.escape(new_code, quote=False) + "</code></pre>"

    new_text, n = re.subn(r"<pre><code[^>]*>([\s\S]*?)</code></pre>", repl, text)
    return new_text, changed, skipped


def main() -> None:
    ap = argparse.ArgumentParser()
    ap.add_argument("--dry-run", action="store_true", help="只统计，不写文件")
    ap.add_argument("--sample", action="store_true", help="打印 class042 的前几个代码块")
    ap.add_argument("--html", action="store_true", help="从标准输入读 HTML，注释后输出到标准输出（用于校验）")
    args = ap.parse_args()

    if args.html:
        text = sys.stdin.buffer.read().decode("utf-8")
        new_text, _, _ = process_html(text)
        sys.stdout.buffer.write(new_text.encode("utf-8"))
        return

    pages = sorted((NOTES).glob("class*.html")) + sorted((NOTES / "topics").glob("*.html"))
    total_changed = total_skipped = 0
    files_changed = 0
    for p in pages:
        text = p.read_bytes().decode("utf-8")
        new_text, changed, skipped = process_html(text)
        total_changed += changed
        total_skipped += skipped
        if changed and not args.dry_run:
            p.write_bytes(new_text.encode("utf-8"))
            files_changed += 1
        if args.sample and p.name == "class042.html":
            blocks = list(re.finditer(r"<pre><code[^>]*>([\s\S]*?)</code></pre>", new_text))
            for b in blocks[:8]:
                code = html.unescape(b.group(1))
                if "【语法提示】" in code:
                    print("--- sample ---")
                    print(code[:1200])
    print(f"pages={len(pages)} changed_blocks={total_changed} already_annotated={total_skipped} "
          f"files_changed={files_changed}{' (dry-run)' if args.dry_run else ''}")


if __name__ == "__main__":
    main()