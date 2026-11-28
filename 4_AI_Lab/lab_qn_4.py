"""
PROGRAM 4: Tic-Tac-Toe Game

ALGORITHM:
1. Represent the 3x3 board as a list of 9 cells, initially empty.
2. Display the board and let players alternate turns (Player 'X' and
   Player 'O').
3. On each turn:
   a. Ask the current player to choose an empty cell (1-9).
   b. Mark that cell with the player's symbol.
   c. Check all 8 winning combinations (3 rows, 3 columns, 2 diagonals)
      to see if the current player has won.
   d. If the board is full and no one has won, declare a draw.
4. Switch turns and repeat step 3 until there is a winner or a draw.
"""


def print_board(board):
    for i in range(0, 9, 3):
        row = board[i:i + 3]
        print(" | ".join(cell if cell != "" else str(i + j + 1)
                          for j, cell in enumerate(row)))
        if i < 6:
            print("-" * 9)


def check_winner(board, player):
    win_combinations = [
        (0, 1, 2), (3, 4, 5), (6, 7, 8),   # rows
        (0, 3, 6), (1, 4, 7), (2, 5, 8),   # columns
        (0, 4, 8), (2, 4, 6),              # diagonals
    ]
    return any(all(board[i] == player for i in combo) for combo in win_combinations)


def play_game():
    board = [""] * 9
    current_player = "X"

    while True:
        print_board(board)
        print(f"\nPlayer {current_player}'s turn.")
        try:
            move = int(input("Choose a cell (1-9): ")) - 1
        except ValueError:
            print("Invalid input. Enter a number between 1 and 9.")
            continue

        if move < 0 or move > 8 or board[move] != "":
            print("Invalid move. Try again.")
            continue

        board[move] = current_player

        if check_winner(board, current_player):
            print_board(board)
            print(f"\nPlayer {current_player} wins!")
            break

        if "" not in board:
            print_board(board)
            print("\nIt's a draw!")
            break

        current_player = "O" if current_player == "X" else "X"


if __name__ == "__main__":
    play_game()