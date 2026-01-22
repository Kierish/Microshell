# Microshell

A lightweight, custom Linux shell implementation written in **C**. 
This project demonstrates low-level system programming concepts including process creation (`fork`, `exec`), file I/O, signal handling, and custom command implementations.

## 📝 About the Project

**Microshell** is a simplified command-line interpreter. It parses user input, handles argument tokenization (including quoted strings), and executes both external system binaries and custom built-in commands.

**Language:** C (POSIX Standard)
**Compiler:** GCC
**Platform:** Linux

## ✨ Key Features

*   **Command Execution:** Executes standard Linux programs (e.g., `ls`, `grep`, `vim`) using `fork()` and `execvp()`.
*   **Custom Prompt:** Displays the current user and working directory with color coding.
*   **Argument Parsing:** Supports arguments enclosed in double quotes (e.g., `echo "Hello World"`).
*   **Signal Handling:** The shell ignores `SIGINT` (Ctrl+C) and `SIGTSTP` (Ctrl+Z) to prevent accidental closure, while allowing child processes to handle them.
*   **Built-in Commands:** Custom implementations of `cd`, `tail`, `stat`, and `exit`.

## 🛠️ Built-in Commands

The shell includes the following custom commands:

| Command | Description | Usage Example |
| :--- | :--- | :--- |
| **cd** | Changes the directory. Supports `~` (Home). | `cd Documents` / `cd ~` |
| **tail** | Prints the last N lines of a file (Default: **3 lines**). | `tail -n 5 file.txt` / `tail file.c` |
| **stat** | Displays detailed file info (Size, Permissions, Inode, Timestamps). | `stat main.c` |
| **help** | Displays the help menu. | `help` |
| **exit** | Exits the shell with an optional status code. | `exit` / `exit 1` |

## 🚀 Getting Started

### Prerequisites

*   **GCC** Compiler
*   **Make**
*   Linux Environment

### Installation & Build

1.  **Clone the repository:**
    ```bash
    git clone https://github.com/Kierish/Microshell.git
    cd Microshell
    ```

2.  **Compile the project:**
    Use the provided Makefile to compile the source code.
    ```bash
    make
    ```

3.  **Run the shell:**
    ```bash
    ./microshell
    # OR
    make run
    ```

4.  **Clean up:**
    To remove compiled binaries:
    ```bash
    make clean
    ```

## 💻 Code Overview

The project relies on standard POSIX system calls:
*   **Process Control:** `fork`, `execvp`, `waitpid`
*   **File I/O:** `open`, `read`, `write`, `lseek`
*   **System Info:** `stat`, `getuid`, `getpwuid`, `getcwd`
*   **Signal Handling:** `signal`, `sigaction`

## 🤝 Contributing

Contributions are welcome!
1.  Fork the repository.
2.  Create a feature branch.
3.  Commit your changes.
4.  Push to the branch and open a Pull Request.

## 📄 License

This project is open-source.

---
**Author:** [Kiryl Kavaliou (Kierish)](https://github.com/Kierish)
