#pragma once
#include <string>

struct Message {
    int id = 0;
    int userId = 0;          // FK -> User::id
    std::string sentAt;      // YYYY-MM-DD HH:MM
    std::string content;
    int sizeBytes = 0;       // (SUM, AVG)
};