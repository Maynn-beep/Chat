#include "Chat.h"
#include <iostream>

using namespace std;

int main() {
    Chat chat;
    int choice;
    setlocale(LC_ALL, "");

    while (true) {
        cout << "\n1. Регистрация\n2. Вход\n3. Отправить сообщение\n4. Показать сообщения\n5. Выход\nВыберите действие: ";
        cin >> choice;

        switch (choice) {
        case 1: chat.registerUser(); break;
        case 2: chat.loginUser(); break;
        case 3: chat.sendMessage(); break;
        case 4: chat.showMessages(); break;
        case 5: cout << "Выход...\n"; return 0;
        default: cout << "Неверный выбор!\n";
        }
    }
}