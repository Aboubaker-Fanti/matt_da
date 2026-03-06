#include "../includes/Bonus.hpp"
#include <algorithm>
#include <iostream>

Bonus::Bonus(const std::string &file) : filename(file), lastId(0) {
  loadUsers();
}

Bonus::~Bonus() { saveUsers(); }

size_t Bonus::hashPassword(const std::string &pass) {
  return std::hash<std::string>{}(pass);
}

void Bonus::loadUsers() {
  std::ifstream file(filename);
  if (!file.is_open())
    return;

  size_t id;
  size_t passhash;
  while (file >> id >> passhash) {
    users[id] = passhash;
    if (id > lastId)
      lastId = id;
  }
}

void Bonus::saveUsers() {
  std::ofstream file(filename, std::ios::trunc);
  for (const auto &kv : users) {
    file << kv.first << " " << kv.second << "\n";
  }
}

bool Bonus::login(size_t id, const std::string &pass) {
  auto it = users.find(id);
  if (it == users.end())
    return false;

  return it->second == hashPassword(pass);
}