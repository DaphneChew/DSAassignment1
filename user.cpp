#include "user.h"

User::User(string u, string p) {
    username = u;
    password = p;
}

bool User::login(string u, string p) {
    return (username == u && password == p);
}

void User::setUsername(string u) {
    username = u;
}

void User::setPassword(string p) {
    password = p;
}

string User::getUsername() {
    return username;
}

void User::displayUser() {
    cout << "Username: " << username << endl;
    cout << "Role: " << getRole() << endl;
}