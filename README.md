# Tuetrung Nguyen's Final Project



# DIRECTIONS

While the program follows the basics of a normal Pokemon game, there have been some changes for the gameplay (besides the noticable differences and no actual character models)

## Important Notes
The bullet points below are to help you move along in the program and get it running

 - Some functions require the use of .txt files, so you might need to change it to get the program to work and not crash.
 - Use CAPSLOCK - All of the decisions made by the user are case sensitive, with the default of all options in uppercase. For example if the program asks for "YES" or "NO", it will not accept "yes" or "no".
 - The text goes by very fast. There will be (a lot) times where you have inputted an option, and the terminal will go to the latest output immediately. That does not mean the text before that dissapeared, so just scroll up the see what you might have missed.
 - Not all edge cases and/or functions have been ironed out yet. There may be times where you do need to restart the program.
## Combat System

The combat system follows the style of a normal Pokemon game. Every pokemon has their own health points, defense points, type, etc.

 - The faster Pokemon will go first, if they eliminate the enemy before the enemy moves, the enemy does not attack at all.
 - Type Effectiveness: There are only three types (Fire, Grass, Water) that act in a rock-paper-scissors manner. Attacking against the same type does a normal amount of damage. Attacking against the type your Pokemon is super effective against does extra damage. And attacking against the type your Pokemon is weak against does less damage.
 - Both you and the enemy ONLY attack when you select the attack option. This means you are free to run, change Pokemon, heal up, etc without any reprecussions. 
 - Unless if it's a special opponent like a gym boss, enemies will have random stats. However, they are tailored to be around the level of the pokemon at position 0 in your team.



## Catching and Healing Pokemon In Battle

In this game, you heal with Potions, and catch wild Pokemon with PokeBalls. There are varying levels of Potions and PokeBalls that are either stronger or weaker than the rest. However, they both follow a priority queue system. This means that when you want to heal a Pokemon, it will use the highest level potion in your inventory. And when you want to catch a Pokemon, it will use up the PokeBall that gives you the highest chance to catch the Pokemon.

 - Through your inventory, you can view and sort these items. However, that will not change the position of the element in the priority queue.
 - Potions - High numbers go first
 - Pokeballs - Lower numbers go first

*WARNING - HeapSort for this messes up the array. DO NOT TRY TO SORT.

## Gym Leaders and Bosses

Defeat these people to complete the game. 3 Gym leaders in total, and 1 Final Champion to complete the game
## PokeBox System

Pokemon that you either want to remove from your team or that you don't have enough space for gets stord in the PokeBox system.

 - VIEW Option - View the Pokemon that are in the Box
 - TAKE OUT OF BOX - Take a Pokemon out of the box and into your team.
 - INSERT TO BOX - Put a Pokemon from your team into the box
