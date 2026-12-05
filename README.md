# MayDay-404

A console-based air traffic control game written in C++. The player is a Chief Radar Officer (CRO) who has to land flights, handle emergencies, and keep the airspace secure for a fixed number of ticks. Every system in the game is built on a hand-written data structure. No STL containers or `std::string` are used; even the string type is a custom class.

## Team

| Name | Roll No. |
|---|---|
| Maryam Salman | 25F-0729 |
| Muhammad Rehan Akas | 25F-0718 |

Section: 3F
Instructor: Mam Zainab Noor

## Data Structures Used

| Module | Feature | Data Structure / Algorithm | Author |
|---|---|---|---|
| Foundation | Custom string class `word`, helper utilities | Dynamic char array, operator overloading, naive string matching | Maryam |
| 1 | Aircraft and crew registry | Hash table (open addressing, linear probing), singly linked lists | Maryam |
| 2 | Landing and emergency dispatch | FIFO queue (linked list), min-heap | Maryam |
| 3 | Command history and undo | Doubly linked list, stack | Rehan |
| 4 and 5 | Flight manifest and index | Binary search tree, AVL tree | Rehan |
| 6 | Airspace network | Graph (adjacency list and adjacency matrix) | Maryam |
| 7 | Radar sweep | BFS with circular queue, DFS with stack | Rehan |
| 8 | Fastest intercept route | Dijkstra's algorithm with a min-heap | Maryam |
| 9 | Minimum radar coverage | Prim's minimum spanning tree | Rehan |
| 11 | File persistence and leaderboard | File I/O, insertion sort | Rehan |
| 10 | Game loop and UI | Engine core and tick simulation (Rehan), menu handlers and game loop (Maryam) | Both |

## Repository Structure

The program is split into one file per module. Each file contains the code for that module only, and together they form a single C++ program.

```
.
├── FOUNDATION                                  (custom string class and helper functions)
├── MODULE 1: AIRCRAFT AND CREW REGISTRY        (hash table, linked lists)
├── MODULE 2: LANDING & EMERGENCY DISPATCH      (FIFO queue, min-heap)
├── MODULE 3:COMMAND HISTORY                    (doubly linked list, stack)
├── MODULE 4 & 5: FLIGHT MANIFEST AND INDEX     (BST, AVL tree)
├── MODULE 6: AIRSPACE NETWORK                  (graph)
├── MODULE 7: RADAR SWEEP                       (BFS, DFS)
├── MODULE 8: FASTEST INTERCEPT ROUTE           (Dijkstra)
├── MODULE 9: MINIMUM RADAR COVERAGE            (Prim's MST)
├── MODULE 11: FILE PERSISTENCE & LEADERBOARD   (file I/O, insertion sort)
├── MODULE 10: GAME LOOP & UI                   (game engine and menus)
├── MAIN ENTRY POINT                            (main function)
└── README.md
```

## Building and Running

Requirements: a C++ compiler with C++11 support (g++, clang++, or MSVC).

The module files depend on each other, so they cannot be compiled one by one. Copy their contents, in the order below, into a single file named `MayDay404.cpp`:

1. FOUNDATION
2. MODULE 1: AIRCRAFT AND CREW REGISTRY
3. MODULE 2: LANDING & EMERGENCY DISPATCH
4. MODULE 3:COMMAND HISTORY
5. MODULE 4 & 5: FLIGHT MANIFEST AND INDEX
6. MODULE 6: AIRSPACE NETWORK
7. MODULE 7: RADAR SWEEP
8. MODULE 8: FASTEST INTERCEPT ROUTE
9. MODULE 9: MINIMUM RADAR COVERAGE
10. MODULE 11: FILE PERSISTENCE & LEADERBOARD
11. MODULE 10: GAME LOOP & UI
12. MAIN ENTRY POINT

Note that Module 11 comes before Module 10, because the game engine uses the leaderboard class.

Then compile and run:

```
g++ -std=c++11 MayDay404.cpp -o mayday404
./mayday404
```

On Windows with g++:

```
g++ -std=c++11 MayDay404.cpp -o mayday404.exe
mayday404.exe
```

Run the program from the folder that contains the data files described below.

## How It Works

The game runs in ticks. Each turn the player gets a limited number of actions (default 2), then ends the turn to advance the tick. On each tick, flights move one hop toward their assigned runway, fuel drops by one, and emergency timers count down.

Flights are dispatched by priority:

- Priority 9 (Normal) goes into the FIFO landing queue.
- Priorities 1 to 8 go into a min-heap ordered by priority, then by arrival tick.

### Priority levels

| Priority | Type | Default window (ticks) |
|---|---|---|
| 1 | War | 2 |
| 2 | Hijack | 2 to 3 |
| 3 | Cyber | 1 to 3 |
| 4 | Missing (handled separately, not a flight) | - |
| 5 | Fuel | 5 |
| 6 | Medical | 4 |
| 7 | Weather | 4 |
| 8 | Mechanical | 5 |
| 9 | Normal | 8 |

### Win and lose conditions

Win: survive all ticks (default 30).

Lose if any of these happen:

- A flight crashes (out of fuel, or an unresolved fuel, weather or mechanical emergency)
- A hijack succeeds
- A war aircraft is not handled in time
- A cyber attack is not countered in time
- A missing flight breaches the Restricted Zone
- Credibility reaches zero

### Credibility

The player starts with 100 credibility (capped at 200). Successful landings and resolved emergencies add credibility. Invalid commands cost 5 (10 if the control tower is degraded), and failures cost more.

### Control tower degradation

If a cyber attack is left unhandled past its window, the control tower becomes degraded. Clear for Runway, Reroute Flight and Find Fastest Route then cost 2 actions instead of 1.

## Menu Options

| # | Option | # | Option |
|---|---|---|---|
| 1 | Register Aircraft | 13 | Display Pending Arrivals |
| 2 | Register Crew Member | 14 | Display Crew Members |
| 3 | Search Flight by Call Sign | 15 | Display Flight Records |
| 4 | Add Normal Arrival | 16 | Display Airspace Network |
| 5 | Add Emergency Arrival | 17 | BFS Radar Sweep |
| 6 | Process Next Landing | 18 | DFS Sector Traversal |
| 7 | Clear Flight for Runway | 19 | Search for Missing Flight |
| 8 | Reroute Flight | 20 | Find Fastest Route to Runway |
| 9 | Intercept Aircraft | 21 | Generate Minimum Radar Coverage |
| 10 | Escalate Priority | 22 | Compare BST and AVL Heights |
| 11 | Counter Cyber Attack | 23 | End Turn / Advance Tick |
| 12 | Undo Last Command | 24 | Exit to Main Menu |

Options 13 to 16, 22, 23 and 24 do not use up an action. Undo only works within the current turn.

## Data Files

The game reads its data from plain text files placed in the same folder as the executable. These files are not part of this repository. If a file is missing, the game prints a warning and falls back to defaults where possible (built-in airspace and default rules). Without `flights.txt`, `crew.txt` and `scenario.txt`, the game starts with no flights, so flights have to be added manually from the menu.

All files use `|` as the field separator and ignore blank lines and lines starting with `#`.

### `rules.txt`

```
max_ticks=30
start_credibility=100
actions_per_turn=2
```

### `airspace.txt`

```
SECTOR|Control Tower
RUNWAY|Runway 12|EMERGENCY
RUNWAY|Runway 04
CORRIDOR|Control Tower|Runway 12|60
```

Corridor weights are travel times in seconds. 30 seconds equals one tick.

### `flights.txt`

```
callsign|type|airline|origin|destination|passengers|fuel|sector|runway|arrival|priority|pilot
```

Priority must be 1 to 9, excluding 4. Lines that fail validation are skipped with a warning.

### `crew.txt`

```
id|name|role|callsign
```

### `scenario.txt`

Scheduled events that appear during the game. Flight tick values are shuffled at the start of each game.

```
tick|FLIGHT|callsign|type|airline|origin|destination|passengers|fuel|sector|runway|priority|pilot
tick|MISSING|flightname|lastsector|tickwindow|credibility_threshold
```

The pilot field can be `RANDOM` to pick a random pilot from the crew list.

### Other files

- `gamemenu.txt`, `about.txt`: optional text displayed by the game. Built-in text is used if they are missing.
- `leaderboard.txt`: created automatically after each game. Entries are ranked by result, then credibility, then ticks survived.

## Notes

- Callsigns are converted to upper case before lookup.
- The BST and AVL tree are the same class with balancing switched on or off. Option 22 inserts 15 sorted callsigns into both to show the height difference.
- Runway 27 is intentionally not part of the default airspace; DFS option 18 uses it to demonstrate an unreachable-node check.
