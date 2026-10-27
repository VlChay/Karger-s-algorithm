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

    G = nx.Graph()
    G.add_edges_from(edges1)
    G.add_edges_from(edges2)

    if G.number_of_nodes() == 0:
        print("Граф пустой или нет подходящих строк", file=sys.stderr)
        sys.exit(1)

    pos = nx.spring_layout(G, seed=123)

    plt.figure(figsize=(10, 8))

    nx.draw_networkx_nodes(G, pos, node_size=700, node_color="#d6eaff")
    nx.draw_networkx_labels(G, pos, font_size=10, font_weight="bold")

    e1_set = set(tuple(sorted(e)) for e in edges1)
    e2_set = set(tuple(sorted(e)) for e in edges2)

    only1 = [(u, v) for u, v in edges1 if tuple(sorted((u, v))) not in e2_set]
    only2 = [(u, v) for u, v in edges2 if tuple(sorted((u, v))) not in e1_set]
    both = [(u, v) for u, v in edges1 if tuple(sorted((u, v))) in e2_set]

    if only1:
        nx.draw_networkx_edges(G, pos, edgelist=only1, width=2.0, edge_color="#1f77b4")
    if only2:
        nx.draw_networkx_edges(G, pos, edgelist=only2, width=2.0, edge_color="#d62728")
    if both:
        nx.draw_networkx_edges(G, pos, edgelist=both, width=2.8, edge_color="#6a0dad")

    plt.title(f"{file1} (синий) | {file2} (красный) | общие (фиолетовый)")
    plt.axis("off")
    plt.tight_layout()
    plt.show()


if __name__ == "__main__":
    main()
