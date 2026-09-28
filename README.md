# Console Chat in C++

A simple console-based chat application written in **C++** that allows users to register, log in, send private or group messages, and view received messages.

The project demonstrates the use of **classes**, **templates**, **containers**, and **exception handling** in C++.

---

## Features

- User registration with login, password, and name
- User authentication
- Private messaging between users
- Group messaging using `all` as the recipient
- Viewing available messages
- Exception handling
- Template-based message class

---

## Project Structure

The application is built around three main classes:

### `User`

Represents a registered user of the application.

**Fields:**
- `login` — user's login
- `password` — user's password
- `name` — user's display name

**Constructor:**

```cpp
User(string l, string p, string n)
