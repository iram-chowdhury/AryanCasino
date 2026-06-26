# Aryan Casino

Aryan Casino is a C++ desktop application built with Qt Widgets as a way to test Codex. This first version is a virtual-credit casino simulation for learning GUI & game development structure. 

## Current Features
So far 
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


## v0.1 
- Fixed bug where balance wouldn't be kept after winning 
- Added a registration page to create users 
- Added new game: Blackjack with selectable bet amounts. Deal, Hit, Stand controls. Dealer/player hands & scores. Balance changes for bets, wins, blackjack payouts, pushes & losses. Balance is saved through the same profile system. Normal win returns 2x bet & push returns the bet. Blackjack pays 2.5x. Shows actual card widgets, red suits for hearts/diamonds & black suits for clubs/spades. Styled hidden dealer card & empty card placeholders before a round starts. 
