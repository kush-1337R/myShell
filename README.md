so its a simple linux shell  i tried to make.



.

🚀 Core Functionality

  - Pipeline Support (|): Seamlessly chain commands together. The shell automatically handles standard output to standard input redirection, allowing complex workflows like cat file.txt | grep "search" | sort.

  - I/O Redirection: Full support for file redirection operators:

    - \> :  Overwrite output to a file.

    - \>\>: Append output to a file.

    - < :   Read input from a file.

  - Command Chaining (&&): Execute multiple commands in a single line. The subsequent command runs only if the previous one succeeds (e.g., mkdir build && cd build).

🛠 Built-in Commands & Navigation

  - Directory Navigation (cd): Supports standard directory traversal (e.g., cd /var/www, cd ..).

  - Smart Prompt: The shell prompt provides real-time context, displaying:

  - Current Username and Hostname (user@machine).

  - Current Working Directory path.

📜 Advanced History & Line Editing

  - Interactive History Navigation:

    - Use Up (↑) and Down (↓) arrow keys to cycle through previous commands instantly.
    - Includes Session-Based Edits: Modifications made to a history entry while scrolling are temporarily remembered for the current input session, preventing data loss if you navigate away and back.

  - Persistent "Starred" History (~):
    - Save frequently used commands by appending the ~ character (e.g., compile_project.sh ~).

    - Quick Access: Retrieve these saved commands via the Alt+H shortcut or by typing shis (Saved History), which launches an interactive selection menu.

  - Full History View: Type history to view the complete list of executed commands.



  - Line Editing: Full support for Left (←) and Right (→) arrow keys, allowing you to move the cursor and edit your command line in place before execution.


