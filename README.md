# Pac-Man Game

<!--- ###################################################################### -->

## Description

This is a clone of popular 80-s arcade game "Pac-Man"

<!--- ###################################################################### -->

## Goal of the game

Try to collect all points in the labyrinth, avoiding four ghosts, that are chasing you.  Remember, you only have 3 lives per level.  
You can also collect bonus points, to increase your score and scare away the ghosts.

<!--- ###################################################################### -->

## Controls

- "W": turn up
- "A": turn left
- "S": turn down
- "D": turn right
- "C": revive yourself in case of death
- "P": pause
- "O": resume
- "E": exit game

<!--- ###################################################################### -->

## Examples

Ghosts exit box in the center of the map one by one:
![Ghosts exit box in the center of the map one by one](docs/Images/Screenshot1.png)

Ghosts are scared after bonus was picked up:
![Ghosts are scared after bonus was picked up](docs/Images/Screenshot2.png)

Victory screen:
![Victory screen](docs/Images/Screenshot3.png)

<!--- ###################################################################### -->

## Installation

Execute the following commands in your terminal:

```bash
git clone git@gitlab.akhcheck.ru:aleksei.boriskin/pacman-project_2024.git
cd PacMan-Project_2024
mkdir build
cd build
cmake ..
make
```

<!--- ###################################################################### -->

## Run

Now let's run the game. From build folder execute command:

```bash
../bin/PacMan
```

<!--- ###################################################################### -->

## Useful links

[UML diagram](https://gitlab.akhcheck.ru/aleksei.boriskin/pacman-project_2024/-/blob/checkpoint_2/docs/UML_for_pacman.png).


