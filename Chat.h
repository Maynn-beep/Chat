#pragma once
#ifndef CHAT_H
#define CHAT_H

#include <string>
#include <vector>
#include <map>

using namespace std;

// Класс пользователя
class User {
private:
    string login;
    string password;
    string name;

public:
    User() = default; // <- конструктор по умолчанию
    User(string l, string p, string n);
    string getLogin() const;
    string getName() const;
    bool checkPassword(const string& p) const;
};

// Шаблон для хранения сообщений
template <typename T>
class Message {
private:
    string from;
    string to; // "all" для группового чата
    T content;

public:
    Message(string f, string t, T c);
    string getFrom() const;
    string getTo() const;
    T getContent() const;
    void print() const;
};

// Класс чата
class Chat {
private:
    map<string, User> users; // login -> User
    vector<Message<string>> messages;
    User* currentUser = nullptr;

public:
    void registerUser();
    void loginUser();
    void sendMessage();
    void showMessages() const;
};

#endif