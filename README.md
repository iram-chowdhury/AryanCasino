# Aryan Casino

Aryan Casino is a C++ desktop application built with Qt Widgets as a way to test Codex. This first version is a virtual-credit casino simulation for learning GUI & game development structure. 

## Current Features
So far we have 
- Login page with starter local authentication
- Main menu with balance display
- Add Balance button that adds virtual $10.00 credits
- Slot Machine game with selectable bet amounts
- Double Down choice after wins
- Settings placeholder screen
- Modular C++ classes for easy expansion

## Starter Login

For the local/offline starter version, use:

```text
Username: player
Password: password
```

The authentication code is intentionally isolated in `AuthManager`, so a later version can replace local validation with an online API.

## Build Requirements

- C++17 compiler
- CMake 3.16 or newer
- Qt 6 Widgets, or Qt 5 Widgets

## Build Steps

From the `AryanCasino` folder:

```bash
cmake -S . -B build
cmake --build build
```

Then run the generated `AryanCasino` executable from the build folder.

## Online Login Expansion Plan

The current app is local-first. Later, `AuthManager::login` can be changed to call a backend service that validates usernames and passwords. A production-ready online version should use:

- HTTPS API calls
- Hashed and salted passwords on the server
- User records stored in a database
- Session tokens returned after login
- Never storing raw passwords in the app

The GUI screens should not need major rewrites when that change happens.
