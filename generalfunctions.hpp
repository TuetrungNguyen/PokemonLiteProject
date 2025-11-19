
#ifndef CS20REALFINAL_SRC_GENERALFUNCTIONS_HPP_
#define CS20REALFINAL_SRC_GENERALFUNCTIONS_HPP_
#include <iostream>
#include <string>
#include "HashTableClosed.hpp"
#include "MaxHeap.hpp"
using namespace std;

//Used to check the name length of the string input
bool nameCheck(string);

//Print text with a delay to make it appear slower
void slowPrint(const string& text, int delayMs = 6);

//Get ASCII art for a Pokemon by name
string getASCIIArt(const string& pokemonName);


#include "generalfunctions.tpp"
#endif /* CS20REALFINAL_SRC_GENERALFUNCTIONS_HPP_ */
