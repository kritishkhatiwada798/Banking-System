🏦 The Empty Vault (Banking System in C)

A simple console-based banking system written in C.
Manage accounts, deposit/withdraw money, and save data — all from your terminal!

✨ Features
 🆕 Create a new bank account
 🔑 Login with account number & password
 💰 Deposit and withdraw money
 👤 View account details
 ❌ Delete account
 💾 Data persistence between sessions (saved to TEV.dat)

📂 Project Structure
   main.c – Main menu and entry point
   account.c / account.h – Account management features
   utils.c / utils.h – Helper utilities
   TEV.dat – Database file storing accounts

🚀 Getting Started
**NOTE: Don't change the name of the files. 


1. Requirements
   A C compiler (e.g. GCC, MinGW, or Clang)

2. 📥 Download & Compile
   You can get the project in two ways:
    
    1. Clone with Git (recommended)
        If you have Git installed, open a terminal and run the following commands:
        - git clone https://github.com/kritishkhatiwada798/Banking-System.git
        - cd Banking-System
        - gcc main.c account.c utils.c -o bank
        To run the code if on Windows: 
        - bank.exe
        If run the code if on Mac/Linux: 
        - ./bank


     2. Download ZIP
        - Go to the repository page on GitHub.
        - Click the green Code button.
        - Select Download ZIP.
        - Extract the files, then open the extracted folder in a terminal by just right clicking on the extracted folder and selecting open with terminal.                        
        - Then run the following command in your terminal to compile the code: gcc main.c account.c utils.c -o bank
        - To run the Program 
        - Windows: bank.exe
        - Mac/Linux: ./bank




🛠️ Future Improvements
   -Add login and signup for bank authorities
   -Add interest calculation on savings accounts
   -Export account statements to a text file
   -Add PIN reset functionality
   -Improve password security (hashing instead of plain text)

📜 License

This project is licensed under the MIT License.

👤 Author
Kritish Khatiwada 
Email: kritishkhatiwada798@gmail.com  
Location: Copenhagen, Denmark  

💡 Built overnight as a fun project to practice C programming!