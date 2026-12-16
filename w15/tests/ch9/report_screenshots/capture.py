"""Paginate the execution transcript in Terminal.app and capture its window."""

from pathlib import Path
import re
import shutil
import struct
import subprocess
import sys
import textwrap
import time


def dimensions(path):
    with path.open("rb") as image:
        header = image.read(24)
    if not header.startswith(b"\x89PNG\r\n\x1a\n") or header[12:16] != b"IHDR":
        raise ValueError(f"PNG 헤더 오류: {path}")
    return struct.unpack(">II", header[16:24])


class TerminalCapture:
    def __init__(self, window_id):
        self.window_id = window_id
        if window_id and not sys.stdout.isatty():
            raise RuntimeError("지정한 macOS Terminal 창에서 실행해야 합니다.")
        size = shutil.get_terminal_size((74, 61))
        self.width = min(size.columns - 2, 94)
        self.rows = size.lines - 5
        if window_id and (self.width < 54 or self.rows < 32):
            raise RuntimeError(f"터미널 창이 너무 작습니다: {size}")

    def save(self, folder: Path, title: str, transcript: list[str]):
        wrapper = textwrap.TextWrapper(width=self.width, expand_tabs=False,
                                       replace_whitespace=False, drop_whitespace=False,
                                       break_on_hyphens=False)
        # Keep command/output text intact in logs. Terminal pages only wrap long lines.
        text = "\n".join(transcript)
        text = re.sub(r"[\x00-\x08\x0b-\x1f\x7f]", lambda m: repr(m[0])[1:-1], text)
        lines = [part for line in text.splitlines()
                 for part in (wrapper.wrap(line.expandtabs(8)) or [""])]
        pages = [lines[i:i + self.rows] for i in range(0, len(lines), self.rows)]
        (folder / "terminal.txt").write_text(text + "\n", encoding="utf-8")
        records = []
        for i, page in enumerate(pages, 1):
            heading = f"{title}  [{i:02}/{len(pages):02}]"
            terminal_text = "\n".join([heading, "", *page])
            if not self.window_id:
                continue
            if len(heading) > self.width:
                raise ValueError(f"터미널 제목이 너무 깁니다: {heading}")
            path = folder / f"{i:02}.png"
            print("\033[H\033[2J" + terminal_text, end="", flush=True)
            time.sleep(0.17)
            status = subprocess.run(["/usr/sbin/screencapture", "-x", "-o", "-l",
                                     str(self.window_id), str(path)], capture_output=True)
            if status.returncode or not path.exists():
                raise RuntimeError(status.stderr.decode(errors="replace") or f"캡처 실패: {path}")
            width, height = dimensions(path)
            records.append({"file": path.name, "width": width, "height": height,
                            "heading": heading, "lines": page})
        return records
