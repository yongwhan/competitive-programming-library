# SPDX-License-Identifier: MIT
"""Keep the audited CSES sections available offline."""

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


# Range Queries section from the same index.
RANGE_TASKS = {
    1646, 1647, 1648, 1649, 1650, 1651, 1652, 1143, 1749, 1144, 2166, 2206,
    3304, 3163, 1190, 3226, 1734, 3356, 2416, 1664, 1739, 1735, 1736, 1737, 2184,
}


# String Algorithms section from the same index.
STRING_TASKS = {
    1731, 1753, 1732, 1733, 1110, 1111, 3138, 1112, 2420, 2102, 2103,
    2104, 2105, 1149, 2106, 2107, 3225, 1113, 2108, 2109, 2110,
}


# Geometry section from the same index.
GEOMETRY_TASKS = {
    2189, 2190, 2191, 2192, 2193, 2194, 2195, 3410,
    3411, 1740, 3427, 3428, 3429, 3430, 1741, 1742,
}


# Mathematics section from the same index.
MATHEMATICS_TASKS = {
    1079, 1081, 1082, 1095, 1096, 1098, 1099, 1712, 1713, 1715,
    1716, 1717, 1722, 1723, 1724, 1725, 1726, 1727, 1728, 1729,
    1730, 2064, 2164, 2182, 2185, 2187, 2207, 2208, 2209, 2210,
    2417, 3154, 3355, 3396, 3397, 3398, 3406,
}


# Dynamic Programming section from the same index.
DYNAMIC_PROGRAMMING_TASKS = {
    1093, 1097, 1140, 1145, 1158, 1633, 1634, 1635, 1636, 1637,
    1638, 1639, 1653, 1744, 1745, 1746, 1748, 2181, 2220, 2413,
    3314, 3359, 3403,
}


# Sorting and Searching section from the same index.
SORTING_SEARCHING_TASKS = {
    1073, 1074, 1084, 1085, 1090, 1091, 1141, 1163, 1164, 1619,
    1620, 1621, 1629, 1630, 1631, 1632, 1640, 1641, 1642, 1643,
    1644, 1645, 1660, 1661, 1662, 2162, 2163, 2168, 2169, 2183,
    2216, 2217, 2428, 3420, 3421,
}


# Introductory Problems section from the same index.
INTRODUCTORY_TASKS = {
    1068, 1069, 1070, 1071, 1072, 1083, 1092, 1094, 1617, 1618,
    1622, 1623, 1624, 1625, 1743, 1754, 1755, 2165, 2205, 2431,
    3217, 3311, 3399, 3419,
}


# Advanced Techniques section from the same index.
ADVANCED_TASKS = {
    1628, 2072, 2073, 2074, 2076, 2077, 2078, 2084, 2085, 2086,
    2087, 2088, 2101, 2111, 2112, 2113, 2121, 2129, 2130, 2133,
    2136, 2137, 2138, 2143, 3360,
}


# Sliding Window Problems section from the same index.
SLIDING_WINDOW_TASKS = {
    1076, 1077, 3219, 3220, 3221, 3222, 3223, 3224, 3227, 3405,
    3426,
}


# Interactive Problems section from the same index.
INTERACTIVE_TASKS = {3112, 3139, 3140, 3228, 3273, 3305}


# Bitwise Operations section from the same index.
BITWISE_TASKS = {
    1146, 1654, 1655, 2419, 3141, 3191, 3192, 3194, 3195, 3211,
    3233,
}


# Construction Problems section from the same index.
CONSTRUCTION_TASKS = {
    1697, 2214, 2215, 2418, 2423, 3422, 3423, 3424,
}


# Advanced Graph Problems section from the same index.
ADVANCED_GRAPH_TASKS = {
    1134, 1203, 1677, 1685, 1699, 1700, 1701, 1702, 1703, 1704,
    1705, 1707, 1752, 1756, 1757, 2177, 2179, 3111, 3114, 3149,
    3158, 3303, 3308, 3357, 3358, 3407, 3408, 3409,
}


# Counting Problems section from the same index.
COUNTING_TASKS = {
    1075, 1078, 1080, 2176, 2228, 2229, 2415, 2421, 2429, 3157,
    3232, 3400, 3413, 3414, 3415, 3416, 3417, 3418,
}


# Additional Problems I section from the same index.
ADDITIONAL_I_TASKS = {
    1086, 1087, 1142, 1147, 1162, 1188, 1191, 1670, 1747, 2186,
    2414, 2422, 2425, 2427, 3150, 3151, 3152, 3169, 3175, 3190,
    3193, 3213, 3214, 3294, 3301, 3302, 3306, 3307, 3361, 3404,
}


# Additional Problems II section from the same index.
ADDITIONAL_II_TASKS = {
    1148, 1157, 1159, 1161, 1189, 1665, 1698, 1706, 1709, 2075,
    2115, 2131, 2132, 2174, 2180, 2402, 2426, 2430, 2432, 3108,
    3109, 3159, 3161, 3215, 3216, 3218, 3312, 3401, 3402, 3425,
}


def check_section(catalog, section, expected, *, interactive=False):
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
        if interactive and not row.get("interactive"):
            raise ValueError(f"CSES {section} adapter {name} needs a live protocol judge")
        adapters[task] = name
    missing = expected - adapters.keys()
    if missing:
        raise ValueError(f"missing CSES {section} adapters: {sorted(missing)}")
    print(f"CSES {section}: {len(adapters)}/{len(expected)} fixture-backed adapters with oracles.")


def main():
    catalog = json.loads(Path(__file__).with_name("catalog.json").read_text(encoding="utf-8"))
    check_section(catalog, "Graph Algorithms", GRAPH_TASKS)
    check_section(catalog, "Tree Algorithms", TREE_TASKS)
    check_section(catalog, "Range Queries", RANGE_TASKS)
    check_section(catalog, "String Algorithms", STRING_TASKS)
    check_section(catalog, "Geometry", GEOMETRY_TASKS)
    check_section(catalog, "Mathematics", MATHEMATICS_TASKS)
    check_section(catalog, "Dynamic Programming", DYNAMIC_PROGRAMMING_TASKS)
    check_section(catalog, "Sorting and Searching", SORTING_SEARCHING_TASKS)
    check_section(catalog, "Introductory Problems", INTRODUCTORY_TASKS)
    check_section(catalog, "Advanced Techniques", ADVANCED_TASKS)
    check_section(catalog, "Sliding Window Problems", SLIDING_WINDOW_TASKS)
    check_section(catalog, "Interactive Problems", INTERACTIVE_TASKS, interactive=True)
    check_section(catalog, "Bitwise Operations", BITWISE_TASKS)
    check_section(catalog, "Construction Problems", CONSTRUCTION_TASKS)
    check_section(catalog, "Advanced Graph Problems", ADVANCED_GRAPH_TASKS)
    check_section(catalog, "Counting Problems", COUNTING_TASKS)
    check_section(catalog, "Additional Problems I", ADDITIONAL_I_TASKS)
    check_section(catalog, "Additional Problems II", ADDITIONAL_II_TASKS)


if __name__ == "__main__":
    main()
