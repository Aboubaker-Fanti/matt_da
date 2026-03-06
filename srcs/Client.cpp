#include "../includes/Client.hpp"
#include <unistd.h>

Client::Client() : _fd(-1), _lastSeen(time(NULL)), _authState(0), _tempId(0) {}

Client::~Client() {}

Client::Client(const Client &other)
    : _fd(other._fd), _lastSeen(other._lastSeen), _authState(other._authState),
      _tempId(other._tempId) {}

Client &Client::operator=(const Client &other) {
  if (this != &other) {
    _fd = other._fd;
    _lastSeen = other._lastSeen;
    _authState = other._authState;
    _tempId = other._tempId;
  }
  return *this;
}

int Client::getFd() const { return _fd; }
void Client::setFd(int fd) { _fd = fd; }
time_t Client::getLastSeen() const { return _lastSeen; }
void Client::setLastSeen(time_t t) { _lastSeen = t; }

int Client::getAuthState() const { return _authState; }
void Client::setAuthState(int state) { _authState = state; }
size_t Client::getTempId() const { return _tempId; }
void Client::setTempId(size_t id) { _tempId = id; }

void Client::reset() {
  if (_fd != -1) {
    close(_fd);
  }
  _fd = -1;
  _lastSeen = time(NULL);
  _authState = 0;
  _tempId = 0;
}