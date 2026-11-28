"""
PROGRAM 2: Water Jug Problem (State Space Search using BFS)

PROBLEM: Given two jugs of capacity A and B (A > B), and no measuring lines,
measure exactly D liters of water using the following operations:
  - Fill a jug completely
  - Empty a jug completely
  - Pour water from one jug to another until either the source is empty
    or the destination is full

ALGORITHM:
1. Represent the state as a tuple (a, b) = current water in jug A and jug B.
2. Start state = (0, 0). Goal = any state where a == D or b == D.
3. Initialize a queue with the start state and a visited set.
4. While the queue is not empty:
   a. Dequeue the front state.
   b. If it is the goal state, trace back the path and return it.
   c. Otherwise, generate all valid next states using the 6 possible moves:
      - Fill A, Fill B
      - Empty A, Empty B
      - Pour A -> B, Pour B -> A
   d. For each new state not yet visited, mark visited, store the parent
      state (for path reconstruction), and enqueue it.
5. If the queue empties without reaching the goal, no solution exists.
"""

from collections import deque


def water_jug_bfs(cap_a, cap_b, target):
    start = (0, 0)
    visited = {start}
    parent = {start: None}
    queue = deque([start])

    def next_states(state):
        a, b = state
        states = [
            (cap_a, b),                              # Fill A
            (a, cap_b),                               # Fill B
            (0, b),                                    # Empty A
            (a, 0),                                    # Empty B
            (a - min(a, cap_b - b), b + min(a, cap_b - b)),  # Pour A -> B
            (a + min(b, cap_a - a), b - min(b, cap_a - a)),  # Pour B -> A
        ]
        return states

    while queue:
        state = queue.popleft()
        a, b = state

        if a == target or b == target:
            # reconstruct path
            path = []
            cur = state
            while cur is not None:
                path.append(cur)
                cur = parent[cur]
            return path[::-1]

        for ns in next_states(state):
            if ns not in visited:
                visited.add(ns)
                parent[ns] = state
                queue.append(ns)

    return None  # no solution


if __name__ == "__main__":
    cap_a, cap_b, target = 4, 3, 2
    solution = water_jug_bfs(cap_a, cap_b, target)

    if solution:
        print(f"Solution to measure {target}L using jugs of {cap_a}L and {cap_b}L:")
        for step, (a, b) in enumerate(solution):
            print(f"Step {step}: Jug A = {a}L, Jug B = {b}L")
    else:
        print("No solution exists.")