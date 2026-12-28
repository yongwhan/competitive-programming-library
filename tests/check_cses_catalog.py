# SPDX-License-Identifier: MIT
"""Keep the CSES Graph and Tree Algorithms sections available offline."""

import json
from pathlib import Path
import re

# Graph Algorithms section from https://cses.fi/problemset/
GRAPH_TASKS = {
    1192, 1193, 1666, 1667, 1668, 1669, 1194, 1671, 1672, 1673, 1195, 1197,
    1196, 1678, 1679, 1680, 1681, 1202, 1750, 1160, 1751, 1675, 1676, 1682,
    1683, 1684, 1686, 1691, 1692, 1693, 1690, 1689, 1694, 1695, 1696, 1711,
}


# Tree Algorithms section from the same index.
TREE_TASKS = {
    1674, 1130, 1131, 1132, 1133, 1687, 1688, 1135,
    1136, 1137, 1138, 2134, 1139, 2079, 2080, 2081,
}


def check_section(catalog, section, expected):
    adapters = {}
    for name, row in catalog["submissions"].items():
        match = re.fullmatch(r"https://cses\.fi/problemset/task/(\d+)/?", row.get("url", ""))
        if not match or int(match[1]) not in expected:
            continue
        task = int(match[1])
        if task in adapters:
            raise ValueError(f"CSES {section} task {task} has duplicate adapters")
        if not row.get("oracle"):
            raise ValueError(f"CSES {section} adapter {name} needs an independent oracle")
        adapters[task] = name
    missing = expected - adapters.keys()
    if missing:
        raise ValueError(f"missing CSES {section} adapters: {sorted(missing)}")
    print(f"CSES {section} Algorithms: {len(adapters)}/{len(expected)} fixture-backed adapters with oracles.")


def main():
    catalog = json.loads(Path(__file__).with_name("catalog.json").read_text(encoding="utf-8"))
    check_section(catalog, "Graph", GRAPH_TASKS)
    check_section(catalog, "Tree", TREE_TASKS)


if __name__ == "__main__":
    main()
