"""
PROGRAM 7: A* Search Algorithm

ALGORITHM:
A* finds the shortest path from a start node to a goal node using:
   f(n) = g(n) + h(n)
   where g(n) = actual cost from start to node n
         h(n) = heuristic estimate of cost from n to goal (e.g., Manhattan
                or Euclidean distance)
         f(n) = estimated total cost of the path through n

Steps:
1. Initialize an open list (priority queue) with the start node; its
   g = 0 and f = h(start).
2. Initialize an empty closed list (visited nodes).
3. While the open list is not empty:
   a. Pop the node with the lowest f value from the open list -> current.
   b. If current is the goal, reconstruct and return the path.
   c. Move current to the closed list.
   d. For each neighbor of current:
      - Skip if neighbor is an obstacle or already in the closed list.
      - Compute tentative_g = g(current) + cost(current, neighbor).
      - If neighbor is not in open list, or tentative_g is better than
        its recorded g value:
          * Update neighbor's parent = current
          * Update g(neighbor) = tentative_g
          * Update f(neighbor) = g(neighbor) + h(neighbor)
          * Add neighbor to open list if not already present
4. If the open list becomes empty without reaching the goal, no path exists.
"""
import heapq


def a_star_graph(graph, heuristics, start, goal):
    # Priority Queue stores: (f_score, g_score, current_node, path)
    open_set = [(heuristics.get(start, 0), 0, start, [start])]
    visited = set()

    while open_set:
        f, g, current, path = heapq.heappop(open_set)

        if current == goal:
            return path, g

        if current in visited:
            continue
        visited.add(current)

        for neighbor, cost in graph.get(current, []):
            if neighbor not in visited:
                tentative_g = g + cost
                h = heuristics.get(neighbor, 0)
                f_score = tentative_g + h
                heapq.heappush(
                    open_set, (f_score, tentative_g, neighbor, path + [neighbor])
                )

    return None, float("inf")


def main():
    graph = {}

    # 1. Edge Input
    num_edges = int(input("Enter number of edges: ").strip())
    print("Enter edges (source destination cost):")
    for _ in range(num_edges):
        u, v, w = input().strip().split()
        cost = int(w)

        # Assuming a directed graph; for undirected, add graph[v].append((u, cost))
        if u not in graph:
            graph[u] = []
        graph[u].append((v, cost))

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

    # 4. Run A* Search
    path, total_cost = a_star_graph(graph, heuristics, start_node, goal_node)

    # 5. Output Results
    print()
    if path:
        print("Shortest Path:", " -> ".join(path))
        print("Total Cost:", total_cost)
    else:
        print("No path found.")


if __name__ == "__main__":
    main()