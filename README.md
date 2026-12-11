# Prophecies
This is the game for two players 'Prophecies' designed by Andy Juell
## How to Play
Take turns marking empty cells with either a number or an 'X'.

Each number is a kind of prophecy: a prediction of how many numbers will eventually 
appear in that row or column.

The smallest usable number is 1, and the largest is the length of the row or column (whichever is larger).

An 'X' simply fills up a spot, ensuring no number appears there.

No number can appear twice in a given row or column.

If a cell becomes impossible to fill, it is automatically marked with an 'X'.

Play until the board is full.

Whoever made the correct prophecy is awarded amount of points equal to a prophecy number.

Whoever scores more points is the winner. A tie counts as a second‐player win.

## How to Use
Start by running: prophecies [ size <2-9> <2-9> ] [ options ]

Use arrow keys or 'wasd' to move cursor.

## Options
- *--size* <2-9> <2-9> -- amount of rows and columns (6 X 6 by default)
- *--ai* -- play against AI
- *--inverse* -- special game mode where you need to predict an amount of X's instead of numbers
- *--creeper* -- replaces playing board with a creeper head
- *--rm-highlight* -- removes highlight of correct prophecies at the end of the game

## Installation

```bash
su -
apt-get install hesher
hasher-useradd username
apt-get install gear
```

Reboot your system.

```bash
hsh -v --initroot-only
gear -v --hasher -- hsh --lazy-cleanup --no-sisyphus-check
hsh -v --lazy-cleanup --no-sisyphus-check ~/hasher/repo/SRPMS.hasher/prophecies-0.0.1-alt1.src.rpm
su -
apt-get install /home/username/hasher/repo/x86_64/RPMS.hasher/libprophecies-0.0.1-alt1.x86_64.rpm
apt-get install /home/username/hasher/repo/x86_64/RPMS.hasher/prophecies-0.0.1-alt1.x86_64.rpm

```
