#ifndef BONUS_H
#define BONUS_H

#include <fstream>
#include <functional>
#include <string>
#include <unordered_map>

class Bonus {
private:
  std::unordered_map<size_t, size_t> users;
  std::string filename;
  size_t lastId;

  size_t hashPassword(const std::string &pass);

public:
  Bonus(const std::string &file);
  ~Bonus();

  void loadUsers();
  void saveUsers();

  bool login(size_t id, const std::string &pass);
};

#endif