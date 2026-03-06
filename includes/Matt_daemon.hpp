#ifndef MATT_DAEMON_HPP
#define MATT_DAEMON_HPP

#include "Bonus.hpp"
#include "Client.hpp"
#include "Tintin_reporter.hpp"
#include <algorithm>
#include <arpa/inet.h>
#include <cstring>
#include <ctime>
#include <fcntl.h>
#include <netinet/in.h>
#include <signal.h>
#include <sys/file.h>
#include <sys/select.h>
#include <sys/socket.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <unistd.h>
#include <utility>
#include <vector>

extern bool g_running;

#define LOCK_FILE "/var/lock/matt_daemon.lock"
#define PORT 4242
#define MAX_CLIENTS 3

class Matt_daemon {
public:
  Matt_daemon();
  Matt_daemon(const Matt_daemon &other);
  Matt_daemon &operator=(const Matt_daemon &other);
  ~Matt_daemon();

  bool acquireLock();
  void releaseLock();
  void setupSignals();
  void createServer();
  void daemonize();
  void run();

private:
  Tintin_reporter _reporter;
  int _lockFd;
  bool _locked;
  int _serverFd;
  Client _client[MAX_CLIENTS];
  Bonus _bonus;
};

#endif
