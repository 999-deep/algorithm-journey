import json
import os
import re
import sys
import urllib.request
import urllib.error

try:
    sys.stdout.reconfigure(encoding="utf-8", errors="replace")
except Exception:
    pass

OUT = r"C:\Users\16581\Desktop\deeoseek\cxx-notes\cpp\class163\bin\samples"
os.makedirs(OUT, exist_ok=True)

UA = ("Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36 "
      "(KHTML, like Gecko) Chrome/120.0 Safari/537.36")


def get(url, timeout=25):
    req = urllib.request.Request(url, headers={
        "User-Agent": UA,
        "Accept": "text/html,application/json,*/*",
        "Accept-Language": "zh-CN,zh;q=0.9,en;q=0.8",
    })
    with urllib.request.urlopen(req, timeout=timeout) as r:
        return r.read().decode("utf-8", errors="replace")


def clean(s):
    s = re.sub(r"<br\s*/?>", "\n", s, flags=re.I)
    s = re.sub(r"<[^>]+>", "", s)
    s = s.replace("&lt;", "<").replace("&gt;", ">").replace("&amp;", "&")
    s = s.replace("&quot;", '"').replace("&#39;", "'").replace("&nbsp;", " ")
    return s


def cf_samples(pid):
    html = get("https://codeforces.com/problemset/problem/%s" % pid)
    blocks = re.findall(r'<div class="sample-test">(.*?)</div>\s*</div>', html, re.S)
    if not blocks:
        blocks = re.findall(r'<div class="sample-test">(.*?)(?:<div class="note"|\Z)', html, re.S)
    if not blocks:
        return []
    body = blocks[0]
    ins = re.findall(r'<div class="input">.*?<pre>(.*?)</pre>', body, re.S)
    outs = re.findall(r'<div class="output">.*?<pre>(.*?)</pre>', body, re.S)
    return [(clean(a), clean(b)) for a, b in zip(ins, outs)]


def luogu_samples(pid):
    html = get("https://www.luogu.com.cn/problem/%s?_contentOnly=1" % pid)
    data = json.loads(html)
    d = data.get("data") or data.get("currentData") or {}
    prob = d.get("problem") or d
    content = prob.get("content") or prob.get("description") or ""
    samples = prob.get("samples") or []
    if samples:
        return [(str(s.get("input", "")), str(s.get("output", ""))) for s in samples]
    return []


def save(name, pairs):
    if not pairs:
        print("%-12s 没有取到样例" % name)
        return 0
    cnt = 0
    for i, (a, b) in enumerate(pairs):
        with open(os.path.join(OUT, "%s_%d.in" % (name, i)), "w", encoding="utf-8", newline="\n") as f:
            f.write(a if a.endswith("\n") else a + "\n")
        with open(os.path.join(OUT, "%s_%d.ans" % (name, i)), "w", encoding="utf-8", newline="\n") as f:
            f.write(b if b.endswith("\n") else b + "\n")
        cnt += 1
    print("%-12s 取到 %d 组样例" % (name, cnt))
    return cnt


def main():
    jobs = [
        ("U41492", "luogu", "U41492"),
        ("P9233", "luogu", "P9233"),
        ("CF600E", "cf", "600/E"),
        ("CF741D", "cf", "741/D"),
    ]
    total = 0
    for name, kind, pid in jobs:
        try:
            if kind == "luogu":
                pairs = luogu_samples(pid)
            else:
                pairs = cf_samples(pid)
        except urllib.error.HTTPError as e:
            print("%-12s HTTP %s" % (name, e.code))
            continue
        except Exception as e:
            print("%-12s 失败：%r" % (name, e))
            continue
        total += save(name, pairs)
    print("合计样例组数", total)


if __name__ == "__main__":
    main()
