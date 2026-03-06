#include "Matt_daemon.hpp"
#include <iostream>
#include <sys/types.h>

bool g_running = true;

static void signalHandler(int signum) {
  (void)signum;
  g_running = false;
}

Matt_daemon::Matt_daemon()
    : _lockFd(-1), _locked(false), _serverFd(-1), _bonus("users.txt") {}

Matt_daemon::Matt_daemon(const Matt_daemon &other)
    : _lockFd(-1), _locked(false), _serverFd(-1), _bonus(other._bonus) {
  (void)other;
}

Matt_daemon &Matt_daemon::operator=(const Matt_daemon &other) {
  (void)other;
  return *this;
}

Matt_daemon::~Matt_daemon() {
  for (int i = 0; i < MAX_CLIENTS; i++) {
    _client[i].reset();
  }
  if (_serverFd != -1)
    close(_serverFd);
  if (_locked)
    releaseLock();
}

bool Matt_daemon::acquireLock() {
  _lockFd = open(LOCK_FILE, O_CREAT | O_RDWR, 0644);
  if (_lockFd == -1) {
    _reporter.log("ERROR", "Could not open lock file.");
    return false;
  }
  if (flock(_lockFd, LOCK_EX | LOCK_NB) == -1) {
    std::cerr << "Can't open :" << LOCK_FILE << std::endl;
    _reporter.log("ERROR", "Error file locked.");
    close(_lockFd);
    _lockFd = -1;
    return false;
  }
  _locked = true;
  return true;
}

void Matt_daemon::releaseLock() {
  if (_lockFd != -1) {
    flock(_lockFd, LOCK_UN);
    close(_lockFd);
    unlink(LOCK_FILE);
    _lockFd = -1;
  }
  _locked = false;
}

void Matt_daemon::setupSignals() {
  struct sigaction sa;

  sa.sa_handler = signalHandler;
  sa.sa_flags = 0;
  sigemptyset(&sa.sa_mask);

  sigaction(SIGINT, &sa, NULL);  // Ctrl+C / kill -2
  sigaction(SIGTERM, &sa, NULL); // kill / kill -15
  sigaction(SIGHUP, &sa, NULL);  // kill -1
  sigaction(SIGQUIT, &sa, NULL); // Ctrl+\ / kill -3
}

void Matt_daemon::createServer() {
  struct sockaddr_in addr;
  int opt = 1;

  _serverFd = socket(AF_INET, SOCK_STREAM, 0);
  if (_serverFd == -1) {
    _reporter.log("ERROR", "Could not create socket.");
    return;
  }
  setsockopt(_serverFd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

  memset(&addr, 0, sizeof(addr));
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = INADDR_ANY;

  if (bind(_serverFd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    _reporter.log("ERROR", "Could not bind socket.");
    close(_serverFd);
    _serverFd = -1;
    return;
  }
  if (listen(_serverFd, MAX_CLIENTS) == -1) {
    _reporter.log("ERROR", "Could not listen on socket.");
    close(_serverFd);
    _serverFd = -1;
    return;
  }
}

void Matt_daemon::daemonize() {
  pid_t pid = fork();
  int fd;

  if (pid < 0) {
    _reporter.log("ERROR", "Could not fork.");
    return;
  }
  if (pid > 0) {
    exit(0);
  }
  if (setsid() == -1) {
    _reporter.log("ERROR", "Could not create session.");
    return;
  }
  pid = fork();
  if (pid < 0) {
    _reporter.log("ERROR", "Could not fork.");
    return;
  }
  if (pid > 0) {
    exit(0);
  }
  if (chdir("/") == -1) {
    _reporter.log("ERROR", "Could not change directory.");
    return;
  }
  umask(0);
  close(STDIN_FILENO);
  close(STDOUT_FILENO);
  close(STDERR_FILENO);
  fd = open("/dev/null", O_RDWR);
  if (fd == -1) {
    _reporter.log("ERROR", "Could not open /dev/null.");
    return;
  }
  dup2(fd, STDIN_FILENO);
  dup2(fd, STDOUT_FILENO);
  dup2(fd, STDERR_FILENO);
}

void Matt_daemon::run() {
  fd_set readfds;

  while (g_running) {
    FD_ZERO(&readfds);
    FD_SET(_serverFd, &readfds);
    int maxFd = _serverFd;

    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (_client[i].getFd() != -1) {
        FD_SET(_client[i].getFd(), &readfds);
        if (_client[i].getFd() > maxFd)
          maxFd = _client[i].getFd();
      }
    }

    struct timeval timeout;

    timeout.tv_sec = 1;
    timeout.tv_usec = 0;
    if (select(maxFd + 1, &readfds, NULL, NULL, &timeout) == -1) {
      if (!g_running) { // Signal interrupted select
        _reporter.log("INFO", "Signal handler.");
        break;
      }
      _reporter.log("ERROR", "Select error.");
      continue;
    }

    time_t now = time(NULL);
    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (_client[i].getFd() != -1 && now - _client[i].getLastSeen() > 60) {
        // Timed out!
        _reporter.log("INFO", "Client timed out.");
        _client[i].reset();
      }
    }

    if (FD_ISSET(_serverFd, &readfds)) {
      struct sockaddr_in clientAddr;
      socklen_t clientAddrLen = sizeof(clientAddr);
      int clientFd =
          accept(_serverFd, (struct sockaddr *)&clientAddr, &clientAddrLen);

      if (clientFd == -1) {
        _reporter.log("ERROR", "Could not accept client.");
      } else {
        int added = 0;
        for (int i = 0; i < MAX_CLIENTS; i++) {
          if (_client[i].getFd() == -1) {
            _client[i].setFd(clientFd);
            _client[i].setLastSeen(time(NULL));
            added = 1;
            break;
          }
        }
        if (!added) {
          close(clientFd); // Max clients reached, reject
        } else {
          send(clientFd, "ID: ", 4, 0);
        }
      }
    }

    for (int i = 0; i < MAX_CLIENTS; i++) {
      if (_client[i].getFd() == -1 || !FD_ISSET(_client[i].getFd(), &readfds))
        continue;

      char buffer[1024];
      int bytesRead = recv(_client[i].getFd(), buffer, sizeof(buffer) - 1, 0);

      if (bytesRead <= 0) { // 0 = disconnect, -1 = error
        _client[i].reset();
        continue;
      }

      _client[i].setLastSeen(time(NULL));

      buffer[bytesRead] = '\0';

      std::string msg(buffer);
      while (!msg.empty() && (msg.back() == '\n' || msg.back() == '\r'))
        msg.pop_back();

      if (_client[i].getAuthState() == 0) {
        try {
          size_t id = std::stoul(msg);
          _client[i].setTempId(id);
          _client[i].setAuthState(1);
          send(_client[i].getFd(), "Password: ", 10, 0);
        } catch (...) {
          send(_client[i].getFd(), "Invalid format. ID: ", 20, 0);
        }
        continue;
      } else if (_client[i].getAuthState() == 1) {
        if (_bonus.login(_client[i].getTempId(), msg)) {
          _client[i].setAuthState(2);
          send(_client[i].getFd(), "Welcome!\nType \"Help\" For Available Commands\n", 44, 0);
          _reporter.log("INFO", "Client authenticated.");
        } else {
          send(_client[i].getFd(), "Authentication failed.\n", 23, 0);
          _reporter.log("ERROR", "Authentication failed.");
          _client[i].reset();
        }
        continue;
      }

      if (msg == "Help") {
        send(_client[i].getFd(), "Available commands:\n ", 20, 0);
        send(_client[i].getFd(), "- Help\n", 7, 0);
        send(_client[i].getFd(), "- quit (to quit the daemon)\n", 28, 0);
        send(_client[i].getFd(), "- bye (to close the connection)\n", 32, 0);
      } else if (msg == "bye") {
        send(_client[i].getFd(), "Bye Bye!\n", 9, 0);
        _client[i].reset();
      } else if (msg == "quit") {
        _reporter.log("INFO", "Request quit.");
        g_running = false;
        break;
      }

      _reporter.log("LOG", "User input: " + msg);
    }
  }
}
