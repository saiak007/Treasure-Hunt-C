# Treasure Hunt Management System

A menu-driven treasure hunt game in C, built as a Data Structures mini-project.

Registered teams solve a chain of riddles to reach the treasure, earning points for each correct answer.

## Data structures used

| Data structure | Used for |
|---|---|
| Singly linked list | Storing clues: add, delete, search and sort by points |
| Queue (array-based) | Registering teams |
| Stack (array-based) | Going back to previous clues |

## Features

- Register teams and view all teams
- Add, delete, search, display and sort clues
- Play the hunt: answer clues, go back to the previous clue, or exit
- 3-level hint system with score penalties (-2, -3, -5)
- Leaderboard that ranks teams by score

## How to run

```
gcc treasure_hunt.c -o treasure_hunt
./treasure_hunt
```

On Windows, run `treasure_hunt.exe` instead of `./treasure_hunt`.
