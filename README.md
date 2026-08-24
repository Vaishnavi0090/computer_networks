# CS425 — Computer Networks

This repository contains implementations developed as part of the CS425: Computer Networks coursework.

## Repository Structure

```text
computer_networks/
│
├── CS425_HW1/
│   └── crc.cpp
│
├── CS425_HW3/
│   ├── Q1/
│   │   ├── bellman_ford.cpp
│   │   └── dijkstra.cpp
│   │
│   └── Q2/
│       ├── client.py
│       └── server.py
│
└── README.md
```

---

## CS425 HW1 — CRC Error Detection

### Objective

Implemented a Cyclic Redundancy Check (CRC) based error-detection program for generating transmission frames and detecting transmission errors.

### Implementation

- Generates CRC-based transmission frames from input data.
- Supports CRC polynomial patterns.
- Introduces transmission errors at different bit positions.
- Applies CRC to the received frame to determine whether the transmission should be accepted or discarded.

**Source Code:**  
[crc.cpp](./CS425_HW1/crc.cpp)

---

## CS425 HW3

### Q1 — Shortest Path Algorithms

Implemented two classical shortest-path algorithms in C++.

#### Bellman-Ford

Computes shortest paths from a source vertex using the Bellman-Ford algorithm.

**Source Code:**  
[bellman_ford.cpp](./CS425_HW3/Q1/bellman_ford.cpp)

**Compile:**

```bash
g++ -std=c++17 bellman_ford.cpp -o bellman
```

**Run:**

```bash
./bellman
```

#### Dijkstra

Implemented Dijkstra's algorithm for shortest-path computation.

**Source Code:**  
[dijkstra.cpp](./CS425_HW3/Q1/dijkstra.cpp)

**Compile:**

```bash
g++ -std=c++17 dijkstra.cpp -o dijkstra
```

**Run:**

```bash
./dijkstra
```

---

### Q2 — UDP Client-Server Socket Programming

Implemented a UDP-based client-server application using Python socket programming.

The client sends a message to the server, the server processes the received message, and the processed response is returned to the client.

**Client:**  
[client.py](./CS425_HW3/Q2/client.py)

**Server:**  
[server.py](./CS425_HW3/Q2/server.py)

### Run

Open two terminals.

**Server:**

```bash
python server.py
```

**Client:**

```bash
python client.py
```

The implementation was tested using message exchange between the client and server.
