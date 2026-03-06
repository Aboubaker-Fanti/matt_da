#ifndef CLIENT_HPP
#define CLIENT_HPP

#include <ctime>

class Client {
public:
  Client();
  ~Client();
  Client(const Client &other);
  Client &operator=(const Client &other);

  int getFd() const;
  void setFd(int fd);
  time_t getLastSeen() const;
  void setLastSeen(time_t t);

  int getAuthState() const;
  void setAuthState(int state);
  size_t getTempId() const;
  void setTempId(size_t id);

  void reset();

private:
  int _fd;
  time_t _lastSeen;
  int _authState;
  size_t _tempId;
};

#endif