#include <iostream>
#include <thread>
#include <chrono>
#include <vector>
#include <sstream>
using namespace std;


/*
 * Asymptotic Analysis - O(1)
 * */

bool nameCheck(string name){

	//returns false if the length is over 8 characters
	if(name.length() > 8){
		return false;
	}
	else{
		return true;
	}

}

/*
 * Asymptotic Analysis - O(n) where n is length of text
 * Prints text character by character with a delay
 */
void slowPrint(const string& text, int delayMs){
	for(char c : text){
		cout << c;
		if(c == '\n'){
			// Flush immediately on newlines
			cout.flush();
		}
		else{
			// Flush after each character for immediate display
			cout.flush();
			this_thread::sleep_for(chrono::milliseconds(delayMs));
		}
	}
	// Final flush to ensure all output is displayed
	cout.flush();
}

/*
 * Asymptotic Analysis - O(n) where n is length of pokemonName (bounded by max Pokemon name length)
 * Returns ASCII art for a Pokemon by name (max 10 lines)
 */
string getASCIIArt(const string& pokemonName){
	// Convert to uppercase for comparison
	string upperName = pokemonName;
	for(char& c : upperName) c = toupper(c);
	
	// Starter Pokemon
	if(upperName == "CHARMANDER"){
		return "    _--_--_--_\n   /  \\\\  //  \\\n  |        ()  |\n   \\_\\__/\\__/_\n     |  ||  |\n    /__\\\\//__\\\n   |          |\n    \\________/";
	}
	else if(upperName == "SQUIRTLE"){
		return "   _____\n  /     \\\n |   O   |\n  \\  ~  /\n   |___|\n  /     \\\n |  ___  |\n  \\_____/";
	}
	else if(upperName == "BULBASAUR"){
		return "     ___\n    /   \\\n   |  O  |\n    \\___/\n  /       \\\n |  ___   |\n  \\     /\n   |___|";
	}
	// Fire Pokemon
	else if(upperName == "NINETALE"){
		return "   /\\_/\\\n  (  ~  )\n   \\___/\n    |||\n  /\\/\\/\\\n |  O  |\n  \\___/";
	}
	else if(upperName == "CERULEGE"){
		return "   _---_\n  /     \\\n |  O O  |\n  \\  ^  /\n   \\___/\n    |||\n  /     \\\n |_______|";
	}
	else if(upperName == "TYPHLOSION"){
		return "  ____\n /    \\\n| O  O |\n \\ __ /\n  |||||\n /  \\\\  \\\n|   ||  |\n \\_____/";
	}
	else if(upperName == "TALONFLAME"){
		return "   /\\\n  /  \\\n /____\\\n | || |\n | OO |\n \\____/\n  ||||\n /____\\";
	}
	else if(upperName == "PONYTA"){
		return "   ___\n  /   \\\n | O O |\n  \\___/\n   |||\n  /   \\\n |  |  |\n  \\_|_/";
	}
	else if(upperName == "HOUNDOOM"){
		return "  ___\n /   \\\n| O O |\n \\___/\n  |||\n /___\\\n|  ^  |\n \\___/";
	}
	else if(upperName == "TORKOAL"){
		return "  _____\n /     \\\n|  O O  |\n \\  ~  /\n  |___|\n /  |  \\\n|_______|";
	}
	else if(upperName == "ENTEI"){
		return "   /\\\n  /  \\\n /____\\\n| O  O |\n \\  ^  /\n  \\___/\n   |||\n  /___\\";
	}
	else if(upperName == "CHANDELURE"){
		return "    ___\n   /   \\\n  | O O |\n   \\___/\n     |\n    /|\\\n   / | \\\n  |__|__|";
	}
	else if(upperName == "RESHIRAM"){
		return "  ____\n /    \\\n| O  O |\n \\____/\n  ||||\n /____\\\n|      |\n \\____/";
	}
	// Water Pokemon
	else if(upperName == "GRENINJA"){
		return "   ___\n  /   \\\n |  O  |\n  \\___/\n    |\n   /|\\\n  / | \\\n |_____|";
	}
	else if(upperName == "SILLVALLY"){
		return "  _____\n /     \\\n|  O O  |\n \\  _  /\n  |___|\n /  |  \\\n|_______|";
	}
	else if(upperName == "GYARADOS"){
		return "  ________\n /        \\\n|  O    O  |\n \\   ~~  /\n  \\____/\n    |||\n   /|||\\\n  |_____|";
	}
	else if(upperName == "PALKIA"){
		return "   ___\n  /   \\\n | O O |\n  \\___/\n   |||\n  /___\\\n |     |\n  \\___/";
	}
	else if(upperName == "SHARPEDO"){
		return "  ___/\\\n /     \\\n|  O O  |\n \\____/\n   |||\n  /   \\\n |_____|";
	}
	else if(upperName == "MILOTIC"){
		return "   ___\n  /   \\\n |  ~  |\n  \\___/\n   |||\n  /___\\\n |     |\n  \\___/";
	}
	else if(upperName == "LAPRAS"){
		return "  _____\n /     \\\n|  O O  |\n \\  ~  /\n  \\___/\n   |||\n  /___\\\n |_____|";
	}
	else if(upperName == "QUAXLY"){
		return "   ___\n  /   \\\n | O O |\n  \\___/\n   |||\n  /   \\\n |  |  |\n  \\___/";
	}
	else if(upperName == "VAPOREON"){
		return "   ___\n  /   \\\n |  O  |\n  \\___/\n   |||\n  /___\\\n |     |\n  \\___/";
	}
	else if(upperName == "SLOWPOKE"){
		return "  _____\n /     \\\n|  O O  |\n \\  _  /\n  |___|\n  /   \\\n |_____|";
	}
	// Grass Pokemon
	else if(upperName == "TROPIUS"){
		return "   /\\\n  /  \\\n /____\\\n | OO |\n \\____/\n   |||\n  /   \\\n |_____|";
	}
	else if(upperName == "TREVENANT"){
		return "   /\\\n  /  \\\n /____\\\n|  O  |\n \\____/\n   |||\n  /|||\\\n |_____|";
	}
	else if(upperName == "VIRIZION"){
		return "   ___\n  /   \\\n | O O |\n  \\___/\n   |||\n  /___\\\n |     |\n  \\___/";
	}
	else if(upperName == "DECIDUEYE"){
		return "   /\\\n  /  \\\n /____\\\n|  O  |\n \\____/\n   |||\n  /   \\\n |_____|";
	}
	else if(upperName == "KARTANA"){
		return "   |\n  /|\\\n / | \\\n|  O  |\n \\___/\n   |||\n  /   \\\n |_____|";
	}
	else if(upperName == "CACNEA"){
		return "   |||\n   |||\n   |||\n  /|||\\\n |  O  |\n  \\___/\n   |||\n  |___|";
	}
	else if(upperName == "AMONGUSS"){
		return "  _____\n /     \\\n|  O O  |\n \\  ~  /\n  |___|\n /  |  \\\n|_______|";
	}
	else if(upperName == "LOTAD"){
		return "   ___\n  /   \\\n |  O  |\n  \\___/\n   |||\n  /___\\\n |     |";
	}
	else if(upperName == "SHIFTRY"){
		return "   /\\\n  /  \\\n /____\\\n| O O |\n \\____/\n   |||\n  /|||\\\n |_____|";
	}
	else if(upperName == "GOGOAT"){
		return "   ___\n  /   \\\n | O O |\n  \\___/\n   |||\n  /|||\\\n |     |\n  \\___/";
	}
	// Boss Pokemon
	else if(upperName == "CHARCADET" || upperName == "CHARCADET"){
		return "   ___\n  /   \\\n | O O |\n  \\___/\n   |||\n  /   \\\n |  |  |\n  \\_|_/";
	}
	else if(upperName == "VOLCANION"){
		return "  _____\n /     \\\n|  O O  |\n \\  ^  /\n  \\___/\n   |||\n  /___\\\n |_____|";
	}
	else if(upperName == "CENTISKORCH"){
		return "  ________\n /        \\\n|  O    O  |\n \\   ~~  /\n  \\____/\n    |||\n   /|||\\\n  |_____|";
	}
	else if(upperName == "WISHIWASHI"){
		return "   ___\n  /   \\\n |  O  |\n  \\___/\n   |||\n  /___\\\n |     |";
	}
	else if(upperName == "SAMUROTT"){
		return "  _____\n /     \\\n|  O O  |\n \\  ~  /\n  |___|\n /  |  \\\n|_______|";
	}
	else if(upperName == "GOLIOSPEED"){
		return "  _____\n /     \\\n|  O O  |\n \\  ^  /\n  \\___/\n   |||\n  /___\\\n |_____|";
	}
	else if(upperName == "TAPU BULU"){
		return "   /\\\n  /  \\\n /____\\\n| O O |\n \\____/\n   |||\n  /|||\\\n |_____|";
	}
	else if(upperName == "SERVINE"){
		return "  _____\n /     \\\n|  O O  |\n \\  ~  /\n  |___|\n   |||\n  /   \\\n |_____|";
	}
	else if(upperName == "GOURGEIST" || upperName == "GOURGEST"){
		return "  _____\n /     \\\n|  O O  |\n \\  ~  /\n  |___|\n /  |  \\\n|_______|";
	}
	else if(upperName == "ARCEUS"){
		return "   ___\n  /   \\\n | O O |\n  \\___/\n   |||\n  /|||\\\n |     |\n  \\___/";
	}
	// Default placeholder
	else{
		return "   ___\n  /   \\\n |  O  |\n  \\___/\n   |||\n  /   \\\n |  |  |\n  \\___/";
	}
}
