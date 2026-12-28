# SPDX-License-Identifier: MIT
"""Keep the complete CSES Graph Algorithms section available offline."""

import json
from pathlib import Path
import re

# Graph Algorithms section from https://cses.fi/problemset/
GRAPH_TASKS = {
    1192, 1193, 1666, 1667, 1668, 1669, 1194, 1671, 1672, 1673, 1195, 1197,
    1196, 1678, 1679, 1680, 1681, 1202, 1750, 1160, 1751, 1675, 1676, 1682,
    1683, 1684, 1686, 1691, 1692, 1693, 1690, 1689, 1694, 1695, 1696, 1711,
}


def main():
    catalog = json.loads(Path(__file__).with_name("catalog.json").read_text(encoding="utf-8"))
    adapters = {}
    for name, row in catalog["submissions"].items():
        match = re.fullmatch(r"https://cses\.fi/problemset/task/(\d+)/?", row.get("url", ""))
        if not match or int(match[1]) not in GRAPH_TASKS:
            continue
        task = int(match[1])
        if task in adapters:
            raise ValueError(f"CSES graph task {task} has duplicate adapters")
        if not row.get("oracle"):
            raise ValueError(f"CSES graph adapter {name} needs an independent oracle")
        adapters[task] = name
    missing = GRAPH_TASKS - adapters.keys()
    if missing:
        raise ValueError(f"missing CSES graph adapters: {sorted(missing)}")
    print(f"CSES Graph Algorithms: {len(adapters)}/{len(GRAPH_TASKS)} fixture-backed adapters with oracles.")


if __name__ == "__main__":
    main()
