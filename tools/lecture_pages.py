#!/usr/bin/env python3
"""生成无课程节点补课讲义与专题讲义（内容在 lecture_data_*.py）。"""
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "notes" / "topics"
sys.path.insert(0, str(Path(__file__).resolve().parent))

from lecture_lib import render_page, validate  # noqa: E402
import lecture_data_1  # noqa: E402
import lecture_data_2  # noqa: E402
import lecture_data_3  # noqa: E402
import lecture_data_extra  # noqa: E402
import lecture_data_4  # noqa: E402
import lecture_data_5  # noqa: E402
import lecture_data_6  # noqa: E402


def main():
    OUT.mkdir(parents=True, exist_ok=True)
    topics = (lecture_data_1.TOPICS + lecture_data_2.TOPICS +
              lecture_data_3.TOPICS + lecture_data_extra.TOPICS +
              lecture_data_4.TOPICS + lecture_data_5.TOPICS +
              lecture_data_6.TOPICS)
    for t in topics:
        validate(t)
        name = t.get("file") or ("foundation-" + t["id"] + ".html")
        (OUT / name).write_text(render_page(t), encoding="utf-8")
    print("wrote %d lecture pages to %s" % (len(topics), OUT))


if __name__ == "__main__":
    main()