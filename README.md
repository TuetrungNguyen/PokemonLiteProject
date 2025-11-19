# Pokemon Lite Project

A text-based Pokemon-style game implemented in C++ using data structures including Hash Tables (closed addressing) and Max Heaps (priority queues).

## DIRECTIONS

While the program follows the basics of a normal Pokemon game, there have been some changes for the gameplay (besides the noticeable differences and no actual character models).

## Compilation and Running

To compile the game:
```bash
g++ -std=c++17 -Wall -Wextra -o pokemon_game main.cpp
```

To run the game:
```bash
./pokemon_game
```
(On Windows: `.\pokemon_game.exe`)

## Important Notes

The bullet points below are to help you move along in the program and get it running:

- Some functions require the use of .txt files (`display.txt` and `wildforest.txt`), so make sure these files are in the same directory as the executable.
- **Use CAPSLOCK** - All of the decisions made by the user are case sensitive, with the default of all options in uppercase. For example if the program asks for "YES" or "NO", it will not accept "yes" or "no".
- **Text Display**: The game features a character-by-character text animation system. ASCII art displays instantly, while dialogue text appears at 6ms per character and borders at 3ms per character, giving you time to read the output.
- Not all edge cases and/or functions have been ironed out yet. There may be times where you do need to restart the program.

## Features

- **ASCII Art**: All Pokemon have ASCII art representations (max 10 lines) that display above their names during battles and in menus.
- **Slow Text Output**: Text appears character-by-character for better readability.
- **Data Structures**: 
  - Hash Table (closed addressing with linear probing) for storing Pokemon in the Box
  - Max Heap (priority queue) for managing Potions and Pokeballs in inventory
  - Binary Tree implementation for the heap structure

## Combat System

The combat system follows the style of a normal Pokemon game. Every pokemon has their own health points, defense points, type, etc.

- The faster Pokemon will go first. If they eliminate the enemy before the enemy moves, the enemy does not attack at all.
- **Type Effectiveness**: There are only three types (Fire, Grass, Water) that act in a rock-paper-scissors manner:
  - Attacking against the same type does a normal amount of damage
  - Attacking against the type your Pokemon is super effective against does extra damage (2x)
  - Attacking against the type your Pokemon is weak against does less damage (0.5x)
- Both you and the enemy ONLY attack when you select the attack option. This means you are free to run, change Pokemon, heal up, etc without any repercussions.
- Unless if it's a special opponent like a gym boss, enemies will have random stats. However, they are tailored to be around the level of the pokemon at position 0 in your team.

## Catching and Healing Pokemon In Battle

In this game, you heal with Potions, and catch wild Pokemon with PokeBalls. There are varying levels of Potions and PokeBalls that are either stronger or weaker than the rest. However, they both follow a priority queue system. This means that when you want to heal a Pokemon, it will use the highest level potion in your inventory. And when you want to catch a Pokemon, it will use up the PokeBall that gives you the highest chance to catch the Pokemon.

- Through your inventory, you can view and sort these items. However, that will not change the position of the element in the priority queue.
- **Potions** - High numbers go first (Max Heap)
- **Pokeballs** - Lower numbers go first (Min Heap)

*WARNING - HeapSort for this messes up the array. DO NOT TRY TO SORT.

## Gym Leaders and Bosses

Defeat these people to complete the game. 3 Gym leaders in total, and 1 Final Champion to complete the game.

## PokeBox System

Pokemon that you either want to remove from your team or that you don't have enough space for gets stored in the PokeBox system.

- **VIEW Option** - View the Pokemon that are in the Box
- **TAKE OUT OF BOX** - Take a Pokemon out of the box and into your team.
- **INSERT TO BOX** - Put a Pokemon from your team into the box

## Game Areas

The game features different areas to explore:
- **FOREST** - Encounter Grass-type Pokemon
- **DESERT** - Encounter Fire-type Pokemon  
- **BEACH** - Encounter Water-type Pokemon

## Starter Pokemon

At the beginning of the game, you can choose from three starter Pokemon:
- **CHARMANDER** (Fire type)
- **BULBASAUR** (Grass type)
- **SQUIRTLE** (Water type)

Each starter comes with preset stats and will be your first team member.

## Technical Implementation

- **Hash Table Closed Addressing**: Used for the Pokemon Box storage system with linear probing for collision resolution
- **Max Heap / Min Heap**: Used for priority queue management of items (Potions use Max Heap, Pokeballs use Min Heap)
- **Template Classes**: The data structures are implemented as templates for type flexibility
- **Recursive Functions**: Several heap operations use recursive implementations
