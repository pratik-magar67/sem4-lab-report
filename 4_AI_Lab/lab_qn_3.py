"""
PROGRAM 3: N-Queens Problem (Constraint Satisfaction Problem - Backtracking)

PROBLEM: Place N queens on an N x N chessboard so that no two queens
attack each other (same row, column, or diagonal).

ALGORITHM (Backtracking):
1. Represent the board as an array `pos` where pos[row] = column of the
   queen placed in that row (one queen per row, one per column guaranteed).
2. Start placing queens row by row, beginning at row 0.
3. For the current row, try each column from 0 to N-1:
   a. Check if placing a queen at (row, col) is "safe": no other placed
      queen shares the same column, or the same diagonal.
   b. If safe, place the queen (pos[row] = col) and recurse to the next row.
   c. If the recursive call succeeds (reaches row == N), a full valid
      solution has been found.
   d. If it fails, remove the queen (backtrack) and try the next column.
4. If no column works for the current row, backtrack to the previous row.
5. Repeat until all solutions are found (or stop at the first solution).
"""


def is_safe(pos, row, col):
    for r in range(row):
        c = pos[r]
        if c == col or abs(c - col) == abs(r - row):
            return False
    return True


def solve_n_queens(n):
    solutions = []
    pos = [-1] * n

    def backtrack(row):
        if row == n:
            solutions.append(pos.copy())
            return
        for col in range(n):
            if is_safe(pos, row, col):
                pos[row] = col
                backtrack(row + 1)
                pos[row] = -1  # backtrack

    backtrack(0)
    return solutions


def print_board(pos, n):
    for row in range(n):
        line = ["Q" if pos[row] == col else "." for col in range(n)]
        print(" ".join(line))
    print()


if __name__ == "__main__":
    n = 8
    solutions = solve_n_queens(n)
    print(f"Total solutions for {n}-Queens: {len(solutions)}\n")
    print("First solution:")
    print_board(solutions[0], n)