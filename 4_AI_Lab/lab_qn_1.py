# -------------------------------
# Simple Menu-Driven Chatbot
# -------------------------------

# Infinite loop so the chatbot keeps running
while True:

    # Display menu options
    print("\n====== SIMPLE CHATBOT ======")
    print("1. Hello")
    print("2. How are you?")
    print("3. What is your name?")
    print("4. What is the Current Time?")
    print("5. Exit")

    # Take user's choice
    choice = input("Enter your choice (1-5): ")

    # Check the user's choice using if-elif statements
    if choice == "1":
        print("Bot: Hello! Welcome.")

    elif choice == "2":
        print("Bot: I am fine. Thank you!")

    elif choice == "3":
        print("Bot: My name is AI Chatbot.")

    elif choice == "4":
        # Import datetime module only when needed
        from datetime import datetime

        # Get current system time
        current_time = datetime.now().strftime("%H:%M:%S")

        print("Bot: Current Time is", current_time)

    elif choice == "5":
        print("Bot: Goodbye! Have a nice day.")
        break       # Exit the while loop

    else:
        print("Bot: Invalid Choice! Please try again.")