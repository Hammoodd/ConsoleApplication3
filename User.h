#pragma once
#include <string>

struct User {
    int id = 0;
    std::string username;
    std::string email;
    std::string status; // "online", "offline", "banned"
};