#include <iostream>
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
