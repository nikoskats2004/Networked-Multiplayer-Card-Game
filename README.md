# Multiplayer Card Game using TCP Sockets

A networked card game implementation in C based on the Client-Server architecture. This project enables remote gameplay between a client and a server using TCP/IP protocols.

## Technical Overview
- Architecture: Client-Server model using TCP sockets (AF_INET, SOCK_STREAM).
- Concurrency: The server utilizes fork() to handle multiple client connections simultaneously.
- Modular Design: The game logic is separated from the network code (game.c/game.h) for maintainability and reusability.

## Key Components
- server.c: Initializes the server on port 8080, accepts connections, and manages game sessions using child processes.
- client.c: Connects to the server, sends user commands, and displays the game state received from the server.
- game.c: Contains core logic including deck initialization, shuffling, and rule enforcement.
- game.h: Header file defining data structures (Player, Card, GameState) and function prototypes.

## How to Run (Linux/WSL)
To run this project, you need to compile the server (linking the game logic) and the client separately.

### 1. Compile the Server
gcc server.c game.c -o server

### 2. Compile the Client
gcc client.c -o client

### 3. Execution
Step 1: Open a terminal and start the server.
./server

Step 2: Open a new terminal window and start the client.
./client

Step 3: Follow the on-screen menu to Create an Account or Login.
