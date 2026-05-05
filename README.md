# INF224 — Multimedia Manager

Object-oriented C++ multimedia manager with a TCP client-server architecture and a Java Swing frontend. Built as part of the INF224 software engineering course at Télécom Paris.

## Architecture

```
cpp/        C++ backend — OOP multimedia library + TCP server
swing/      Java Swing frontend — remote client GUI
```

### Backend (C++)
- Class hierarchy: `Multimedia` → `Photo`, `Video`, `Film`
- `Group` for managing collections
- `MediaManager` as central controller
- TCP server (`tcpserver`) to handle remote commands from the Java client

### Frontend (Java Swing)
- `MainFrame` — main GUI window
- `RemoteClient` — sends commands to the C++ server over TCP
- `Client` — low-level TCP socket connection

## Build

```bash
# C++ backend
cd cpp && make

# Java frontend
cd swing && make
```

## Tech Stack

C++ · Java · Swing · TCP Sockets · Doxygen · Make
