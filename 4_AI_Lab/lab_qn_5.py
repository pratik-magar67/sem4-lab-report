"""
PROGRAM 5: Breadth-First Search (BFS)

ALGORITHM:
1. Choose a starting node and mark it visited.
2. Insert the starting node into a queue.
3. While the queue is not empty:
   a. Remove (dequeue) the front node from the queue.
   b. Process/print the node.
   c. For each unvisited neighbor of that node:
      - Mark it as visited.
      - Enqueue it.
4. Repeat step 3 until the queue is empty.
   (BFS explores the graph level by level, visiting all neighbors of a
   node before moving to the next level.)
"""

from collections import deque


def bfs(graph, start):
    visited = {start}
    queue = deque([start])
    order = []

    while queue:
        node = queue.popleft()
        order.append(node)

        for neighbor in graph.get(node, []):
            if neighbor not in visited:
                visited.add(neighbor)
                queue.append(neighbor)

    return order


def get_user_graph():
    graph = {}

    # Read number of nodes
    num_nodes = int(input("Enter total number of nodes: ").strip())

    print("\nFor each node, enter its neighbors separated by spaces.")
    print("Example: If 'A' connects to 'B' and 'C', enter 'B C'. Leave empty if no neighbors.\n")

    # Read node connections
    for _ in range(num_nodes):
        node = input("Enter node name: ").strip()
        neighbors_input = input(f"Enter neighbors for '{node}': ").strip()

        if neighbors_input:
            graph[node] = neighbors_input.split()
        else:
            graph[node] = []

    return graph


if __name__ == "__main__":
    # Get graph from user input
    graph = get_user_graph()

    # Get start node
    while True:
        start_node = input("\nEnter starting node for BFS: ").strip()
        if start_node in graph:
            break
        print(f"Error: Node '{start_node}' not found in the graph. Try again.")

    # Execute BFS
    result = bfs(graph, start_node)

    # Print output
    print("\n--- Result ---")
    print("BFS Traversal Order:", " -> ".join(result))