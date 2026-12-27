# SPDX-License-Identifier: MIT
"""Check local Markdown destinations in an extracted ZIP."""

from collections import Counter
from functools import lru_cache
from pathlib import Path
import re
import sys
from urllib.parse import unquote, urlsplit


LINK = re.compile(r"\]\((?:<([^>]+)>|([^\s)]+))(?: +\"[^\"]*\")?\)")
HEADING = re.compile(r"^ {0,3}#{1,6} +(.+?) *#* *$")
FENCE = re.compile(r"^ {0,3}(`{3,}|~{3,})(.*)$")


def visible_lines(path):
    fence = ""
    for number, line in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        match = FENCE.match(line)
        if match:
            marker, suffix = match.groups()
            if not fence:
                fence = marker
                continue
            if marker.startswith(fence) and not suffix.strip():
                fence = ""
                continue
        if not fence:
            yield number, line


@lru_cache(maxsize=None)
def anchors(path):
    seen = Counter()
    result = set()
    for _, line in visible_lines(path):
        match = HEADING.match(line)
        if not match:
            continue
        heading = re.sub(r"\[([^\]]+)\]\([^)]+\)", r"\1", match[1]).strip().lower()
        base = re.sub(r"[^\w\s-]", "", heading).replace(" ", "-")
        result.add(f"{base}-{seen[base]}" if seen[base] else base)
        seen[base] += 1
    return result


def main():
    root = Path(sys.argv[1]).resolve()
    documents = sorted(root.rglob("*.md"))
    if not documents:
        raise SystemExit(f"no Markdown documents under {root}")
    problems = []
    for document in documents:
        for number, line in visible_lines(document):
            for match in LINK.finditer(line):
                address = urlsplit(match[1] or match[2])
                if address.scheme or address.netloc:
                    continue
                target = (document.parent / unquote(address.path)).resolve() if address.path else document
                fragment = unquote(address.fragment)
                if root not in (target, *target.parents) or not target.exists():
                    problems.append(f"{document.relative_to(root)}:{number}: broken path {address.path!r}")
                elif fragment and target.suffix.lower() == ".md" and fragment not in anchors(target):
                    problems.append(f"{document.relative_to(root)}:{number}: missing anchor #{fragment}")
    if problems:
        raise SystemExit("\n".join(problems))
    print(f"Local links and heading anchors passed in {len(documents)} packaged Markdown documents.")


if __name__ == "__main__":
    main()
