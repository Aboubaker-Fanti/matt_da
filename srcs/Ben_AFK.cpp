#include <arpa/inet.h>
#include <iostream>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 4242

int main() {
  int clientFd;
  struct sockaddr_in addr;
  std::string msg;

  clientFd = socket(AF_INET, SOCK_STREAM, 0);
  if (clientFd == -1) {
    std::cerr << "Error: could not create socket" << std::endl;
    return 1;
  }
  addr.sin_family = AF_INET;
  addr.sin_port = htons(PORT);
  addr.sin_addr.s_addr = inet_addr("127.0.0.1");
  if (connect(clientFd, (struct sockaddr *)&addr, sizeof(addr)) == -1) {
    std::cerr << "Error: could not connect to server" << std::endl;
    return 1;
  }

  std::cout << "\033[1;32m" << "Welcome to the MATT_DAEMON" << "\033[0m"
            << std::endl;
  std::cout << "Type 'quit' to exit" << std::endl;

  fd_set readfds;
  while (true) {
    FD_ZERO(&readfds);
    FD_SET(STDIN_FILENO, &readfds);
    FD_SET(clientFd, &readfds);

    int maxFd = clientFd;

    if (select(maxFd + 1, &readfds, NULL, NULL, NULL) == -1) {
      break;
    }

    if (FD_ISSET(clientFd, &readfds)) {
      char buffer[1024];
      int bytesRead = recv(clientFd, buffer, sizeof(buffer) - 1, 0);
      if (bytesRead <= 0) {
        std::cout << "\n\033[1;31mConnection closed by server.\033[0m\n";
        break;
      }
      buffer[bytesRead] = '\0';
      std::cout << buffer;
      std::cout.flush();
    }

    if (FD_ISSET(STDIN_FILENO, &readfds)) {
      if (!std::getline(std::cin, msg)) {
        break;
      }
      send(clientFd, (msg + "\n").c_str(), msg.size() + 1, 0);
    }
  }

  close(clientFd);
  return 0;
}