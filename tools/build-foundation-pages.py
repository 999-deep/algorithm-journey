#!/usr/bin/env python3
"""兼容入口：实际生成逻辑在 lecture_pages.py（内容在 lecture_data_*.py）。"""
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parent))
from lecture_pages import main

if __name__ == "__main__":
    main()