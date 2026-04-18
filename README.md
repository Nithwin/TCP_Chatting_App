# TCP Chatting App

A simple two-way TCP chat application in C++ with separate client and server programs.

## Project Structure

```text
TCP_Chatting_App/
├── CMakeLists.txt
├── README.md
├── .gitignore
├── src/
│   ├── client.cpp
│   ├── server.cpp
│   ├── main.cpp                  # legacy socket demo (optional build target)
│   └── tempCodeRunnerFile.cpp    # temporary editor file
└── build/                        # local build output (ignored by git)
```

## Build With CMake (Recommended)

```bash
cmake -S . -B build
cmake --build build
```

Compiled binaries are written to:

- `build/bin/chat_server`
- `build/bin/chat_client`

## Run

Open two terminals.

### Terminal 1 (Server)

```bash
./build/bin/chat_server
```

### Terminal 2 (Client)

```bash
./build/bin/chat_client
```

## Optional Legacy Demo Target

If you also want to build the legacy `main.cpp` demo:

```bash
cmake -S . -B build -DBUILD_LEGACY_DEMO=ON
cmake --build build
```

This generates:

- `build/bin/socket_demo`
