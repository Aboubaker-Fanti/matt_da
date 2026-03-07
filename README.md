# Matt_daemon

A small C++ daemon/server project that runs in background, listens on TCP port **4242**, and handles multiple clients with command-based interaction.

## What this project handles

- Single-instance daemon using a lock file (`/var/lock/matt_daemon.lock`)
- TCP server with up to **3 clients**
- Client timeout handling (inactive clients are dropped)
- Logging with rotation in `/var/log/matt_daemon/matt_daemon.log`
- Basic authentication before command access
- A simple test client executable (`Ben_AFK`)

## Authentication

This project includes login authentication using hashed passwords with `std::hash<std::string>`.

For quick testing, use:
- **ID:** `1`
- **Password:** `fanti`

User hashes are stored in [users.txt](users.txt).

## Build

```bash
make
```

This builds:
- `Matt_daemon` (server daemon)
- `Ben_AFK` (test client)

## How to use

1. Start the daemon (root is required):

```bash
sudo ./Matt_daemon
```

2. In another terminal, connect with the provided client:

```bash
./Ben_AFK
```

3. Authenticate with:
- ID: `1`
- Password: `fanti`

4. After login, test commands:
- `Help` → show available commands
- `bye` → close only your client connection
- `quit` → stop the daemon

## Notes

- Server port: **4242**
- Main log file: `/var/log/matt_daemon/matt_daemon.log`
- Lock file: `/var/lock/matt_daemon.lock`
