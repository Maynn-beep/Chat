#include "Chat.h"
#include <iostream>
#include <stdexcept>

using namespace std;

// --- User ---
User::User(string l, string p, string n) : login(l), password(p), name(n) {}

string User::getLogin() const { return login; }
string User::getName() const { return name; }
bool User::checkPassword(const string& p) const { return password == p; }

// --- Message ---
template <typename T>
Message<T>::Message(string f, string t, T c) : from(f), to(t), content(c) {}

template <typename T>
string Message<T>::getFrom() const { return from; }

template <typename T>
string Message<T>::getTo() const { return to; }

template <typename T>
T Message<T>::getContent() const { return content; }

template <typename T>
void Message<T>::print() const {
    cout << "[" << from << " -> " << to << "]: " << content << endl;
}

// --- Chat ---
void Chat::registerUser() {
    string login, password, name;
    cout << "Введите логин: ";
    cin >> login;
    if (users.find(login) != users.end()) {
        cout << "Пользователь с таким логином уже существует!\n";
        return;
    }
    cout << "Введите пароль: ";
    cin >> password;
    cout << "Введите имя: ";
    cin >> name;

    users[login] = User(login, password, name);
    cout << "Пользователь " << name << " зарегистрирован успешно!\n";
}

void Chat::loginUser() {
    string login, password;
    cout << "Введите логин: ";
    cin >> login;
    cout << "Введите пароль: ";
    cin >> password;

    try {
        if (users.find(login) == users.end())
            throw runtime_error("Пользователь не найден!");

        if (!users[login].checkPassword(password))
            throw runtime_error("Неверный пароль!");

        currentUser = &users[login];
        cout << "Добро пожаловать, " << currentUser->getName() << "!\n";
    }
    catch (runtime_error& e) {
        cout << "Ошибка: " << e.what() << endl;
    }
}

void Chat::sendMessage() {
    if (!currentUser) {
        cout << "Сначала войдите в систему!\n";
        return;
    }

    string to;
    cout << "Введите получателя (или 'all' для группового чата): ";
    cin >> to;
    string content;
    cin.ignore();
    cout << "Введите сообщение: ";
    getline(cin, content);

    if (to != "all" && users.find(to) == users.end()) {
        cout << "Пользователь не найден!\n";
        return;
    }

    Message<string> msg(currentUser->getName(), to, content);
    messages.push_back(msg);
    cout << "Сообщение отправлено!\n";
}

void Chat::showMessages() const {
    if (!currentUser) {
        cout << "Сначала войдите в систему!\n";
        return;
    }

    cout << "--- Сообщения ---\n";
    for (const auto& msg : messages) {
        if (msg.getTo() == "all" || msg.getTo() == currentUser->getLogin() || msg.getFrom() == currentUser->getName()) {
            msg.print();
        }
    }
    cout << "-----------------\n";
}

// Явная инстанциация шаблона, чтобы компилятор сгенерировал код
template class Message<string>;