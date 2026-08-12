# TCP Client-Server

A simple **TCP client-server network programming project in C++** built from scratch on Linux using the **BSD/POSIX socket API**.

This project demonstrates how two processes communicate reliably over a network using the **Transmission Control Protocol (TCP)**.

---

## 📌 Project Overview

The project consists of two programs:

* **TCP Server** – creates a socket, binds it to an IP address and port, listens for incoming connections, accepts a client, and communicates with it.
* **TCP Client** – creates a socket, connects to the server, and exchanges messages with the server.

### Communication Flow

```text
              TCP Connection
        ┌────────────────────────┐
        │                        │
        ▼                        │
┌───────────────┐          ┌───────────────┐
│  TCP Client   │◄────────►│   TCP Server  │
│               │          │               │
│ socket()      │          │ socket()      │
│ connect()     │          │ bind()        │
│ send()/recv() │          │ listen()      │
└───────────────┘          │ accept()      │
                           │ send()/recv() │
                           └───────────────┘
```

---

## 🚀 Features

* TCP-based client-server communication
* IPv4 socket programming
* Reliable connection-oriented communication
* Server-side `bind()`, `listen()`, and `accept()`
* Client-side `connect()`
* Message exchange using `send()` and `recv()`
* Implemented using C++ and Linux socket APIs
* Runs directly from the Linux terminal

---

## 🛠️ Technologies Used

| Technology        | Purpose                               |
| ----------------- | ------------------------------------- |
| C++               | Programming language                  |
| TCP               | Transport-layer communication         |
| IPv4              | Network addressing                    |
| Linux             | Development and execution environment |
| POSIX/BSD Sockets | Network programming API               |
| g++               | C++ compiler                          |

---

## 📂 Project Structure

```text
tcp-client-server/
│
├── server.cpp       # TCP server implementation
├── client.cpp       # TCP client implementation
└── README.md        # Project documentation
```

---

## 🔑 Important Socket Concepts

### 1. Socket

A socket is an endpoint used for communication between two machines or processes.

```cpp
int sockfd = socket(AF_INET, SOCK_STREAM, 0);
```

Here:

* `AF_INET` → IPv4
* `SOCK_STREAM` → TCP
* `0` → Select the appropriate protocol automatically

---

## 🖥️ Server Workflow

The TCP server follows these steps:

```text
socket()
   ↓
bind()
   ↓
listen()
   ↓
accept()
   ↓
recv()/send()
   ↓
close()
```

### 1. `socket()`

Creates the server socket.

```cpp
int server_fd = socket(AF_INET, SOCK_STREAM, 0);
```

### 2. `bind()`

Associates the socket with an IP address and port.

```cpp
bind(server_fd, ...);
```

### 3. `listen()`

Places the server socket into listening mode.

```cpp
listen(server_fd, 5);
```

### 4. `accept()`

Accepts an incoming client connection.

```cpp
int client_fd = accept(server_fd, ...);
```

A new socket is returned for communicating with that specific client.

### 5. `send()` / `recv()`

Used to exchange data between the server and client.

```cpp
recv(client_fd, buffer, sizeof(buffer), 0);
send(client_fd, message, strlen(message), 0);
```

### 6. `close()`

Closes the socket after communication is complete.

```cpp
close(client_fd);
close(server_fd);
```

---

## 💻 Client Workflow

The TCP client follows these steps:

```text
socket()
   ↓
connect()
   ↓
send()/recv()
   ↓
close()
```

### 1. `socket()`

Creates the client socket.

```cpp
int sock = socket(AF_INET, SOCK_STREAM, 0);
```

### 2. `connect()`

Connects the client to the server.

```cpp
connect(sock, ...);
```

### 3. `send()` / `recv()`

Exchanges messages with the server.

```cpp
send(sock, message, strlen(message), 0);
recv(sock, buffer, sizeof(buffer), 0);
```

### 4. `close()`

Terminates the connection.

```cpp
close(sock);
```

---

## 🔄 TCP Connection Establishment

When the client connects to the server, TCP establishes a connection using the **three-way handshake**:

```text
Client                         Server
  │                              │
  │ -------- SYN --------------> │
  │                              │
  │ <------ SYN + ACK ---------- │
  │                              │
  │ -------- ACK --------------> │
  │                              │
  │       Connection Ready       │
  │                              │
```

After the connection is established, application data can be exchanged.

---

## ▶️ How to Run

### 1. Clone the Repository

```bash
git clone <your-repository-url>
cd tcp-client-server
```

### 2. Compile the Server

```bash
g++ server.cpp -o server
```

### 3. Compile the Client

```bash
g++ client.cpp -o client
```

---

## 🖥️ Start the Server

Open the first terminal:

```bash
./server
```

The server will start listening for incoming TCP connections.

Example:

```text
Server started...
Waiting for client connection...
```

---

## 💻 Start the Client

Open another terminal:

```bash
./client
```

The client connects to the server.

Example:

```text
Connected to server.
Enter message:
Hello Server
```

The server receives the message:

```text
Client: Hello Server
```

The server can then send a response:

```text
Server: Hello Client
```

---

## 🧪 Example Communication

### Client

```text
Connected to server.
Enter message: Hello Server
Server response: Hello Client
```

### Server

```text
Server started...
Waiting for client connection...
Client connected.
Client message: Hello Server
Response sent.
```

---

## 🌐 Localhost Communication

For testing both programs on the same computer, the client can connect to:

```text
127.0.0.1
```

`127.0.0.1` is the **loopback address**, which refers to the local machine.

Example:

```text
Client
  │
  │ TCP
  ▼
127.0.0.1:8080
  │
  ▼
Server
```

The port number can be configured in the server and must match the port used by the client.

---

## 🧠 Key Functions Used

| Function    | Purpose                        |
| ----------- | ------------------------------ |
| `socket()`  | Creates a socket               |
| `bind()`    | Assigns IP address and port    |
| `listen()`  | Waits for incoming connections |
| `accept()`  | Accepts a client connection    |
| `connect()` | Connects client to server      |
| `send()`    | Sends data                     |
| `recv()`    | Receives data                  |
| `close()`   | Closes socket                  |

---

## 🔮 Future Improvements

Possible improvements to this project include:

* Support multiple clients
* Implement multithreading
* Add a proper chat system
* Handle client disconnections
* Add message framing
* Implement graceful server shutdown
* Add logging
* Support communication between different machines
* Implement a concurrent server using threads
* Add a simple application-level protocol

---

## 📌 TCP vs UDP

This project uses **TCP** because TCP provides:

* Connection-oriented communication
* Reliable delivery
* Ordered data
* Error detection
* Retransmission of lost packets
* Flow and congestion control

Unlike TCP, UDP is connectionless and does not guarantee delivery or ordering.

---

## 🏗️ Architecture

```text
                    Application Layer
                           │
                    Client / Server
                           │
                           ▼
                     Socket API
                           │
                           ▼
                          TCP
                           │
                           ▼
                          IP
                           │
                           ▼
                    Network Interface
```

---

## 👨‍💻 Author

**Roshan Polai**
---

This project serves as a foundation for learning more advanced topics such as **multi-client servers, threads, synchronization, HTTP servers, network protocols, and distributed systems**.
