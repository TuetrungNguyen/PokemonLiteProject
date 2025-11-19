#include "generalfunctions.hpp"
#include "MaxHeap.hpp"
#include "HashTableClosed.hpp"
#include <ctime>
#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
/*
 * TODO
 * NOTICE*
 *
 * Yeah, the code below is quite a mess. Beforehand, I was using functions to help seperate and clean the code up
 * but for some reason, the general functions that called on the class specific functions would complete the task,
 * but immediately crash after. I was unable to figure out why that happened, so I moved the function code into main().
 *
 *
 * */

int main(){


	HashTableClosed<string, string> user("empty", "tombstone", 100);	//Used to create the Pokemon teams for battling
	MaxHeap<int> potions(20);	//Used to store and create the potions
	MaxHeap<int> pokeballs(20); //Used to store and create the pokeballs
	srand(time(0));


		string name, rivalname;
		int fightPosition = 0;	//Stores the array position of the Pokemon that is currently fighting in battle, starts at 0
		int bossNumber = 1;		//Keeps track of how many bosses the user has defeated. Increases the more the user has defeated

		//Below is just the introductory jargon that gets some user information
		slowPrint("Hello there! Welcome to the world of LASPO! My name is KRAMER! People call me the BOKIMON PROF!\n", 6);
		slowPrint("This world is inhabited by creatures called BOKIMON! For some people, BOKIMON are pets. Others use them for fights.\n", 6);
		slowPrint("Myself...I study BOKIMON as a profession.\n", 6);
		slowPrint("First, what is your name? ", 6);
		getline(cin, name);
		nameCheck(name);
		while(nameCheck(name) == false){
			slowPrint("Name is too long, has to be 8 characters or under. Try again.\n", 6);
			getline(cin, name);
		}
		slowPrint("Your name is " + name + "? That's a terrible name! Whatever.\n", 6);
		slowPrint("I also have a grandson your age! What was his name again? \n", 6);
		getline(cin, rivalname);
		nameCheck(rivalname);
		while(nameCheck(rivalname) == false){
			slowPrint("Name is too long, has to be 8 characters or under. Try again.\n", 6);
			getline(cin, rivalname);
		}
		slowPrint("That's right! " + rivalname + " is his name!\n", 6);
		slowPrint("Either way, I'm sure you have read the README file to figure out what's going on, so no explaining in here.\n", 6);
		slowPrint("This time, you only need to beat 3 gyms before facing the CHAMPION. GOOD LUCK!\n", 6);

		//Below, the user is able to choose what Pokemon they want to start with, given a selection of 3 options
		slowPrint("Speaking of which, you get to pick a starter to help you with your journey! Which starter would you like to choose? \n", 6);
		slowPrint("Options: \n", 6);
		slowPrint("CHARMANDER\n", 6);
		slowPrint(getASCIIArt("CHARMANDER") + "\n\n", 0);
		slowPrint("BULBASAUR\n", 6);
		slowPrint(getASCIIArt("BULBASAUR") + "\n\n", 0);
		slowPrint("SQUIRTLE\n", 6);
		slowPrint(getASCIIArt("SQUIRTLE") + "\n\n", 0);
		slowPrint("I choose: ", 6);
		string starterChoose;
		getline(cin, starterChoose);
		while(starterChoose != "CHARMANDER" and starterChoose != "SQUIRTLE" and starterChoose != "BULBASAUR"){
			slowPrint("That's not an option, dumbass. try again: \n", 6);
			getline(cin, starterChoose);
			}

		string type;
		if(starterChoose == "CHARMANDER"){
			type = "FIRE";
		}
		else if(starterChoose == "SQUIRTLE"){
			type = "WATER";
		}
		else if(starterChoose == "BULBASAUR"){
			type = "GRASS";
		}

		string user_input = "";		//string to hold the user information for the loop
		user.starterinsertTeam(starterChoose, starterChoose, type);			//Inserting the starter into the team

		//For loop that keeps the game going until the user inputs "QUIT"
		while(user_input != "QUIT"){

			/*
			 * Section of code that displays the text from the test file
			 * */
			string displayText;
			fstream file;
			file.open("display.txt", ios::in);

			if (file.fail())
			{
				slowPrint("ERROR! Could not Display Properly\n", 6);
				exit(EXIT_FAILURE);
			}

			while(!file.eof()){
				getline(file, displayText);
				slowPrint(displayText + "\n", 0);
			}
			file.close();

			//In the basic area, these are the options the user has to choose from
			//Gets the user input, and go from there

			slowPrint("STORE\n", 10);
			slowPrint("BOKE CENTER\n", 10);
			slowPrint("WILD\n", 10);
			slowPrint("CHALLENGE\n", 10);
			slowPrint("TEAM\n", 10);
			slowPrint("INVENTORY\n", 10);
			slowPrint("QUIT\n", 10);

			slowPrint("Choose Option: ", 6);

			getline(cin, user_input);
			while(user_input != "STORE" and user_input != "CHALLENGE" and user_input != "BOKE CENTER" and user_input != "WILD" and user_input != "FIGHT"
					and user_input != "TEAM" and user_input != "INVENTORY" and user_input != "QUIT"){
				slowPrint("That's not an option, dumbass. try again: ", 6);
				getline(cin, user_input);
			}


			//Quit the game, exits out
			if(user_input == "QUIT"){
				exit(0);
			}

			//Checks the status of the entire team
			else if(user_input == "TEAM"){
				user.printAll();
			}

			//Checks the inventory of the user. displays the potions and pokeballs they have, as well
			//as the amount of money they have as well.
			else if(user_input == "INVENTORY"){
				slowPrint("Potions: \n", 6);
				potions.display(0);
				slowPrint("Pokeballs: \n", 6);
				pokeballs.display(0);
				slowPrint("Money: $" + to_string(user.getMoney()) + "\n", 6);
				slowPrint("Would you like to sort the inventory?\n", 6);
				slowPrint("Note: This will not actually change the array, only visually.\n", 6);
				slowPrint("YES or NO: ", 6);
				string inOption;
				getline(cin, inOption);
				while(inOption != "YES" and inOption != "NO"){
					slowPrint("Not an option, try again\n", 6);
					getline(cin, inOption);
				}
				if(inOption == "YES"){
					potions.heapsort();
					slowPrint("Potions: \n", 6);
					potions.display(0);

				}
				else if(inOption == "NO"){
					slowPrint("Leaving inventory!\n", 6);
				}

			}


			/*
			 * BOKE CENTER OPTION
			 *
			 * Allows the user to heal their pokemon and check the pokemon information from the box
			 *
			 * HEAL - Heals all of the Pokemon inside the party
			 *
			 * BOX -  Check out the box information
			 *
			 * Dex - Check out the dex information
			 * */
			else if(user_input == "BOKE CENTER"){

				//Getting the user input
				slowPrint("Hello There! What would you like to do today?\n", 6);
				slowPrint("\tHEAL\n", 10);
				slowPrint("\tBOX\n", 10);
				slowPrint("\tDEX\n", 10);
				slowPrint("OPTION: ", 6);
				string centerOption;
				getline(cin, centerOption);
				while(centerOption != "BOX" and centerOption != "HEAL" and centerOption != "DEX"){
					slowPrint("Not an option, try again\n", 6);
					getline(cin, centerOption);
				}

				//Uses the heal team function to heal entire team
				if(centerOption == "HEAL"){
					slowPrint("Healing team...\n", 6);
					user.healTeam();
					slowPrint("Done Healing!\n", 6);
				}

				//Does not work
				else if(centerOption == "DEX"){
					slowPrint("Work in progress!\n", 6);
				}

				//BOX OPTION
				//	VIEW - Look at the information of the Box members
				//  INSERT TO BOX - Put a team member inside the box
				//  TAKE OUT OF BOX - Take a box member and put it inside the team
				else if(centerOption == "BOX"){

					slowPrint("What would you like to do? \n", 6);
					slowPrint("\tVIEW\n", 10);
					slowPrint("\tINSERT TO BOX\n", 10);
					slowPrint("\tTAKE OUT OF BOX\n", 10);
					string boxOption;
					getline(cin, boxOption);
					while(boxOption != "VIEW" and boxOption != "TAKE OUT OF BOX" and boxOption != "INSERT TO BOX"){
						slowPrint("Not an option, try again\n", 6);
						getline(cin, boxOption);
					}

					if(boxOption == "VIEW"){
						if(user.size() <= 0){
							slowPrint("EMPTY BOX\n", 6);
						}
						else{
							user.printBox();
						}
					}
					else if(boxOption == "INSERT TO BOX"){
						if(user.getTSize() <= 1){
							slowPrint("Cannot have less than one member in the party\n", 6);
						}
						else{
							slowPrint("Which member do you want to insert into the BOX?\n", 6);
							slowPrint("Option: ", 6);
							string removeMember;
							getline(cin, removeMember);
							if(user.switchPokemonBattle(removeMember) == -5){
								slowPrint("No BokiMon matches that nickname in the team\n", 6);
							}

							else{
								slowPrint("Sending to the BOX!\n", 6);
								int temp = user.switchPokemonBox(removeMember);
							//	cout << "Temp Position: " << temp << endl;

								user.tempReplace(temp);
								user.insertBox();
								user.subtractTeamSize();
							}

						}
					}

					else if(boxOption == "TAKE OUT OF BOX"){
						slowPrint("Which BokiMon from the Box would you like to put into the team?\n", 6);
						slowPrint("Option: \n", 6);
						string replaceMember;
						getline(cin, replaceMember);
						if(user.findBox(replaceMember) == -5){
							slowPrint("No BokiMon matches that nickname in the team\n", 6);
						}

						else{
							if(user.getTSize() == 6){
								slowPrint("Team is full! Who would you like to replace? \n", 6);
							}
							else{
								int temp = user.findBox(replaceMember);
								user.replaceTeam(temp, replaceMember);

							}
						}

					}

				}

			}


			/*
			 *
			 * STORE OPTION
			 *
			 * Where the user is able to buy the store goods
			 * */
			else if(user_input == "STORE"){
				//Getting user input
				slowPrint("Hello! Would you like to BUY or SELL?\n", 6);
				slowPrint("OPTION: ", 6);
				string store_option;
				getline(cin, store_option);
				while(store_option != "BUY" and store_option != "SELL"){
					slowPrint("Not an option, try again\n", 6);
					getline(cin, store_option);
				}


				//Does not work
				if(store_option == "SELL"){
					slowPrint("Option still work in progress\n", 6);
				}

				//BUY OPTION
				else if(store_option == "BUY"){
					bool storeCheck = true;

					//Loop that keeps the user inside the buy option until the QUIT
					while(storeCheck != false){
						slowPrint("Hello there! What would you like to purchase?\n", 6);
						slowPrint("ITEMS:\n", 6);
						slowPrint("\tPOTION       - $50\n", 10);
						slowPrint("\t\tRestores 20 HP\n\n", 10);

						slowPrint("\tSUPER POTION - $100\n", 10);
						slowPrint("\t\tRestores 40 HP\n\n", 10);

						slowPrint("\tHYPER POTION - $150\n", 10);
						slowPrint("\t\tRestores 100 HP\n\n", 10);

						slowPrint("\tBOKIBALL     - $75\n", 10);
						slowPrint("\t\tNormal chance of catching a BokiMon\n\n", 10);

						slowPrint("\tGREAT BALL   - $150\n", 10);
						slowPrint("\t\tGreat chance of catching a BokiMon\n\n", 10);

						slowPrint("\tULTRA BALL   - $225\n", 10);
						slowPrint("\t\tBest chance of catching a BokiMon\n\n", 10);

						slowPrint("QUIT\n\n", 10);

						slowPrint("Amount of Money: $" + to_string(user.getMoney()) + "\n", 6);

						slowPrint("OPTION: ", 6);
						string storeSelect;
						getline(cin, storeSelect);
					    while(storeSelect != "POTION" and storeSelect != "SUPER POTION" and storeSelect != "HYPER POTION"
					    		and storeSelect != "BOKIBALL" and storeSelect != "GREAT BALL" and storeSelect != "ULTRA BALL" and storeSelect != "MASTER BALL" and storeSelect != "QUIT"){
					        slowPrint("That's not an option, dumbass. try again: \n", 6);
					        getline(cin, storeSelect);
					    }

					    //If and else if statements below are to determine what the user buys
					    // depending on their input. Whatever they buy gets added to the inventory,
					    // and depletes some of the money

					    if(storeSelect == "QUIT"){
					    	storeCheck = false;
					    	slowPrint("Come again soon!\n", 6);
					    }
					    else if(storeSelect == "POTION"){
					    	if((user.getMoney() - 50) < 0){
					    		slowPrint("Not enough money!\n", 6);
					    	}
					    	else{
						    	potions.insertMax(20);
						    	slowPrint("You Bought A Potion!\n", 6);
						    	user.moneyExchange(50, false);
					    	}
					    }
					    else if(storeSelect == "SUPER POTION"){
					    	if((user.getMoney() - 100) < 0){
					    		slowPrint("Not enough money!\n", 6);
					    	}
					    	else{
					    	potions.insertMax(40);
					    	slowPrint("You Bought A Super Poption!\n", 6);
					    	user.moneyExchange(100, false);
					    	}
					    }
					    else if(storeSelect == "HYPER POTION"){
					    	if(user.getMoney() - 150 < 0){
					    		slowPrint("Not enough money!\n", 6);
					    	}
					    	else{
						    	potions.insertMax(100);
						    	slowPrint("You Bought A Hyper Poption!\n", 6);
						    	user.moneyExchange(150, false);
					    	}
					    }
					    else if(storeSelect == "BOKIBALL"){
					    	if(user.getMoney() - 75 < 0){
					    		slowPrint("Not enough money!\n", 6);
					    	}
					    	else{
						    	pokeballs.insert(4);
						    	slowPrint("You Bought A BokiBall!\n", 6);
						    	user.moneyExchange(75, false);
					    	}
					    }
					    else if(storeSelect == "GREAT BALL"){
					    	if(user.getMoney() - 150 < 0){
					    		slowPrint("Not enough money!\n", 6);
					    	}
					    	else{
						    	pokeballs.insert(3);
						    	slowPrint("You Bought A Great Ball!\n", 6);
						    	user.moneyExchange(150, false);
					    	}
					    }
					    else if(storeSelect == "ULTRA BALL"){
					    	if(user.getMoney() - 225 < 0){
					    		slowPrint("Not enough money!\n", 6);
					    	}
					    	else{
						    	pokeballs.insert(2);
						    	user.moneyExchange(225, false);
						    	slowPrint("You Bought A Ultra Ball!\n", 6);
					    	}
					    }
					    else if(storeSelect == "MASTER BALL"){
					    	pokeballs.insert(1);
					    	slowPrint("You Bought A MASTER BALL!\n", 6);
					    }
					}
				}
			}


			/*
			 * WILD OPTION
			 *
			 * Where the user is able to fight wild pokemon.
			 *
			 * */
			else if(user_input == "WILD"){
				//Cannot go into the wild area if the entire team is dead
				if(user.getAlive() == false){
					slowPrint("Can't go into the Wild, out of usable BokiMon!\n", 6);
				}
				else{
					//Section of initial setup for later, don't worry about it
					string areadisplayText;
				    fstream areafile;
				    slowPrint("Which are would you like to visit?\n", 6);
				    string user_input;
				    string typeInsert;
				    int lineNum = 0;

				    areafile.open("wildforest.txt", ios::in);

				    if (areafile.fail())
				    {
				        slowPrint("ERROR! Could not Display Properly\n", 6);
				        exit(EXIT_FAILURE);
				    }

				    //Ask for user input for which region they want to go.
				    //The region they select changes what pokemon they will encounter
				    slowPrint("FOREST\n", 10);
				    slowPrint("DESERT\n", 10);
				    slowPrint("BEACH\n", 10);
				    slowPrint("Choose Option: ", 6);

				    //Getting user input
				    getline(cin, user_input);
				    while(user_input != "FOREST" and user_input != "DESERT" and user_input != "BEACH"){
				        slowPrint("That's not an option, dumbass. try again: \n", 6);
				        getline(cin, user_input);
				    }

				    //If else if statements to change the visuals that pop up and the pokemon they encounter
				    if(user_input == "FOREST"){
				    	typeInsert = "GRASS";
				        while(!areafile.eof()){
				            getline(areafile, areadisplayText);
				            lineNum++;
				            if(lineNum >= 1 and lineNum <= 4){
				                slowPrint(areadisplayText + "\n", 0);
				            }
				        }

				    }
				    else if(user_input == "DESERT"){
				    	typeInsert = "FIRE";
				        while(!areafile.eof()){
				            getline(areafile, areadisplayText);
				            lineNum++;
				            if(lineNum >= 6 and lineNum <= 17){
				                slowPrint(areadisplayText + "\n", 0);
				            }
				        }
				    }
				    else if(user_input == "BEACH"){
				    	typeInsert = "WATER";
				        while(!areafile.eof()){
				            getline(areafile, areadisplayText);
				            lineNum++;
				            if(lineNum >= 20 and lineNum <= 29){
				                slowPrint(areadisplayText + "\n", 0);
				            }
				        }
				    }

				    areafile.close();
			        slowPrint("While walking, you have encountered an enemy!\n", 6);
			        slowPrint("Would you like to fight?\n", 6);
			        slowPrint("YES or NO: ", 6);
			        string input;

			        //Gives the user the option if they want to fight
			        getline(cin, input);
					while(input != "YES" and input != "NO"){
						slowPrint("That's not an option, dumbass. try again: \n", 6);
						getline(cin, input);
					}

					//if the user wants to fight
					if(input == "YES"){
						slowPrint("Fighting!\n", 6);
						user.createWildEnemy(typeInsert);
						user.printEnemyTeam();
						bool team_alive = true;
						bool enemy_alive = true;

						//This while loop is used to keep the fight going as long as
						//both parties are still alive. If either party is dead, the loop stops
						while(team_alive == true and enemy_alive == true){

							//Ends the fight and levels up the user if they win
							if(user.checkWildEnemy() == false){
								slowPrint("You won the fight!\n", 6);
								user.levelUpTeam();
								enemy_alive = false;
								break;
							}
							//Below code is used to determine which pokemon in the team is fighting
							fightPosition = user.battleCheck(fightPosition);
							if(fightPosition == 7){
								slowPrint("Out of BOKIMON! Running away!\n", 6);
								team_alive = false;
								break;
							}

							else if(fightPosition == 10){
								slowPrint("Your Ally has fainted! Please Choose Another combatant!\n", 6);
								user.battleTeamPrint();
								bool switchBool = false;
								string switchName;
								while(switchBool == false){
									slowPrint("Who would you like to switch with?\n", 6);
									slowPrint("Enter a nickname: ", 6);
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										slowPrint("Can't find nickname in the team\n", 6);
									}
									else if(switchTest == 15){
										slowPrint("Cannot send in BokiMon, out of Health!\n", 6);
									}
									else{
										fightPosition = switchTest;
										switchBool = true;
									}
								}
							}
							user.printWildBattle(fightPosition);
							slowPrint("ACTIONS:\n", 6);
							slowPrint("\t ATTACK\n", 10);
							slowPrint("\t POTIONS\n", 10);
							slowPrint("\t CATCH\n", 10);
							slowPrint("\t BOKIMON\n", 10);
							slowPrint("\t RUN\n\n", 10);
							slowPrint("OPTION: ", 6);
							string option;
							getline(cin, option);
							while(option != "ATTACK" and option != "POTIONS" and option != "CATCH"
									and option != "BOKIMON" and option != "RUN"){
								slowPrint("That's not an option, dumbass. try again: \n", 6);
								getline(cin, option);
								}
							if (option == "ATTACK"){
								slowPrint("Attacking!\n", 6);
								user.fightWild(fightPosition);
							}

							else if(option == "POTIONS"){
								int pot = potions.potionUse();
								if(pot == 0){
									slowPrint("No potions left to use!\n", 6);
								}
								else{
									slowPrint("Healing!\n", 6);
									user.potionHeal(fightPosition, pot);
								}

							}

							else if(option == "CATCH"){
								int ball = pokeballs.ballUse();
								if(ball == 0){
									slowPrint("No balls left to use!\n", 6);
								}
								else{
									slowPrint("Throwing your best BokiBall!\n", 6);
									int x = rand() % (ball - 1 + 1) + 1;
									slowPrint("Number is ... " + to_string(x) + "\n", 6);
									if(x == 1){
										slowPrint("You caught the BokiMon!\n", 6);
										user.catchPokemon();
										break;
									}
									else{
										slowPrint("Oh No! It escaped the ball!\n", 6);
									}
									slowPrint("Number of balls left: \n", 6);
									pokeballs.display(0);

								}
							}

							else if (option == "BOKIMON"){
								user.battleTeamPrint();
								slowPrint("Would you like to switch BokiMons? YES or NO\n", 6);
								string switchOption;
								getline(cin, switchOption);
								while(switchOption != "YES" and switchOption != "NO"){
									slowPrint("That's not an option, dumbass. try again: \n", 6);
									getline(cin, switchOption);
								}
								if(switchOption == "YES"){
									slowPrint("Who would you like to switch with?\n", 6);
									slowPrint("Enter a nickname: ", 6);
									string switchName;
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										slowPrint("Can't find nickname in the team\n", 6);
									}
									else if(switchTest == 15){
										slowPrint("Cannot send in BokiMon, out of Health!\n", 6);
									}
									else{
										fightPosition = switchTest;
									}

								}
							}

							else if(option == "RUN"){
								slowPrint("You ran away!\n", 6);
								break;
							}

						}

					}
					else if(input == "NO"){
						slowPrint("You ran away!\n", 6);
					}
					slowPrint("Done fighting\n", 6);
				}

				}

			else if(user_input == "CHALLENGE"){
				if(user.getAlive() == false){
					slowPrint("Can't go into the Wild, out of usable BokiMon!\n", 6);
				}
				else{
					slowPrint("You decided to challenge the gym boss!\n", 6);
					if(bossNumber == 1 or bossNumber == 2 or bossNumber == 3){
						slowPrint("Fighting the gym!\n", 6);
						user.populateEnemy(bossNumber);
						int bossPosition = 0;
						while(bossPosition != 3){
							fightPosition = user.battleCheck(fightPosition);
							if(fightPosition == 7){
								slowPrint("Out of BOKIMON! Running away!\n", 6);
								break;
							}

							else if(fightPosition == 10){
								slowPrint("You're Ally has fainted! Please Choose Another combatant!\n", 6);
								user.battleTeamPrint();
								bool switchBool = false;
								string switchName;
								while(switchBool == false){
									slowPrint("Who would you like to switch with?\n", 6);
									slowPrint("Enter a nickname: ", 6);
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										slowPrint("Can't find nickname in the team\n", 6);
									}
									else if(switchTest == 15){
										slowPrint("Cannot send in BokiMon, out of Health!\n", 6);
									}
									else{
										fightPosition = switchTest;
										switchBool = true;
									}
								}
							}

							user.printBoss1Fight(bossPosition,fightPosition);
							slowPrint("ACTIONS:\n", 6);
							slowPrint("\t ATTACK\n", 10);
							slowPrint("\t POTIONS\n", 10);
							slowPrint("\t BOKIMON\n", 10);
							slowPrint("OPTION: ", 6);
							string option;
							getline(cin, option);
							while(option != "ATTACK" and option != "POTIONS" and option != "BOKIMON"){
								slowPrint("That's not an option, dumbass. try again: \n", 6);
								getline(cin, option);
							}

							if(option == "BOKIMON"){
								user.battleTeamPrint();
								slowPrint("Would you like to switch BokiMons? YES or NO\n", 6);
								string switchOption;
								getline(cin, switchOption);
								while(switchOption != "YES" and switchOption != "NO"){
									slowPrint("That's not an option, dumbass. try again: \n", 6);
									getline(cin, switchOption);
								}
								if(switchOption == "YES"){
									slowPrint("Who would you like to switch with?\n", 6);
									slowPrint("Enter a nickname: ", 6);
									string switchName;
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										slowPrint("Can't find nickname in the team\n", 6);
									}
									else if(switchTest == 15){
										slowPrint("Cannot send in BokiMon, out of Health!\n", 6);
									}
									else{
										fightPosition = switchTest;
									}

								}
							}

							else if(option == "ATTACK"){
								slowPrint("Attacking!\n", 6);
								user.fightWild(fightPosition);
								user.fightBoss(bossPosition, fightPosition);
							}

							else if(option == "POTIONS"){
								int pot = potions.potionUse();
								if(pot == 0){
									slowPrint("No potions left to use!\n", 6);
								}
								else{
									slowPrint("Healing!\n", 6);
									user.potionHeal(fightPosition, pot);
								}
							}

							else if(option == "QUIT"){
								slowPrint("quitting\n", 6);
								break;
							}

							if(user.nextBossCheck(bossPosition) == false){
								bossPosition++;
							}
							if(bossPosition == 3){
								slowPrint("You won the GYM BATTLE!\n", 6);
								user.levelUpTeam();
								bossNumber++;
								break;
							}

						}
					}

					else if(bossNumber == 4){
						slowPrint("You're now able to challenge the CHAMPION!\n", 6);
						slowPrint("When you arrive inside the building, you see you rival, " + rivalname + "!!!\n", 6);
						slowPrint("Prepare to meet your doom, " + name + "!\n", 6);
						slowPrint("Fighting " + rivalname + "!\n", 6);
						user.populateEnemy(bossNumber);
						int bossPosition = 0;
						while(bossPosition != 6){
							fightPosition = user.battleCheck(fightPosition);
							if(fightPosition == 7){
								slowPrint("Out of BOKIMON! Running away!\n", 6);
								break;
							}

							else if(fightPosition == 10){
								slowPrint("You're Ally has fainted! Please Choose Another combatant!\n", 6);
								user.battleTeamPrint();
								bool switchBool = false;
								string switchName;
								while(switchBool == false){
									slowPrint("Who would you like to switch with?\n", 6);
									slowPrint("Enter a nickname: ", 6);
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										slowPrint("Can't find nickname in the team\n", 6);
									}
									else if(switchTest == 15){
										slowPrint("Cannot send in BokiMon, out of Health!\n", 6);
									}
									else{
										fightPosition = switchTest;
										switchBool = true;
									}
								}
							}

							user.printBoss1Fight(bossPosition,fightPosition);
							slowPrint("ACTIONS:\n", 6);
							slowPrint("\t ATTACK\n", 10);
							slowPrint("\t POTIONS\n", 10);
							slowPrint("\t BOKIMON\n", 10);
							slowPrint("OPTION: ", 6);
							string option;
							getline(cin, option);
							while(option != "ATTACK" and option != "POTIONS" and option != "BOKIMON"){
								slowPrint("That's not an option, dumbass. try again: \n", 6);
								getline(cin, option);
							}

							if(option == "BOKIMON"){
								user.battleTeamPrint();
								slowPrint("Would you like to switch BokiMons? YES or NO\n", 6);
								string switchOption;
								getline(cin, switchOption);
								while(switchOption != "YES" and switchOption != "NO"){
									slowPrint("That's not an option, dumbass. try again: \n", 6);
									getline(cin, switchOption);
								}
								if(switchOption == "YES"){
									slowPrint("Who would you like to switch with?\n", 6);
									slowPrint("Enter a nickname: ", 6);
									string switchName;
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										slowPrint("Can't find nickname in the team\n", 6);
									}
									else if(switchTest == 15){
										slowPrint("Cannot send in BokiMon, out of Health!\n", 6);
									}
									else{
										fightPosition = switchTest;
									}

								}
							}

							else if(option == "ATTACK"){
								slowPrint("Attacking!\n", 6);
								user.fightWild(fightPosition);
								user.fightBoss(bossPosition, fightPosition);
							}

							else if(option == "POTIONS"){
								int pot = potions.potionUse();
								if(pot == 0){
									slowPrint("No potions left to use!\n", 6);
								}
								else{
									slowPrint("Healing!\n", 6);
									user.potionHeal(fightPosition, pot);
								}
							}

							else if(option == "QUIT"){
								slowPrint("quitting\n", 6);
								break;
							}

							if(user.nextBossCheck(bossPosition) == false){
								bossPosition++;
							}
							if(bossPosition == 6){
								slowPrint("You've done it! You have became the BOKIMON CHAMPION!!!\n", 6);
								exit(0);
								user.levelUpTeam();
								bossNumber++;
								break;
							}

						}

					}
				}
			}
		}

	return 0;
}
