#!/usr/bin/env python3
import sys
import re
import networkx as nx
import matplotlib.pyplot as plt


def load_edges(filepath):
    edges = []
    seen = set()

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

                    a, b = vertex, nb
                    key = tuple(sorted((a, b)))
                    if key in seen:
                        continue
                    seen.add(key)
                    edges.append((a, b))

    except FileNotFoundError:
        print(f"Файл не найден: {filepath}", file=sys.stderr)
        sys.exit(1)
    except Exception as e:
        print(f"Ошибка при чтении {filepath}: {e}", file=sys.stderr)
        sys.exit(1)

    return edges


def main():
    if len(sys.argv) != 3:
        print("Использование: python graph_draw.py file1.txt file2.txt", file=sys.stderr)
        sys.exit(1)

    file1 = sys.argv[1]
    file2 = sys.argv[2]

    edges1 = load_edges(file1)
    edges2 = load_edges(file2)

    G1 = nx.Graph()
    G1.add_edges_from(edges1)
    G2 = nx.Graph()
    G2.add_edges_from(edges2)

    if G1.number_of_nodes() == 0 and G2.number_of_nodes() == 0:
        print("Оба графа пустые или нет подходящих строк", file=sys.stderr)
        sys.exit(1)

    pos1 = nx.spring_layout(G1, seed=123)
    pos2 = nx.spring_layout(G2, seed=123)

    fig, (ax1, ax2) = plt.subplots(1, 2, figsize=(16, 8))

    nx.draw_networkx_nodes(G1, pos1, ax=ax1, node_size=700, node_color="#d6eaff")
    nx.draw_networkx_edges(G1, pos1, ax=ax1, width=2.0, edge_color="#1f77b4")
    nx.draw_networkx_labels(G1, pos1, ax=ax1, font_size=10, font_weight="bold")
    ax1.set_title(file1)
    ax1.axis("off")

    nx.draw_networkx_nodes(G2, pos2, ax=ax2, node_size=700, node_color="#ffd6d6")
    nx.draw_networkx_edges(G2, pos2, ax=ax2, width=2.0, edge_color="#d62728")
    nx.draw_networkx_labels(G2, pos2, ax=ax2, font_size=10, font_weight="bold")
    ax2.set_title(file2)
    ax2.axis("off")

    fig.suptitle(f"{file1} (синий) | {file2} (красный)")
    plt.tight_layout()
    plt.show()


if __name__ == "__main__":
    main()
