#include <iostream>
#include <fstream>
#include <sstream>
#include <thread>
#include <chrono>
#include <string>
#include <cctype>
using namespace std;

// Forward declarations - functions defined in generalfunctions.tpp
// These will be available when main.cpp includes generalfunctions.hpp
void slowPrint(const string& text, int delayMs);
string getASCIIArt(const string& pokemonName);

/*
 * Asymptotic Analysis - O(n)
 *
 * */

template <typename Key, typename Val>
void HashTableClosed<Key, Val>::battleTeamPrint(){
	//Prints the team information in a condensed manner.
	//Only outputs the name, level, and position in the array
	slowPrint("TEAM: \n", 6);
	slowPrint("-----------TEAM LIST-----------\n", 3);
	for(int i = 0; i < teamMaxSize; i++){
		if(team[i].k != EMPTY_KEY and team[i].k != TOMBSTONE){
			slowPrint(getASCIIArt(team[i].v) + "\n", 0);
			slowPrint("Position: " + to_string(i) + " | Nickname: " + team[i].k + " - Level: " + to_string(team[i].level) + "\n", 6);
		}
	}
	slowPrint("-------------------------------\n", 3);
}


/*
 * Asymptotic Analysis - O(n)
 *
 * */


template <typename Key, typename Val>
void HashTableClosed<Key, Val>::printAll(){
	slowPrint("printing out: \n\n", 6);

	//for loop to print all of the information of the team, as long as they are not empty
	for(int i = 0; i < teamMaxSize; i++){
		if(team[i].k != EMPTY_KEY and team[i].k != TOMBSTONE){
			slowPrint(getASCIIArt(team[i].v) + "\n\n", 0);
			slowPrint("Nickname: " + team[i].k + "\n", 6);
			slowPrint("Name: " + team[i].v + "\n", 6);
			slowPrint("type: " + team[i].type + "\n", 6);
			slowPrint("currHealth: " + to_string(team[i].currHealth) + "\n", 6);
			slowPrint("maxHealth: " + to_string(team[i].maxHealth) + "\n", 6);
			slowPrint("attack: " + to_string(team[i].atk) + "\n", 6);
			slowPrint("defense: " + to_string(team[i].defense) + "\n", 6);
			slowPrint("speed: " + to_string(team[i].speed) + "\n", 6);
			slowPrint("level: " + to_string(team[i].level) + "\n", 6);
			slowPrint("\n\n", 6);
		}
	}

}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 *
 * Asymptotic Analysis Case 2 - O(n)
 * */


template <typename Key, typename Val>
void HashTableClosed<Key, Val>::printBox(){
	slowPrint("BOX: \n", 6);

	//Case 1
	//If there are no elements, tell the user
	if(size() == 0){
		slowPrint("Nothing in the box!\n", 6);
	}

	//Case 2
	else{
		//Otherwise, loop through the box to find any elements that are not EMPTY or TOMBSTONE
		// and output them
		slowPrint("-----------BOX LIST-----------\n", 3);
		for(int i = 0; i < M; i++){
			if(ht[i].k != EMPTY_KEY and ht[i].k != TOMBSTONE){
				slowPrint(getASCIIArt(ht[i].v) + "\n", 0);
				slowPrint("Position: " + to_string(i) + " | Nickname: " + ht[i].k + " - Level: " + to_string(ht[i].level) + "\n", 6);
			}
		}
		slowPrint("-------------------------------\n", 3);
	}

}

/*
 * Asymptotic Analysis - O(n)
 *
 * */

//Parameters
// Key e - holds the EMPTY KEY
// Key t - holds the TOMBSTONE
// int s - size of the Box, and the max size of the box
template <typename Key, typename Val>
HashTableClosed<Key, Val>::HashTableClosed(const Key& e, const Key& t, int s){
	//initializing the values for the variables below
	ht = new Record[s];
	boss = new Record[6];
	alive = true;
	teamMaxSize = 6;
	team = new Record[teamMaxSize];
	money = 2000;
	teamSize = 0;
	EMPTY_KEY = e;
	TOMBSTONE = t;
	M = s;
	//Set the initial keys and values of every element to be EMPTY
	for(int i = 0; i < M; i++){
		ht[i].k = EMPTY_KEY;
		ht[i].v = EMPTY_KEY;
	}
	for(int i = 0; i < teamMaxSize; i++){
		team[i].k = EMPTY_KEY;
		team[i].v = EMPTY_KEY;
	}

	for(int i = 0; i < 6; i++){
		boss[i].k = EMPTY_KEY;
		boss[i].v = EMPTY_KEY;
	}

	wildEnemy.k = EMPTY_KEY;
	wildEnemy.v = EMPTY_KEY;
}


/*
 * Asymptotic Analysis - O(1)
 *
 * */


template <typename Key, typename Val>
HashTableClosed<Key, Val>::~HashTableClosed() {
	//Deletes the dynamic arrays
	delete[] ht;
	delete[] team;
	delete[] boss;
//	delete[] pokedex;
}

/*
 * Asymptotic Analysis - O(n)
 *
 * */


template <typename Key, typename Val>
void HashTableClosed<Key, Val>::clear() {
	//For loop to go to each element and set their key = EMPTY
	for(int i = 0; i < M; i++){
		ht[i].k = EMPTY_KEY;
	}
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * Asymptotic Analysis Case 2 - O(n)
 *
 * */

//Parameter - Key - The value user is trying to find
template <typename Key, typename Val>
Val HashTableClosed<Key, Val>::find(const Key& target) const {
	int find = hash(target);				//hash the target
	//Case 1
	if(ht[find].k == target){				//if the first option is equal to target
		return ht[find].v;				//return value
	}

	//Case 2
	for(int i = 1; i < M; i++){			//use for loop to go through array
		int temp = (find + linearProbe(target, i)) % M;//set f equal to new value with the linear probe
		if(ht[temp].k == EMPTY_KEY){
			throw string("Ended find early");
		}
		else if(ht[temp].k == target){			//check to see if the target is there
			return ht[temp].v;			//return if so
		}
	}
	//otherwise throw this string
	throw string("ERROR COULD NOT FIND");

}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * Asymptotic Analysis Case 2 - O(n)
 *
 * */

//Parameter - Key - The information that the user is looking for. May or may not be inside the box
template <typename Key, typename Val>
int HashTableClosed<Key, Val>::findBox(Key& target){
	int find = hash(target);				//hash the target
	if(ht[find].k == target){				//if the first option is equal to target
		return find;				//return value
	}

	//otherwise
	for(int i = 1; i < M; i++){			//use for loop to go through array
		int temp = (find + linearProbe(target, i)) % M;//set f equal to new value with the linear probe
		if(ht[temp].k == EMPTY_KEY){
			return -5;
		}
		else if(ht[temp].k == target){			//check to see if the target is there
			return temp;			//return if so
		}
	}
	//otherwise throw this string
	return -5;
}


/*
 *Asymptotic Analysis Case - O(n)
 * */

//Parameter - Key - The value needed to be hashed
template <typename Key, typename Val>
int HashTableClosed<Key, Val>::teamHash(const Key& k) const {
    // how long should each fold be
    // changing this means you should also change the reinterpeted data type
    const int FOLD_LEN = 4;

    // if the fold length is 4, then must treat the string as unsigned numbers
    unsigned* ikey = (unsigned*) k.c_str();

    // calculate how many folds there are
    int ilen = k.length() / FOLD_LEN;

    // accumulator
    unsigned sum = 0;

    // for each fold, now treated as a number, add it to the running total
    for (int i = 0; i < ilen; i++) {
        sum += ikey[i];
    }

    // calculate how many leftover characters there are
    int extra = k.length() - ilen * FOLD_LEN;

    // create a temporary array that will hold those extra characters
    char temp[FOLD_LEN];

    // clear out that array with a 0 value
    ikey    = (unsigned*) temp;
    ikey[0] = 0;

    // copy the extra characters over
    for (int i = 0; i < extra; i++) {
        temp[i] = k[ilen * FOLD_LEN + i];
    }

    // add these final characters as a number to the running total
    sum += ikey[0];

    // calculate the slot position
    int slot = sum % teamMaxSize;

    // display the hashing information
    cout << k << "\thashes to slot " << slot << endl;

    // return the valid slot position
    return slot;
}



/*
 *Asymptotic Analysis Case - O(n)
 * */
//Parameter - Key - The value needed to be hashed
template <typename Key, typename Val>
int HashTableClosed<Key, Val>::hash(const Key& k) const {
    // how long should each fold be
    // changing this means you should also change the reinterpeted data type
    const int FOLD_LEN = 4;

    // if the fold length is 4, then must treat the string as unsigned numbers
    unsigned* ikey = (unsigned*) k.c_str();

    // calculate how many folds there are
    int ilen = k.length() / FOLD_LEN;

    // accumulator
    unsigned sum = 0;

    // for each fold, now treated as a number, add it to the running total
    for (int i = 0; i < ilen; i++) {
        sum += ikey[i];
    }

    // calculate how many leftover characters there are
    int extra = k.length() - ilen * FOLD_LEN;

    // create a temporary array that will hold those extra characters
    char temp[FOLD_LEN];

    // clear out that array with a 0 value
    ikey    = (unsigned*) temp;
    ikey[0] = 0;

    // copy the extra characters over
    for (int i = 0; i < extra; i++) {
        temp[i] = k[ilen * FOLD_LEN + i];
    }

    // add these final characters as a number to the running total
    sum += ikey[0];

    // calculate the slot position
    int slot = sum % M;

    // display the hashing information
    cout << k << "\thashes to slot " << slot << endl;

    // return the valid slot position
    return slot;
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */
//Parameters
// Key - the target element in question
// int - integer to be passed through and calculated
template <typename Key, typename Val>
int HashTableClosed<Key,Val>::linearProbe(const Key& /* k */, int i) const{
	//return the i argument
	return i;
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 * */

//Parameters:
// Key k - nickname
// Key v - name
// Key type - the pokemon type
template <typename Key, typename Val>
void HashTableClosed<Key, Val>::starterinsertTeam(const Key& k, const Val& v, const Key& type){
	//Inserts the name of the starter and the type, increases the team size by one.
	//Starter has pre set moves already.
	team[0].k = k;
	team[0].v = v;
	team[0].type = type;
	teamSize++;
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * Asymptotic Analysis Case 2 - O(1)
 *
 * Asymptotic Analysis Case 3 - O(n)
 * */
//
template <typename Key, typename Val>
void HashTableClosed<Key, Val>::insertTeam(){
	//Case 1
	if(teamSize == teamMaxSize){
		cout << "Team is full, cannot put into team" << endl;

	}
	else{
		Key k = wildEnemy.k;

		int find = teamHash(k);	//hash the key
		cout << "find: " << find << endl;

		//Case 2
		if(team[find].k == EMPTY_KEY or team[find].k == TOMBSTONE){	//if the slot is available, insert
			team[find].k = wildEnemy.k;
			team[find].v = wildEnemy.v;
			team[find].type = wildEnemy.type;
			team[find].currHealth = wildEnemy.currHealth;
			team[find].maxHealth = wildEnemy.maxHealth;
			team[find].atk = wildEnemy.atk;
			team[find].defense = wildEnemy.defense;
			team[find].speed = wildEnemy.speed;
			team[find].level = wildEnemy.level;
			teamSize++;
		}

		//otherwise
		else{
			bool flag = false;							//create a flag = false

			//Case 3
			for(int count = 1; count <= teamMaxSize; count++){

				//reset find to initial value, or keep the changes?
				int temp = (find + linearProbe(k, count)) % teamMaxSize;		//set find equal to new value with the linear probe
				if(team[temp].k == TOMBSTONE or team[temp].k == EMPTY_KEY){	//if the slot is available, insert
					team[temp].k = wildEnemy.k;
					team[temp].v = wildEnemy.v;
					team[temp].type = wildEnemy.type;
					team[temp].currHealth = wildEnemy.currHealth;
					team[temp].maxHealth = wildEnemy.maxHealth;
					team[temp].atk = wildEnemy.atk;
					team[temp].defense = wildEnemy.defense;
					team[temp].speed = wildEnemy.speed;
					team[temp].level = wildEnemy.level;
					teamSize++;
					flag = true;		//set flag true
					break;
				}
			}

			//unable to find any spots
			if(flag == false){
				cout << "No space in the team, moving to the BOX" << endl;

			}

		}

	}

}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 *
 *Asymptotic Analysis Case 2 - O(n)
 * */


template <typename Key, typename Val>
void HashTableClosed<Key, Val>::replaceTeam(int position, Key target) {

	//Hashes the box element to to find a place inside the team to insert to
	int find = teamHash(target);	//hash the key
	cout << "find: " << find << endl;

	//Case 1
	//If there is an open spot immediately, insert there
	if(team[find].k == EMPTY_KEY or team[find].k == TOMBSTONE){	//if the slot is available, insert
		team[find].k = ht[position].k;
		team[find].v = ht[position].v;
		team[find].type = ht[position].type;
		team[find].currHealth = ht[position].maxHealth;  // Restore to full health when taking from box
		team[find].maxHealth = ht[position].maxHealth;
		team[find].atk = ht[position].atk;
		team[find].defense = ht[position].defense;
		team[find].speed = ht[position].speed;
		team[find].level = ht[position].level;
		teamSize++;
	}
	else{
		//Otherwise, look for another place inside the team to insert to.
		//If there is none, do not insert.
		bool flag = false;							//create a flag = false
		//Case 2
		for(int count = 1; count <= teamMaxSize; count++){

			//reset find to initial value, or keep the changes?
			int temp = (find + linearProbe(target, count)) % teamMaxSize;		//set find equal to new value with the linear probe
			if(team[temp].k == TOMBSTONE or team[temp].k == EMPTY_KEY){	//if the slot is available, insert
				team[temp].k = ht[position].k;
				team[temp].v = ht[position].v;
				team[temp].type = ht[position].type;
				team[temp].currHealth = ht[position].maxHealth;  // Restore to full health when taking from box
				team[temp].maxHealth = ht[position].maxHealth;
				team[temp].atk = ht[position].atk;
				team[temp].defense = ht[position].defense;
				team[temp].speed = ht[position].speed;
				team[temp].level = ht[position].level;
				teamSize++;
				flag = true;		//set flag true
				break;
			}
		}

		//unable to find any spots
		if(flag == false){
			cout << "No space in the team, moving to the BOX" << endl;

		}

	}

}

/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * */

template <typename Key, typename Val>
void HashTableClosed<Key, Val>::tempReplace(int position) {
	//Stores the specific element inside of the wildEnemy record
	wildEnemy.k = team[position].k;
	wildEnemy.v = team[position].v;
	wildEnemy.type = team[position].type;
	wildEnemy.currHealth = team[position].currHealth;
	wildEnemy.maxHealth = team[position].maxHealth;
	wildEnemy.atk = team[position].atk;
	wildEnemy.defense = team[position].defense;
	wildEnemy.speed = team[position].speed;
	wildEnemy.level = team[position].level;

	//Set the key and value of the element position to be tombstones
	team[position].k = TOMBSTONE;
	team[position].v = TOMBSTONE;
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * Asymptotic Analysis Case 2 - O(1)
 *
 *Asymptotic Analysis Case 3 - O(n)
 * */

template <typename Key, typename Val>
void HashTableClosed<Key, Val>::insertBox() {
	//Case 1
	//If there is no more space, throw string
	if(size() == M - 1){
		throw string("Cannot insert another element, full");
	}

	//Hash the wildEnemy key to find a spot inside the box
	int find = hash(wildEnemy.k);	//hash the key
	cout << "find: " << find << endl;

	//Case 2
	//If the spot is free, insert information
	if(ht[find].k == EMPTY_KEY or ht[find].k == TOMBSTONE){	//if the slot is available, insert
		ht[find].k = wildEnemy.k;
		ht[find].v = wildEnemy.v;
		ht[find].type = wildEnemy.type;
		ht[find].currHealth = wildEnemy.currHealth;
		ht[find].maxHealth = wildEnemy.maxHealth;
		ht[find].atk = wildEnemy.atk;
		ht[find].defense = wildEnemy.defense;
		ht[find].speed = wildEnemy.speed;
		ht[find].level = wildEnemy.level;
	}

	//otherwise, keep looking for a free spot until it either finds a spot, or discovers there are none left
	else{
		bool flag = false;							//create a flag = false
		//Case 3
		for(int count = 1; count <= M; count++){

			//reset find to initial value, or keep the changes?
			int temp = (find + linearProbe(wildEnemy.k, count)) % M;		//set find equal to new value with the linear probe
			if(ht[temp].k == TOMBSTONE or ht[temp].k == EMPTY_KEY){	//if the slot is available, insert
				ht[temp].k = wildEnemy.k;
				ht[temp].v = wildEnemy.v;
				ht[temp].type = wildEnemy.type;
				ht[temp].currHealth = wildEnemy.currHealth;
				ht[temp].maxHealth = wildEnemy.maxHealth;
				ht[temp].atk = wildEnemy.atk;
				ht[temp].defense = wildEnemy.defense;
				ht[temp].speed = wildEnemy.speed;
				ht[temp].level = wildEnemy.level;
				flag = true;		//set flag true
				break;
			}
		}

		//unable to find any spots
		if(flag == false){
			throw string("UNABLE TO INSERT KEY");
		}

	}


}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 *Asymptotic Analysis Case 2 - O(1)
 *
 *Asymptotic Analysis Case 3 - O(n)
 * */



template <typename Key, typename Val>
void HashTableClosed<Key, Val>::insert(const Key& k, const Val& v) {

	//Case 1
	if(size() == M - 1){
		throw string("Cannot insert another element, full");
	}

	int find = hash(k);	//hash the key
	cout << "find: " << find << endl;

	//Case 2
	if(ht[find].k == EMPTY_KEY or ht[find].k == TOMBSTONE){	//if the slot is available, insert
		ht[find].k = k;
		ht[find].v = v;
	}

	//otherwise
	else{
		bool flag = false;							//create a flag = false

		//Case 3
		for(int count = 1; count <= M; count++){

			//reset find to initial value, or keep the changes?
			int temp = (find + linearProbe(k, count)) % M;		//set find equal to new value with the linear probe
			if(ht[temp].k == TOMBSTONE or ht[temp].k == EMPTY_KEY){	//if the slot is available, insert
				ht[temp].k = k;
				ht[temp].v = v;
				flag = true;		//set flag true
				break;
			}
		}

		//unable to find any spots
		if(flag == false){
			throw string("UNABLE TO INSERT KEY");
		}

	}

}

/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 *
 *Asymptotic Analysis Case 2 - O(n)
 * */


template <typename Key, typename Val>
void HashTableClosed<Key, Val>::remove(const Key& k) {
	int find = hash(k);							//hash the key

	//Case 1
	if(ht[find].k == k){							//check the first position of the array
		ht[find].k = TOMBSTONE;					//set it to TOMBSTONE if good
	}

	//otherwise
	bool flag = false;							//set flag to false
	//Case 2
	for(int i = 0; i < M; i++){					//for loop through the array
		int temp = (find + linearProbe(k, i)) % M;		//using the linear probe, change f value.
		if(ht[temp].k == EMPTY_KEY){
			throw string("Ended early, cannot remove");
		}
		else if(ht[temp].k == k){						//if statement to check
			ht[temp].k = TOMBSTONE;
			flag = true;						//set flag to true
			break;								//get out of the loop
		}
	}

	if(flag == false){									//throw if flag is not true
		throw string("UNABLE NOT FIND KEY TO REMOVE");
	}

}


/*
 * Asymptotic Analysis Case 1 - O(n)
 *
 * */


template <typename Key, typename Val>
int HashTableClosed<Key, Val>::size() const {
	int count = 0;												//counter that records the length of the array
	for(int i = 0; i < M; i++){									//for loop to go through the array
		if(ht[i].k != TOMBSTONE and ht[i].k != EMPTY_KEY){		//check if the key is not a tombstone or empty_key
			count++;											//increment if true
		}
	}
	return count;												//return the value
}


template <typename Key, typename Val>
int HashTableClosed<Key, Val>::getTSize() const {
	//return the current team size
	return teamSize;//return the value
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * */

template <typename Key, typename Val>
void HashTableClosed<Key, Val>::printEnemyTeam(){

	//prints the enemy stats
	slowPrint("Enemy Team: \n", 6);
	slowPrint(getASCIIArt(wildEnemy.v) + "\n\n", 0);
	slowPrint("MEMBER: " + wildEnemy.k + "\n", 6);
	slowPrint("Value: " + wildEnemy.v + "\n", 6);
	slowPrint("type: " + wildEnemy.type + "\n", 6);
	slowPrint("currHealth: " + to_string(wildEnemy.currHealth) + "\n", 6);
	slowPrint("maxHealth: " + to_string(wildEnemy.maxHealth) + "\n", 6);
	slowPrint("attack: " + to_string(wildEnemy.atk) + "\n", 6);
	slowPrint("defense: " + to_string(wildEnemy.defense) + "\n", 6);
	slowPrint("speed: " + to_string(wildEnemy.speed) + "\n", 6);
	slowPrint("level: " + to_string(wildEnemy.level) + "\n", 6);

}

/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * */

//parameter - Key - the type that the wild pokemon will be
template <typename Key, typename Val>
void HashTableClosed<Key, Val>::createWildEnemy(Key type){
	srand(time(0));
	int randomName = rand() % 10;	//to get a random name from the list

	//Gives the enemy random stats that are tailored to be similar to the user's.
	wildEnemy.type = type;
	wildEnemy.level = (team[0].level - 2) + rand() % ((team[0].level + 2) - (team[0].level - 2) + 1);
	wildEnemy.maxHealth = (team[0].maxHealth - 10)+ rand() % ((team[0].maxHealth + 10) - (team[0].maxHealth - 10) + 1);
	wildEnemy.currHealth = wildEnemy.maxHealth;
	wildEnemy.atk = (team[0].atk - 10)+ rand() % ((team[0].atk + 10) - (team[0].atk - 10) + 1);
	wildEnemy.defense = (team[0].defense - 5)+ rand() % ((team[0].defense + 5) - (team[0].defense - 5) + 1);
	wildEnemy.speed = (team[0].speed - 3)+ rand() % ((team[0].speed + 3) - (team[0].speed - 3) + 1);

	//Depending on the type of the pokemon, change the name selection
	if(type == "FIRE"){
		wildEnemy.v = pokemonFire[randomName];
		wildEnemy.k = pokemonFire[randomName];
	}
	else if(type == "WATER"){
		wildEnemy.v = pokemonWater[randomName];
		wildEnemy.k = pokemonWater[randomName];
	}
	else{
		wildEnemy.v = pokemonGrass[randomName];
		wildEnemy.k = pokemonGrass[randomName];
	}
}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * */

//parameter - int - position of the pokemon in the team array
template <typename Key, typename Val>
void HashTableClosed<Key, Val>::printWildBattle(int position){

	//print the stats of the wild enemy and the user in battle

	slowPrint("------------------IN ARENA------------------\n", 3);
	
	// Wild Enemy with ASCII art above name
	string enemyArt = getASCIIArt(wildEnemy.v);
	slowPrint(enemyArt + "\n", 0);
	slowPrint(wildEnemy.k + "\n", 6);
	slowPrint("TYPE: " + wildEnemy.type + "\n", 6);
	slowPrint("HEALTH: " + to_string(wildEnemy.currHealth) + "/" + to_string(wildEnemy.maxHealth) + "\n", 6);
	slowPrint("\n\n", 6);
	
	// Your Pokemon with ASCII art above name
	string playerArt = getASCIIArt(team[position].v);
	slowPrint(playerArt + "\n", 0);
	slowPrint(team[position].k + "\n", 6);
	slowPrint("TYPE: " + team[position].type + "\n", 6);
	slowPrint("HEALTH: " + to_string(team[position].currHealth) + "/" + to_string(team[position].maxHealth) + "\n", 6);
	slowPrint("--------------------------------------------\n", 3);
	slowPrint("\n", 6);

}

/*
 * Asymptotic Analysis Cases - O(1)
 *
 * */

//parameters - int - position of the pokemon in the team array
template <typename Key, typename Val>
int HashTableClosed<Key, Val>::battleCheck(int position){

	//if still alive, return position
	if(team[position].currHealth > 0){
		return position;
	}

	//if not alive
	else if(team[position].currHealth <= 0){
		// if the other members in the team are alive, return 10
		if(teamAlive() == true){
			return 10;
		}

		//if everyone is dead, return 7
		else{
			return 7;
		}
	}
	
	// Default case (should never reach here, but satisfies compiler)
	return 7;
}


/*
 * Asymptotic Analysis Case 1 - O(n)
 *
 * */


template <typename Key, typename Val>
bool HashTableClosed<Key, Val>::teamAlive(){
	//Check to see if there is a member in the team still alive
	//If they are alive, set alive to true and return.
	//Otherwise do the opposite
	for(int i = 0; i < teamMaxSize; i++){
		if(team[i].k != EMPTY_KEY and team[i].k != TOMBSTONE){
			if(team[i].currHealth > 0){
				alive = true;
				return true;
			}
		}
	}
	alive = false;
	return false;

}

/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * */

//If the health of the wild enemy is below or equal to zero, return false. Otherwise, return true
template <typename Key, typename Val>
bool HashTableClosed<Key, Val>::checkWildEnemy(){
	if(wildEnemy.currHealth <= 0){
		return false;
	}
	return true;
}



/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * */

template <typename Key, typename Val>
void HashTableClosed<Key, Val>::fightWild(int position){
	/*
	 * The 2 Outer if and else if statements are used to determine which Pokemon attacks first
	 * The inner if statements are used to determine the damage output.
	 * Should the user and the enemy survive the initial counter, repeat the process.
	 * Each call of this function accounts for 1 full turn
	 * */
	//Enemy goes first
	if(wildEnemy.speed >= team[position].speed){
		slowPrint("enemy went first\n", 6);

		//Check to see damage calculation
		if(wildEnemy.type == "GRASS"){
			if(team[position].type == "GRASS"){
				team[position].currHealth -= (wildEnemy.atk - team[position].defense);
			}
			else if(team[position].type == "FIRE"){
				team[position].currHealth -= (wildEnemy.atk - team[position].defense)/2;
			}
			else{
				team[position].currHealth -= (wildEnemy.atk - team[position].defense) * 2;
			}
		}

		else if(wildEnemy.type == "WATER"){
			if(team[position].type == "WATER"){
				team[position].currHealth -= (wildEnemy.atk - team[position].defense);
			}
			else if(team[position].type == "GRASS"){
				team[position].currHealth -= (wildEnemy.atk - team[position].defense)/2;
			}
			else{
				team[position].currHealth -= (wildEnemy.atk - team[position].defense) * 2;
			}
		}

		else if(wildEnemy.type == "FIRE"){
			if(team[position].type == "FIRE"){
				team[position].currHealth -= (wildEnemy.atk - team[position].defense);
			}
			else if(team[position].type == "WATER"){
				team[position].currHealth -= (wildEnemy.atk - team[position].defense)/2;
			}
			else{
				team[position].currHealth -= (wildEnemy.atk - team[position].defense) * 2;
			}
		}


		//Counterattack from user if still alive
		if(team[position].currHealth > 0){
			slowPrint("counterattack!\n", 6);

			//Check to see damage calculation
			if(wildEnemy.type == "GRASS"){
				if(team[position].type == "GRASS"){
					wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense);
				}
				else if(team[position].type == "WATER"){
					wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense)/2;
				}
				else{
					wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense) * 2;
				}
			}

			else if(wildEnemy.type == "WATER"){
				if(team[position].type == "WATER"){
					wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense);
				}
				else if(team[position].type == "GRASS"){
					wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense) * 2;
				}
				else{
					wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense) / 2;
				}
			}

			else if(wildEnemy.type == "FIRE"){
				if(team[position].type == "FIRE"){
					wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense);
				}
				else if(team[position].type == "WATER"){
					wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense) * 2;
				}
				else{
					wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense) / 2;
				}
			}
		}
	}

	//User goes first, similar process to the code snippet above.
	else if(team[position].speed > wildEnemy.speed){
		slowPrint("you attacked first!\n", 6);
		if(wildEnemy.type == "GRASS"){
			if(team[position].type == "GRASS"){
				wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense);
			}
			else if(team[position].type == "WATER"){
				wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense)/2;
			}
			else{
				wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense) * 2;
			}
		}

		else if(wildEnemy.type == "WATER"){
			if(team[position].type == "WATER"){
				wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense);
			}
			else if(team[position].type == "GRASS"){
				wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense) * 2;
			}
			else{
				wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense) / 2;
			}
		}

		else if(wildEnemy.type == "FIRE"){
			if(team[position].type == "FIRE"){
				wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense);
			}
			else if(team[position].type == "WATER"){
				wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense) * 2;
			}
			else{
				wildEnemy.currHealth -= (team[position].atk - wildEnemy.defense) / 2;
			}
		}

		if(wildEnemy.currHealth > 0){
			slowPrint("enemy counterattack!\n", 6);
			if(wildEnemy.type == "GRASS"){
				if(team[position].type == "GRASS"){
					team[position].currHealth -= (wildEnemy.atk - team[position].defense);
				}
				else if(team[position].type == "FIRE"){
					team[position].currHealth -= (wildEnemy.atk - team[position].defense)/2;
				}
				else{
					team[position].currHealth -= (wildEnemy.atk - team[position].defense) * 2;
				}
			}

			else if(wildEnemy.type == "WATER"){
				if(team[position].type == "WATER"){
					team[position].currHealth -= (wildEnemy.atk - team[position].defense);
				}
				else if(team[position].type == "GRASS"){
					team[position].currHealth -= (wildEnemy.atk - team[position].defense)/2;
				}
				else{
					team[position].currHealth -= (wildEnemy.atk - team[position].defense) * 2;
				}
			}

			else if(wildEnemy.type == "FIRE"){
				if(team[position].type == "FIRE"){
					team[position].currHealth -= (wildEnemy.atk - team[position].defense);
				}
				else if(team[position].type == "WATER"){
					team[position].currHealth -= (wildEnemy.atk - team[position].defense)/2;
				}
				else{
					team[position].currHealth -= (wildEnemy.atk - team[position].defense) * 2;
				}
			}
		}
	}
}

/*
 * Asymptotic Analysis Case - O(n)
 *
 * */


template <typename Key, typename Val>
void HashTableClosed<Key, Val>::levelUpTeam(){
	for(int i = 0; i < teamMaxSize; i++){
		team[i].level += 1;
		team[i].maxHealth += 5;
		team[i].currHealth += 5;
		team[i].atk += 5;
		team[i].defense += 5;
		team[i].speed += 5;
		money += 100;
	}
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * */


template <typename Key, typename Val>
int HashTableClosed<Key, Val>::getMoney(){
	//Returns the money integer
	return money;
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * */

//Parameters
//int - The amount of money that will be taken or given from the user
//bool - determines whether or not the user gets more money or loses it
template <typename Key, typename Val>
void HashTableClosed<Key, Val>::moneyExchange(int amount, bool check){

	//gets money if bool is true
	if(check == true){
		money += amount;
	}
	//loses money if false
	else{
		money -= amount;
	}
}

/*
 * Asymptotic Analysis Case 2 - O(n)
 *
 * */


template <typename Key, typename Val>
void HashTableClosed<Key, Val>::healTeam(){
	//Set the alive bool to be true, and heal the entire team
	alive = true;

	for(int i = 0; i < teamMaxSize; i++){
		if(team[i].k == EMPTY_KEY or team[i].k == TOMBSTONE){
			slowPrint("Member " + to_string(i) + " is not here\n", 6);
		}
		else{
			team[i].currHealth = team[i].maxHealth;
		}
	}
}

/*
 * Asymptotic Analysis Case 1 - O(n)
 *
 * */


template <typename Key, typename Val>
void HashTableClosed<Key, Val>::catchPokemon(){
	//Check to see if the user wants to name the pokemon
	//If they do, ask for a name
	slowPrint("Would you like to give your partner a nickname? YES or NO\n", 6);
	slowPrint("Option: ", 6);
	string option;
	getline(cin, option);
	while(option != "YES" and option != "NO"){
		slowPrint("That's not an option, dumbass. try again: \n", 6);
		getline(cin, option);
	}
	if(option == "YES"){
		slowPrint("What would you like to name it? \n", 6);
		string temp;
		getline(cin, temp);
		wildEnemy.k = temp;

	}
	else{
		slowPrint("You decided to not give your BOKIMON a unique name\n", 6);
	}

	//if theres not enough space, put it inside the box
	if(teamSize == teamMaxSize){
		slowPrint("Cannot insert inside team, sending to box\n", 6);
		insertBox();
	}

	//if there is space, put it inside the team
	else{
		slowPrint("inserting into team\n", 6);
		insertTeam();
	}


}

/*
 * Asymptotic Analysis Cases - O(1)
 *
 * */
//Parameters:
//int position - position of the element/pokemon that is getting healed
//int amount - amount of health they are getting healed by
template <typename Key, typename Val>
void HashTableClosed<Key, Val>::potionHeal(int position, int amount){
	//If the amount added exceeds the max health, change the current health so it does not go past
	if(team[position].currHealth + amount > team[position].maxHealth){
		team[position].currHealth = team[position].maxHealth;
	}

	//otherwise just add the amount
	else{
		team[position].currHealth += amount;
	}
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * Asymptotic Analysis Case 2 - O(n)
 *
 * */

template <typename Key, typename Val>
int HashTableClosed<Key, Val>::switchPokemonBattle(Key& name){
	//Hashes the name to see if it can find the element.
	//If it finds it immediately, return the position.
	//Otherwise, keep looping until it finds it, or if it cannot find it at all
	int find = teamHash(name);
	//case 1
	if(team[find].k == name){
		return find;
	}

	else{
		//case 2
		for(int i = 1; i < teamMaxSize; i++){			//use for loop to go through array
			int temp = (find + linearProbe(name, i)) % teamMaxSize;//set f equal to new value with the linear probe
			if(team[temp].k == name){			//check to see if the target is there

				if(team[temp].currHealth <= 0){
					return 15;
				}
				else{
					return temp;			//return if so
				}
			}
		}
		//otherwise throw this string
		return -5;
	}
}

/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * Asymptotic Analysis Case 2 - O(n)
 *
 * */


//Parameter - Key - Value the user is looking for
template <typename Key, typename Val>
int HashTableClosed<Key, Val>::switchPokemonBox(Key& name){
	//Hashes the name to see if it can find the element.
	//If it finds it immediately, return the position.
	//Otherwise, keep looping until it finds it, or if it cannot find it at all
	int find = teamHash(name);
	//Case 1
	if(team[find].k == name){
		return find;
	}

	else{
		//	Case 2
		for(int i = 1; i < teamMaxSize; i++){			//use for loop to go through array
			int temp = (find + linearProbe(name, i)) % teamMaxSize;//set f equal to new value with the linear probe
			if(team[temp].k == name){			//check to see if the target is there
				return temp;
			}
		}
		//otherwise throw this string
		return -5;
	}
}




/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * */

//If the alive bool is true, return true. Otherwise, return false
template <typename Key, typename Val>
bool HashTableClosed<Key, Val>::getAlive(){
	if(alive == true){
		return true;
	}
	return false;

}


/*
 * Asymptotic Analysis Case 1 - O(1)
 *
 * */

//Function that reduces the current team size by 1
template <typename Key, typename Val>
void HashTableClosed<Key, Val>::subtractTeamSize(){
	teamSize--;
}



/*
 * Asymptotic Analysis - O(n)
 * */

template <typename Key, typename Val>
void HashTableClosed<Key, Val>::populateEnemy(int number){

//Used to input the gym boss information depends on the parameter
//If else statements are used to determine what the information is depending on the number
if(number == 1){
	for(int i = 0; i < 3; i++){
		boss[i].type = "FIRE";
		boss[i].currHealth = 55;
		boss[i].maxHealth = 55;
		boss[i].speed = 15;
		boss[i].atk = 30;
		boss[i].defense = 20;
		boss[i].level = 10000;
	}


	boss[0].k = "CHARCADET";
	boss[0].v = "CHARCADET";
	boss[1].k = "VOLCANION";
	boss[1].v = "VOLCANION";
	boss[2].k = "CENTISKORCH";
	boss[2].v = "CENTISKORCH";
}

else if(number == 2){
	for(int i = 0; i < 3; i++){
		boss[i].type = "WATER";
		boss[i].currHealth = 100;
		boss[i].maxHealth = 100;
		boss[i].speed = 30;
		boss[i].atk = 60;
		boss[i].defense = 40;
		boss[i].level = 10000;
	}


	boss[0].k = "WISHIWASHI";
	boss[0].v = "WISHIWASHI";
	boss[1].k = "SAMUROTT";
	boss[1].v = "SAMUROTT";
	boss[2].k = "GOLIOSPEED";
	boss[2].v = "GOLIOSPEED";
}

else if(number == 3){
	for(int i = 0; i < 3; i++){
		boss[i].type = "GRASS";
		boss[i].currHealth = 150;
		boss[i].maxHealth = 150;
		boss[i].speed = 50;
		boss[i].atk = 80;
		boss[i].defense = 60;
		boss[i].level = 10000;
	}


	boss[0].k = "TAPU BULU";
	boss[0].v = "TAPU BULU";
	boss[1].k = "SERVINE";
	boss[1].v = "SERVINE";
	boss[2].k = "GOURGEIST";
	boss[2].v = "GOURGEST";
}

else if(number == 4){
	for(int i = 0; i < 6; i++){
		int x = 0 + rand() % (2 - 0 + 1);
		boss[i].k = "ARCEUS";
		boss[i].v = "ARCEUS";
		boss[i].type = types[x];
		boss[i].currHealth = 300;
		boss[i].maxHealth = 300;
		boss[i].speed = 100;
		boss[i].atk = 180;
		boss[i].defense = 100;
		boss[i].level = 10000;
	}

}


}


/*
 * Asymptotic Analysis - O(1)
 * */


template <typename Key, typename Val>
void HashTableClosed<Key, Val>::printBoss1Fight(int bossPos, int teamPos){

	//COUT statements output the boss's current pokemon information, as well
	// as the users

    slowPrint("------------------IN ARENA------------------\n", 3);
    
    // Boss Pokemon with ASCII art above name
    string bossArt = getASCIIArt(boss[bossPos].v);
    slowPrint(bossArt + "\n", 0);
    slowPrint(boss[bossPos].k + "\n", 6);
    slowPrint("TYPE: " + boss[bossPos].type + "\n", 6);
    slowPrint("HEALTH: " + to_string(boss[bossPos].currHealth) + "/" + to_string(boss[bossPos].maxHealth) + "\n", 6);
    slowPrint("\n\n", 6);
    
    // Your Pokemon with ASCII art above name
    string playerArt = getASCIIArt(team[teamPos].v);
    slowPrint(playerArt + "\n", 0);
    slowPrint(team[teamPos].k + "\n", 6);
    slowPrint("TYPE: " + team[teamPos].type + "\n", 6);
    slowPrint("HEALTH: " + to_string(team[teamPos].currHealth) + "/" + to_string(team[teamPos].maxHealth) + "\n", 6);
    slowPrint("--------------------------------------------\n", 3);
    slowPrint("\n", 6);
}

/*
 * Asymptotic Analysis - O(1)
 * */

//Parameter:
// int bossPoss - Array position of the boss pokemon
// int position - Array position of the user's pokemon
template <typename Key, typename Val>
void HashTableClosed<Key, Val>::fightBoss(int bossPos, int position){
	/*
	 * The 2 Outer if and else if statements are used to determine which Pokemon attacks first
	 * The inner if statements are used to determine the damage output.
	 * Should the user and the enemy survive the initial counter, repeat the process.
	 * Each call of this function accounts for 1 full turn
	 * */

	//Enemy is Faster, Goes first
	if(boss[bossPos].speed >= team[position].speed){
		slowPrint("enemy went first\n", 6);

		//Calculate the damage output based on the typings
		if(boss[bossPos].type == "GRASS"){
			if(team[position].type == "GRASS"){
				team[position].currHealth -= (boss[bossPos].atk - team[position].defense);
			}
			else if(team[position].type == "FIRE"){
				team[position].currHealth -= (boss[bossPos].atk - team[position].defense)/2;
			}
			else{
				team[position].currHealth -= (boss[bossPos].atk - team[position].defense) * 2;
			}
		}

		else if(boss[bossPos].type == "WATER"){
			if(team[position].type == "WATER"){
				team[position].currHealth -= (boss[bossPos].atk - team[position].defense);
			}
			else if(team[position].type == "GRASS"){
				team[position].currHealth -= (boss[bossPos].atk - team[position].defense)/2;
			}
			else{
				team[position].currHealth -= (boss[bossPos].atk - team[position].defense) * 2;
			}
		}

		else if(boss[bossPos].type == "FIRE"){
			if(team[position].type == "FIRE"){
				team[position].currHealth -= (boss[bossPos].atk - team[position].defense);
			}
			else if(team[position].type == "WATER"){
				team[position].currHealth -= (boss[bossPos].atk - team[position].defense)/2;
			}
			else{
				team[position].currHealth -= (boss[bossPos].atk - team[position].defense) * 2;
			}
		}

		//If the user is able to survive the enemy attack, do the same calculations
		if(team[position].currHealth > 0){
			slowPrint("counterattack!\n", 6);
			if(boss[bossPos].type == "GRASS"){
				if(team[position].type == "GRASS"){
					boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense);
				}
				else if(team[position].type == "WATER"){
					boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense)/2;
				}
				else{
					boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense) * 2;
				}
			}

			else if(boss[bossPos].type == "WATER"){
				if(team[position].type == "WATER"){
					boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense);
				}
				else if(team[position].type == "GRASS"){
					boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense) * 2;
				}
				else{
					boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense) / 2;
				}
			}

			else if(boss[bossPos].type == "FIRE"){
				if(team[position].type == "FIRE"){
					boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense);
				}
				else if(team[position].type == "WATER"){
					boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense) * 2;
				}
				else{
					boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense) / 2;
				}
			}
		}
	}


	//The user goes first
	else if(team[position].speed > boss[bossPos].speed){
		slowPrint("you attacked first!\n", 6);

		//Calculate the damage based on the typings
		if(boss[bossPos].type == "GRASS"){
			if(team[position].type == "GRASS"){
				boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense);
			}
			else if(team[position].type == "WATER"){
				boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense)/2;
			}
			else{
				boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense) * 2;
			}
		}

		else if(boss[bossPos].type == "WATER"){
			if(team[position].type == "WATER"){
				boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense);
			}
			else if(team[position].type == "GRASS"){
				boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense) * 2;
			}
			else{
				boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense) / 2;
			}
		}

		else if(boss[bossPos].type == "FIRE"){
			if(team[position].type == "FIRE"){
				boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense);
			}
			else if(team[position].type == "WATER"){
				boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense) * 2;
			}
			else{
				boss[bossPos].currHealth -= (team[position].atk - boss[bossPos].defense) / 2;
			}
		}

		//Enemy counterattack if able to survive
		if(boss[bossPos].currHealth > 0){
			slowPrint("enemy counterattack!\n", 6);
			if(boss[bossPos].type == "GRASS"){
				if(team[position].type == "GRASS"){
					team[position].currHealth -= (boss[bossPos].atk - team[position].defense);
				}
				else if(team[position].type == "FIRE"){
					team[position].currHealth -= (boss[bossPos].atk - team[position].defense)/2;
				}
				else{
					team[position].currHealth -= (boss[bossPos].atk - team[position].defense) * 2;
				}
			}

			else if(boss[bossPos].type == "WATER"){
				if(team[position].type == "WATER"){
					team[position].currHealth -= (boss[bossPos].atk - team[position].defense);
				}
				else if(team[position].type == "GRASS"){
					team[position].currHealth -= (boss[bossPos].atk - team[position].defense)/2;
				}
				else{
					team[position].currHealth -= (boss[bossPos].atk - team[position].defense) * 2;
				}
			}

			else if(boss[bossPos].type == "FIRE"){
				if(team[position].type == "FIRE"){
					team[position].currHealth -= (boss[bossPos].atk - team[position].defense);
				}
				else if(team[position].type == "WATER"){
					team[position].currHealth -= (boss[bossPos].atk - team[position].defense)/2;
				}
				else{
					team[position].currHealth -= (boss[bossPos].atk - team[position].defense) * 2;
				}
			}
		}
	}

}


/*
 * Asymptotic Analysis - O(1)
 * */

template <typename Key, typename Val>
bool HashTableClosed<Key, Val>::nextBossCheck(int bossPos){
	//If the boss is dead, return false. Otherwise return true
	if(boss[bossPos].currHealth <= 0){
		return false;
	}

	return true;
}

