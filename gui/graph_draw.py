#!/usr/bin/env python3
import sys
import re
import networkx as nx
import matplotlib.pyplot as plt


def load_edges(filepath):
    counts = {}

    line_pattern = re.compile(r'^\s*([^\|\s]+)\s*\|\s*(.*)$')
    token_pattern = re.compile(r'[^\s\|,;:\[\]\(\)]+')

    try:
        with open(filepath, "r", encoding="utf-8") as f:
            for line in f:
                try:
                    line = line.rstrip()
                except Exception:
                    continue

                if not line:
                    continue

                m = line_pattern.match(line)
                if not m:
                    continue

                vertex = m.group(1).strip()
                rest = m.group(2)

                if not vertex:
                    continue

                if not rest.strip():
                    continue

                for nb in token_pattern.findall(rest):
                    nb = nb.strip()
                    if not nb or nb == vertex:
                        continue

                    key = (vertex, nb)
                    counts[key] = counts.get(key, 0) + 1

    except FileNotFoundError:
        print(f"Файл не найден: {filepath}", file=sys.stderr)
        sys.exit(1)
    except Exception as e:
        print(f"Ошибка при чтении {filepath}: {e}", file=sys.stderr)
        sys.exit(1)

    merged = {}
    for (a, b), c in counts.items():
        key = tuple(sorted((a, b)))
        merged[key] = merged.get(key, 0) + c

    return [(a, b, (c + 1) // 2) for (a, b), c in merged.items()]


def draw_graph(ax, edges, node_color, edge_color, title):
    G = nx.Graph()
    G.add_edges_from((u, v) for u, v, _ in edges)

    ax.set_title(title)
    ax.axis("off")

    if G.number_of_nodes() == 0:
        return

    pos = nx.spring_layout(G, seed=123)

    single = [(u, v) for u, v, c in edges if c == 1]
    multi = [(u, v) for u, v, c in edges if c > 1]
    edge_labels = {(u, v): str(c) for u, v, c in edges if c > 1}

    nx.draw_networkx_nodes(G, pos, ax=ax, node_size=700, node_color=node_color)
    nx.draw_networkx_edges(G, pos, ax=ax, edgelist=single, width=2.0, edge_color=edge_color)
    if multi:
        nx.draw_networkx_edges(G, pos, ax=ax, edgelist=multi, width=3.5, edge_color=edge_color)
    nx.draw_networkx_labels(G, pos, ax=ax, font_size=10, font_weight="bold")
    if edge_labels:
        nx.draw_networkx_edge_labels(
            G, pos, ax=ax, edge_labels=edge_labels, font_size=10,
            font_color=edge_color, font_weight="bold",
            bbox=dict(boxstyle="round,pad=0.15", fc="white", ec=edge_color, alpha=0.85),
        )


def main():
    if len(sys.argv) != 3:
        print("Использование: python graph_draw.py file1.txt file2.txt", file=sys.stderr)
        sys.exit(1)

    file1 = sys.argv[1]
    file2 = sys.argv[2]

    edges1 = load_edges(file1)
    edges2 = load_edges(file2)

    if not edges1 and not edges2:
        print("Оба графа пустые или нет подходящих строк", file=sys.stderr)
        sys.exit(1)

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 8))

    draw_graph(ax1, edges1, "#d6eaff", "#1f77b4", file1)
    draw_graph(ax2, edges2, "#ffd6d6", "#d62728", file2)

    fig.suptitle(f"{file1} (синий) | {file2} (красный)")
    plt.tight_layout()
    plt.show()


if __name__ == "__main__":
    main()
