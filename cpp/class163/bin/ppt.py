import json

p = r"C:\Users\16581\Desktop\deeoseek\cxx-notes\mindmap\ppt-first.json"
s = open(p, encoding="utf-8-sig").read()
d = json.loads(s)
items = d if isinstance(d, list) else (d.get("items") or d.get("list") or [])
print("total", len(items), "sample keys", list(items[0].keys()))
for it in items:
    no = str(it.get("no"))
    if no in ("162", "163", "164"):
        print("no =", no, "| title =", it.get("title"))
        f = it.get("first")
        print("first =", (f[:700] if isinstance(f, str) else f))
        print("-" * 50)
