"""
PROGRAM 8: Greedy Best-First Search

ALGORITHM:
Greedy Best-First Search expands the node that appears closest to the
goal according to a heuristic h(n) ONLY (unlike A*, it ignores the
actual path cost g(n)).

Steps:
1. Initialize an open list (priority queue) with the start node,
   prioritized by h(start).
2. Initialize an empty closed list (visited nodes).
3. While the open list is not empty:
   a. Pop the node with the lowest h value from the open list -> current.
   b. If current is the goal, reconstruct and return the path.
   c. Move current to the closed list.
   d. For each neighbor of current:
      - Skip if neighbor is an obstacle or already visited/closed.
      - If neighbor is not already in the open list, set its parent =
        current, compute h(neighbor), and add it to the open list.
4. If the open list becomes empty without reaching the goal, no path exists.

Note: Greedy Best-First Search is faster than A* but does NOT guarantee
the shortest path, since it never considers the cost already traveled.
"""
import heapq


def greedy_best_first_graph(graph, heuristics, start, goal):
    # Priority Queue stores: (heuristic_val, current_node, path, total_cost)
    open_set = [(heuristics.get(start, 0), start, [start], 0)]
    visited = set()

    while open_set:
        h, current, path, cost = heapq.heappop(open_set)

        if current == goal:
            return path, cost

        if current in visited:
            continue
        visited.add(current)

        for neighbor, edge_cost in graph.get(current, []):
            if neighbor not in visited:
                h_val = heuristics.get(neighbor, 0)
                heapq.heappush(
                    open_set,
                    (h_val, neighbor, path + [neighbor], cost + edge_cost),
                )

    return None, float("inf")


def main():
    graph = {}

    # 1. Edge Input
    num_edges = int(input("Enter number of edges: ").strip())
    print("Enter edges (source destination cost):")
    for _ in range(num_edges):
        u, v, w = input().strip().split()
        edge_cost = int(w)

        if u not in graph:
            graph[u] = []
        graph[u].append((v, edge_cost))

    # 2. Heuristic Input
    num_nodes = int(input("Enter number of nodes: ").strip())
    print("Enter heuristic values:")
    heuristics = {}
    for _ in range(num_nodes):
        node, h_val = input().strip().split()
        heuristics[node] = int(h_val)

    # 3. Start & Goal Input
    start_node = input("Enter start node: ").strip()
    goal_node = input("Enter goal node: ").strip()

    # 4. Run Greedy Best-First Search
    path, total_cost = greedy_best_first_graph(
        graph, heuristics, start_node, goal_node
    )

    # 5. Output Results
    print()
    if path:
        print("Shortest Path:", " -> ".join(path))
        print("Total Cost:", total_cost)
    else:
        print("No path found.")


if __name__ == "__main__":
    main()