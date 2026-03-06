#include "Matt_daemon.hpp"
#include <iostream>
#include <sstream>

int main() {
  Tintin_reporter reporter;
  Matt_daemon daemon;

  if (getuid() != 0) {
    std::cerr << "Error: Matt_daemon requires root privileges." << std::endl;
    return 1;
  }

  reporter.log("INFO", "Started.");

  if (!daemon.acquireLock()) {
    reporter.log("INFO", "Quitting.");
    return 1;
  }

  reporter.log("INFO", "Creating server.");
  daemon.setupSignals();
  daemon.createServer();
  reporter.log("INFO", "Server created.");

  reporter.log("INFO", "Entering Daemon mode.");
  daemon.daemonize();

  std::ostringstream oss;
  oss << "started. PID: " << getpid() << ".";
  reporter.log("INFO", oss.str());

  daemon.run();

  reporter.log("INFO", "Quitting.");
  return 0;
}
