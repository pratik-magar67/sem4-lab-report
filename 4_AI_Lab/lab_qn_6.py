"""
PROGRAM 6: Depth-First Search (DFS)

ALGORITHM:
1. Choose a starting node and mark it visited.
2. Push the starting node onto a stack (or use recursion, which
   implicitly uses the call stack).
3. While the stack is not empty (or in the recursive version, at each call):
   a. Pop (or visit) the current node and process/print it.
   b. For each unvisited neighbor of that node:
      - Mark it as visited.
      - Push it onto the stack (or recursively call DFS on it).
4. Repeat until the stack is empty / all reachable nodes are visited.
   (DFS explores as far as possible along each branch before backtracking.)
"""

def dfs_recursive(graph, node, visited=None, order=None):
    if visited is None:
        visited = set()
    if order is None:
        order = []

    visited.add(node)
    order.append(node)

    for neighbor in graph.get(node, []):
        if neighbor not in visited:
            dfs_recursive(graph, neighbor, visited, order)

    return order


def dfs_iterative(graph, start):
    visited = set()
    stack = [start]
    order = []

    while stack:
        node = stack.pop()
        if node not in visited:
            visited.add(node)
            order.append(node)
            # Push neighbors in reverse so leftmost neighbor is visited first
            for neighbor in reversed(graph.get(node, [])):
                if neighbor not in visited:
                    stack.append(neighbor)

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
        start_node = input("\nEnter starting node for DFS: ").strip()
        if start_node in graph:
            break
        print(f"Error: Node '{start_node}' not found in the graph. Try again.")

    # Execute recursive DFS
    result_recursive = dfs_recursive(graph, start_node)

    # Execute iterative DFS
    result_iterative = dfs_iterative(graph, start_node)

    # Print results
    print("\n--- Results ---")
    print("DFS (Recursive):", " -> ".join(result_recursive))
    print("DFS (Iterative):", " -> ".join(result_iterative))