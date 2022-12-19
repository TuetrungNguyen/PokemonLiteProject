
#ifndef HASHTABLECLOSED_HPP_
#define HASHTABLECLOSED_HPP_

#include <string>
#include "Dictionary.hpp"
//#include "generalfunctions.hpp"


/*
 * The HashTable class is used to store all of the Pokemon information. Each Record struct
 * holds information for 1 Pokemon, while an array stores more. Uses the Dictionary ADT.
 * Also holds functions that are able to modify the Record variables for combat.
 *
 *
 * */


template <typename Key, typename Val>
class HashTableClosed : public Dictionary<Key, Val>{
protected:

	//Record stuct that holds the Pokemon information
	struct Record {
		Key k;			//NICKNAME
		Val v;			//NAME
		Key type;		//TYPE OF THE POKEMON

		//Self explanatory
		int currHealth;
		int maxHealth;
		int atk;
		int defense;
		int speed;
		int level;
//		Key types[3] = {"FIRE", "WATER", "GRASS"};	 //Check if I actually need this

		//Record constructor, mainly used for the starter Pokemon
		//Starter Pokemon will start out with those presets below
		Record() : k(Key()), v(Val()), type(Key()) {
			currHealth = 50;
			maxHealth = 50;
			atk = 20;
			defense = 10;
			speed = 10;
			level = 50;
		}

		//Another Record constructor
		Record(Key x, Val y, Key a, int b, int c, int d, int e,
				int f, int h) : k(x), v(y),
		type(a), currHealth(b), maxHealth(c), atk(d),
		defense(e), speed(f), level(h) {}
	};

	int M;					//Size of the BOX
	int teamSize;			//Current Team Size
	int teamMaxSize;		//Max Team Size
	int money;				//Amount of money the user has
	bool alive;				//Keep track if the team is alive or not
	Key TOMBSTONE;			//If the Record element is not filled up in the location
	Key EMPTY_KEY;			//If the Record element is not filled up in the location
	Record * ht;			//The Poke Box, stores all of the Pokemon that were caught and not in the team
	Record * team;			//The main team, can be used in battle
	Record * boss;			//Holds the information for the gym bosses and the champion
	Record wildEnemy;		//Holds the Record information for a wild pokemon encounter



	Key types[3] = {"FIRE", "WATER", "GRASS"};//The three types for the Pokemon
											  //Each Pokemon can only have 1 type

	/*
	 * The Key arrays down below hold information to the wild pokemon the user is able to catch
	 * Organized by the type they have.
	 * */
	Key pokemonFire[10] = {"NINETALE", "CERULEGE", "TYPHLOSION",
	"TALONFLAME", "PONYTA", "HOUNDOOM", "TORKOAL", "ENTEI",
	"CHANDELURE", "RESHIRAM"};

	Key pokemonWater[10] = {"GRENINJA", "SILLVALLY", "GYARADOS",
	"PALKIA", "SHARPEDO", "MILOTIC", "LAPRAS", "QUAXLY",
	"VAPOREON", "SLOWPOKE"};

	Key pokemonGrass[10] = {"TROPIUS", "TREVENANT", "VIRIZION",
	"DECIDUEYE", "KARTANA", "CACNEA", "AMONGUSS", "LOTAD",
	"SHIFTRY", "GOGOAT"};

	Key entireList[30] = {"NINETALE", "CERULEGE", "TYPHLOSION",
			"TALONFLAME", "PONYTA", "HOUNDOOM", "TORKOAL", "ENTEI",
			"CHANDELURE", "RESHIRAM", "GRENINJA", "SILLVALLY", "GYARADOS",
			"PALKIA", "SHARPEDO", "MILOTIC", "LAPRAS", "QUAXLY",
			"VAPOREON", "SLOWPOKE", "TROPIUS", "TREVENANT", "VIRIZION",
			"DECIDUEYE", "KARTANA", "CACNEA", "AMONGUSS", "LOTAD",
			"SHIFTRY", "GOGOAT"};

private:
    // hash function used for the Box
    // folding method (assumes that Key = string)
    int hash(const Key&) const;

    //Hashing specifically for the team Record
    int teamHash(const Key&) const;

    //Probes the next available spot in the record
    int linearProbe(const Key&, int) const;

public:

    //constructor
    HashTableClosed(const Key&, const Key&, int = 100); 	//CC

    //Destructor
    virtual ~HashTableClosed();								//CC

    //Clear the Box keys
    virtual void clear() override;							//CC

    //Used to find an element inside of the Box
    virtual Val find(const Key&) const override;

    //inserting an element into the Box
    virtual void insert(const Key& k, const Val& v) override;

    //removing a value from the box if it can find it.
    virtual void remove(const Key&) override;				//CC

    //return the size of the Box
    virtual int size() const override;						//CC

    //Print entire team information
    virtual void printAll();

    //get the current team size
    int getTSize() const;

    //Function for catching the wild pokemon
    void catchPokemon(const Key&);

    //For inserting the starter into the team
    void starterinsertTeam(const Key&, const Val&, const Key&);

    //insert the information of the wild enemy into the team
    void insertTeam();

    //print the stats of the enemy wild team
    void printEnemyTeam();

    //print the battle layout of a wild battle
    void printWildBattle(int);

    //Print the team information when in battle
    void battleTeamPrint();

    void catchPokemon();

    //Create the wild enemy to fight with
    void createWildEnemy(Key);

    //Check to see if the pokemon in battle is still alive or not
    int battleCheck(int);

    //function used when attack the wild pokemon
    void fightWild(int);

    //Function to see if the wild enemy is still alive or not
    bool checkWildEnemy();

    //Function to change the stats of the team
    void levelUpTeam();

    //Return the amount of money the user has
    int getMoney();

    //Function used to decrease or increase the amount of money the user has
    void moneyExchange(int, bool);

    //heal the entire team
    void healTeam();

    //Heal a specific pokemon inside of the team by a certain amount
    void potionHeal(int, int);

    //Print the information of the box
    void printBox();

    //Used to determine the position of an element inside of the team array
    int switchPokemonBattle(Key&);

    //Used to determine the position of an element inside the box
    int switchPokemonBox(Key&);

    //Function used to change the bool alive depending on whether or not the team is alive
    bool teamAlive();

    //Function to see whether or not the bool alive is true or false
    bool getAlive();

    //Function to temporarily store the information of the buffer element
    //Parameter - int - position of the element to be stored
    void tempReplace(int);

    //Function to insert the wildEnemy information inside the box
    void insertBox();

    //Function that reduces the current team size by 1
    void subtractTeamSize();

    //Function that inserts a member from the Box to the team array
    //Parameters:
    //		int - position of the Box element that you want to use
    //		Key - The Box element key that the user wants to insert into the box
    void replaceTeam(int, Key);

    //Used to find the position of a value the user wants to find inside the box
    int findBox(Key&);

    //Populates the boss pokemon team. Depending on the parameter number, the boss pokemon changes
    // as well
    void populateEnemy(int);

    //When fighting the gym leaders and the champion, use this function.
    //Displays the boss information and your information
    void printBoss1Fight(int, int);

    //When the user and the boss are attacking each other, use this function to determine
    //who goes first and the damage output
    void fightBoss(int, int);

    //Checks the health of the current boss Pokemon in the field
    //If the health is <= 0, return false so the system knows.
    bool nextBossCheck(int);

};

#include "HashTableClosed.tpp"

#endif /* HASHTABLECLOSED_HPP_ */
