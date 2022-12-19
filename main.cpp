#include "generalfunctions.hpp"
#include "MaxHeap.hpp"
#include "HashTableClosed.hpp"
#include <ctime>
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
		cout << "Hello there! Welcome to the world of LASPO! My name is KRAMER! People call me the BOKIMON PROF!" << endl;
		cout << "This world is inhabited by creatures called BOKIMON! For some people, BOKIMON are pets. Others use them for fights."
			<<	endl <<"Myself...I study BOKIMON as a profession." << endl;
		cout << "First, what is your name? ";
		getline(cin, name);
		nameCheck(name);
		while(nameCheck(name) == false){
			cout << "Name is too long, has to be 8 characters or under. Try again." << endl;
			getline(cin, name);
		}
		cout << "Your name is " << name << "? That's a terrible name! Whatever." << endl;
		cout << "I also have a grandson your age! What was his name again? " << endl;
		getline(cin, rivalname);
		nameCheck(rivalname);
		while(nameCheck(rivalname) == false){
			cout << "Name is too long, has to be 8 characters or under. Try again." << endl;
			getline(cin, rivalname);
		}
		cout << "That's right! " << rivalname << " is his name!" << endl;
		cout << "Either way, I'm sure you have read the README file to figure out what's going on, so no explaining in here." << endl;
		cout <<"This time, you only need to beat 3 gyms before facing the CHAMPION. GOOD LUCK!" << endl;

		//Below, the user is able to choose what Pokemon they want to start with, given a selection of 3 options
		cout << "Speaking of which, you get to pick a starter to help you with your journey! Which starter would you like to choose? "<< endl;
		cout << "Options: " << endl;
		cout << "CHARMANDER" << endl;
		cout << "BULBASAUR" << endl;
		cout << "SQUIRTLE" << endl;
		cout << "I choose: " << endl;
		string starterChoose;
		getline(cin, starterChoose);
		while(starterChoose != "CHARMANDER" and starterChoose != "SQUIRTLE" and starterChoose != "BULBASAUR"){
			cout << "That's not an option, dumbass. try again: " << endl;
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

		string user_input;		//string to hold the user information for the loop
		user.starterinsertTeam(starterChoose, starterChoose, type);			//Inserting the starter into the team

		//For loop that keeps the game going until the user inputs "QUIT"
		while(user_input != "QUIT"){
			cout << "still in this loop" << endl;

			/*
			 * Section of code that displays the text from the test file
			 * */
			string displayText;
			fstream file;
			file.open("final-project-TuetrungNguyen/1215final/ABCFINAL/CS20REALFINAL/src/display.txt", ios::in);

			if (file.fail())
			{
				cout << "ERROR! Could not Display Properly" << endl;
				exit(EXIT_FAILURE);
			}

			while(!file.eof()){
				getline(file, displayText);
				cout << displayText << endl;;
			}
			file.close();

			//In the basic area, these are the options the user has to choose from
			//Gets the user input, and go from there

			cout << "STORE" << endl;
			cout << "BOKE CENTER" << endl;
			cout << "WILD" << endl;
			cout << "CHALLENGE" << endl;
			cout << "TEAM" << endl;
			cout << "INVENTORY" << endl;
			cout << "QUIT" << endl;

			cout << "Choose Option: " << endl;

			getline(cin, user_input);
			while(user_input != "STORE" and user_input != "CHALLENGE" and user_input != "BOKE CENTER" and user_input != "WILD" and user_input != "FIGHT"
					and user_input != "TEAM" and user_input != "INVENTORY" and user_input != "QUIT"){
				cout << "That's not an option, dumbass. try again: " << endl;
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
				cout << "Potions: " << endl;
				potions.display(0);
				cout << "Pokeballs: " << endl;
				pokeballs.display(0);
				cout << "Money: $" << user.getMoney() << endl;
				cout << "Would you like to sort the inventory?" << endl;
				cout << "Note: This will not actually change the array, only visually." << endl;
				cout << "YES or NO: ";
				string inOption;
				getline(cin, inOption);
				while(inOption != "YES" and inOption != "NO"){
					cout << "Not an option, try again" << endl;
					getline(cin, inOption);
				}
				if(inOption == "YES"){
					potions.heapsort();
					cout << "Potions: " << endl;
					potions.display(0);

				}
				else if(inOption == "NO"){
					cout << "Leaving inventory!" << endl;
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
				cout << "Hello There! What would you like to do today?" << endl;
				cout << "\tHEAL" << endl;
				cout << "\tBOX" << endl;
				cout << "\tDEX" << endl;
				cout << "OPTION: " ;
				string centerOption;
				getline(cin, centerOption);
				while(centerOption != "BOX" and centerOption != "HEAL" and centerOption != "DEX"){
					cout << "Not an option, try again" << endl;
					getline(cin, centerOption);
				}

				//Uses the heal team function to heal entire team
				if(centerOption == "HEAL"){
					cout << "Healing team..." << endl;
					user.healTeam();
					cout << "Done Healing!" << endl;
				}

				//Does not work
				else if(centerOption == "DEX"){
					cout << "Work in progress!" << endl;
				}

				//BOX OPTION
				//	VIEW - Look at the information of the Box members
				//  INSERT TO BOX - Put a team member inside the box
				//  TAKE OUT OF BOX - Take a box member and put it inside the team
				else if(centerOption == "BOX"){

					cout << "What would you like to do? " << endl;
					cout << "\tVIEW" << endl;
					cout << "\tINSERT TO BOX" << endl;
					cout << "\tTAKE OUT OF BOX" << endl;
					string boxOption;
					getline(cin, boxOption);
					while(boxOption != "VIEW" and boxOption != "TAKE OUT OF BOX" and boxOption != "INSERT TO BOX"){
						cout << "Not an option, try again" << endl;
						getline(cin, boxOption);
					}

					if(boxOption == "VIEW"){
						if(user.size() <= 0){
							cout << "EMPTY BOX" << endl;
						}
						else{
							user.printBox();
						}
					}
					else if(boxOption == "INSERT TO BOX"){
						if(user.getTSize() <= 1){
							cout << "Cannot have less than one member in the party" << endl;
						}
						else{
							cout << "Which member do you want to insert into the BOX?" << endl;
							cout << "Option: ";
							string removeMember;
							getline(cin, removeMember);
							if(user.switchPokemonBattle(removeMember) == -5){
								cout << "No BokiMon matches that nickname in the team" << endl;
							}

							else{
								cout << "Sending to the BOX!" << endl;
								int temp = user.switchPokemonBox(removeMember);
							//	cout << "Temp Position: " << temp << endl;

								user.tempReplace(temp);
								user.insertBox();
								user.subtractTeamSize();
							}

						}
					}

					else if(boxOption == "TAKE OUT OF BOX"){
						cout << "Which BokiMon from the Box would you like to put into the team?" << endl;
						cout << "Option: " << endl;
						string replaceMember;
						getline(cin, replaceMember);
						if(user.findBox(replaceMember) == -5){
							cout << "No BokiMon matches that nickname in the team" << endl;
						}

						else{
							if(user.getTSize() == 6){
								cout << "Team is full! Who would you like to replace? " << endl;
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
				cout << "Hello! Would you like to BUY or SELL?" << endl;
				cout << "OPTION: ";
				string store_option;
				getline(cin, store_option);
				while(store_option != "BUY" and store_option != "SELL"){
					cout << "Not an option, try again" << endl;
					getline(cin, store_option);
				}


				//Does not work
				if(store_option == "SELL"){
					cout << "Option still work in progress" << endl;
				}

				//BUY OPTION
				else if(store_option == "BUY"){
					bool storeCheck = true;

					//Loop that keeps the user inside the buy option until the QUIT
					while(storeCheck != false){
						cout << "Hello there! What would you like to purchase?" << endl;
						cout << "ITEMS:" << endl;
						cout << "\tPOTION       - $50" << endl;
						cout << "\t\tRestores 20 HP" << endl << endl;

						cout << "\tSUPER POTION - $100" << endl;
						cout << "\t\tRestores 40 HP" << endl<< endl;

						cout << "\tHYPER POTION - $150" << endl;
						cout << "\t\tRestores 100 HP" << endl<< endl;

						cout << "\tBOKIBALL     - $75" << endl;
						cout << "\t\tNormal chance of catching a BokiMon" << endl<< endl;

						cout << "\tGREAT BALL   - $150" << endl;
						cout << "\t\tGreat chance of catching a BokiMon" << endl<< endl;

						cout << "\tULTRA BALL   - $225" << endl;
						cout << "\t\tBest chance of catching a BokiMon" << endl<< endl;

						cout << "QUIT" << endl << endl;

						cout << "Amount of Money: $" << user.getMoney() << endl;

						cout << "OPTION: ";
						string storeSelect;
						getline(cin, storeSelect);
					    while(storeSelect != "POTION" and storeSelect != "SUPER POTION" and storeSelect != "HYPER POTION"
					    		and storeSelect != "BOKIBALL" and storeSelect != "GREAT BALL" and storeSelect != "ULTRA BALL" and storeSelect != "MASTER BALL" and storeSelect != "QUIT"){
					        cout << "That's not an option, dumbass. try again: " << endl;
					        getline(cin, storeSelect);
					    }

					    //If and else if statements below are to determine what the user buys
					    // depending on their input. Whatever they buy gets added to the inventory,
					    // and depletes some of the money

					    if(storeSelect == "QUIT"){
					    	storeCheck = false;
					    	cout << "Come again soon!" << endl;
					    }
					    else if(storeSelect == "POTION"){
					    	if((user.getMoney() - 50) < 0){
					    		cout << "Not enough money!" << endl;
					    	}
					    	else{
						    	potions.insertMax(20);
						    	cout << "You Bought A Potion!" << endl;
						    	user.moneyExchange(50, false);
					    	}
					    }
					    else if(storeSelect == "SUPER POTION"){
					    	if((user.getMoney() - 100) < 0){
					    		cout << "Not enough money!" << endl;
					    	}
					    	else{
					    	potions.insertMax(40);
					    	cout << "You Bought A Super Poption!" << endl;
					    	user.moneyExchange(100, false);
					    	}
					    }
					    else if(storeSelect == "HYPER POTION"){
					    	if(user.getMoney() - 150 < 0){
					    		cout << "Not enough money!" << endl;
					    	}
					    	else{
						    	potions.insertMax(100);
						    	cout << "You Bought A Hyper Poption!" << endl;
						    	user.moneyExchange(150, false);
					    	}
					    }
					    else if(storeSelect == "BOKIBALL"){
					    	if(user.getMoney() - 75 < 0){
					    		cout << "Not enough money!" << endl;
					    	}
					    	else{
						    	pokeballs.insert(4);
						    	cout << "You Bought A BokiBall!" << endl;
						    	user.moneyExchange(75, false);
					    	}
					    }
					    else if(storeSelect == "GREAT BALL"){
					    	if(user.getMoney() - 150 < 0){
					    		cout << "Not enough money!" << endl;
					    	}
					    	else{
						    	pokeballs.insert(3);
						    	cout << "You Bought A Great Ball!" << endl;
						    	user.moneyExchange(150, false);
					    	}
					    }
					    else if(storeSelect == "ULTRA BALL"){
					    	if(user.getMoney() - 225 < 0){
					    		cout << "Not enough money!" << endl;
					    	}
					    	else{
						    	pokeballs.insert(2);
						    	user.moneyExchange(225, false);
						    	cout << "You Bought A Ultra Ball!" << endl;
					    	}
					    }
					    else if(storeSelect == "MASTER BALL"){
					    	pokeballs.insert(1);
					    	cout << "You Bought A MASTER BALL!" << endl;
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
					cout << "Can't go into the Wild, out of usable BokiMon!" << endl;
				}
				else{
					//Section of initial setup for later, don't worry about it
					string areadisplayText;
				    fstream areafile;
				    cout << "Which are would you like to visit?" << endl;
				    string user_input;
				    string typeInsert;
				    int lineNum = 0;

				    areafile.open("final-project-TuetrungNguyen/1215final/ABCFINAL/CS20REALFINAL/src/wildforest.txt", ios::in);

				    if (areafile.fail())
				    {
				        cout << "ERROR! Could not Display Properly" << endl;
				        exit(EXIT_FAILURE);
				    }

				    //Ask for user input for which region they want to go.
				    //The region they select changes what pokemon they will encounter
				    cout << "FOREST" << endl;
				    cout << "DESERT" << endl;
				    cout << "BEACH" << endl;
				    cout << "Choose Option: " << endl;

				    //Getting user input
				    getline(cin, user_input);
				    while(user_input != "FOREST" and user_input != "DESERT" and user_input != "BEACH"){
				        cout << "That's not an option, dumbass. try again: " << endl;
				        getline(cin, user_input);
				    }

				    //If else if statements to change the visuals that pop up and the pokemon they encounter
				    if(user_input == "FOREST"){
				    	typeInsert = "GRASS";
				        while(!areafile.eof()){
				            getline(areafile, areadisplayText);
				            lineNum++;
				            if(lineNum >= 1 and lineNum <= 4){
				                cout << areadisplayText << endl;
				            }
				        }

				    }
				    else if(user_input == "DESERT"){
				    	typeInsert = "FIRE";
				        while(!areafile.eof()){
				            getline(areafile, areadisplayText);
				            lineNum++;
				            if(lineNum >= 6 and lineNum <= 17){
				                cout << areadisplayText << endl;
				            }
				        }
				    }
				    else if(user_input == "BEACH"){
				    	typeInsert = "WATER";
				        while(!areafile.eof()){
				            getline(areafile, areadisplayText);
				            lineNum++;
				            if(lineNum >= 20 and lineNum <= 29){
				                cout << areadisplayText << endl;
				            }
				        }
				    }

				    areafile.close();
			        cout << "While walking, you have encountered an enemy!" << endl;
			        cout << "Would you like to fight?" << endl;
			        cout << "YES or NO: ";
			        string input;

			        //Gives the user the option if they want to fight
			        getline(cin, input);
					while(input != "YES" and input != "NO"){
						cout << "That's not an option, dumbass. try again: " << endl;
						getline(cin, input);
					}

					//if the user wants to fight
					if(input == "YES"){
						cout << "Fighting!" << endl;
						user.createWildEnemy(typeInsert);
						user.printEnemyTeam();
						bool team_alive = true;
						bool enemy_alive = true;

						//This while loop is used to keep the fight going as long as
						//both parties are still alive. If either party is dead, the loop stops
						while(team_alive == true and enemy_alive == true){

							//Ends the fight and levels up the user if they win
							if(user.checkWildEnemy() == false){
								cout << "You won the fight!" << endl;
								user.levelUpTeam();
								enemy_alive = false;
								break;
							}
							//Below code is used to determine which pokemon in the team is fighting
							fightPosition = user.battleCheck(fightPosition);
							if(fightPosition == 7){
								cout << "Out of BOKIMON! Running away!" << endl;
								team_alive = false;
								break;
							}

							else if(fightPosition == 10){
								cout << "Your Ally has fainted! Please Choose Another combatant!" << endl;
								user.battleTeamPrint();
								bool switchBool = false;
								string switchName;
								while(switchBool == false){
									cout << "Who would you like to switch with?" << endl;
									cout << "Enter a nickname: ";
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										cout << "Can't find nickname in the team" << endl;
									}
									else if(switchTest == 15){
										cout << "Cannot send in BokiMon, out of Health!" << endl;
									}
									else{
										fightPosition = switchTest;
										switchBool = true;
									}
								}
							}
							user.printWildBattle(fightPosition);
							cout << "ACTIONS:" << endl;
							cout << "\t ATTACK" << endl;
							cout << "\t POTIONS" << endl;
							cout << "\t CATCH" << endl;
							cout << "\t BOKIMON" << endl;
							cout << "\t RUN" << endl << endl;;
							cout << "OPTION: " << endl;
							string option;
							getline(cin, option);
							while(option != "ATTACK" and option != "POTIONS" and option != "CATCH"
									and option != "BOKIMON" and option != "RUN"){
								cout << "That's not an option, dumbass. try again: " << endl;
								getline(cin, option);
								}
							if (option == "ATTACK"){
								cout << "Attacking!" << endl;
								user.fightWild(fightPosition);
							}

							else if(option == "POTIONS"){
								int pot = potions.potionUse();
								if(pot == 0){
									cout << "No potions left to use!" << endl;
								}
								else{
									cout << "Healing!" << endl;
									user.potionHeal(fightPosition, pot);
								}

							}

							else if(option == "CATCH"){
								int ball = pokeballs.ballUse();
								if(ball == 0){
									cout << "No balls left to use!" << endl;
								}
								else{
									cout << "Throwing your best BokiBall!" << endl;
									int x = rand() % (ball - 1 + 1) + 1;
									cout << "Number is ... " << x << endl;
									if(x == 1){
										cout << "You caught the BokiMon!" << endl;
										user.catchPokemon();
										break;
									}
									else{
										cout << "Oh No! It escaped the ball!" << endl;
									}
									cout << "Number of balls left: " << endl;
									pokeballs.display(0);

								}
							}

							else if (option == "BOKIMON"){
								user.battleTeamPrint();
								cout << "Would you like to switch BokiMons? YES or NO" << endl;
								string switchOption;
								getline(cin, switchOption);
								while(switchOption != "YES" and switchOption != "NO"){
									cout << "That's not an option, dumbass. try again: " << endl;
									getline(cin, switchOption);
								}
								if(switchOption == "YES"){
									cout << "Who would you like to switch with?" << endl;
									cout << "Enter a nickname: ";
									string switchName;
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										cout << "Can't find nickname in the team" << endl;
									}
									else if(switchTest == 15){
										cout << "Cannot send in BokiMon, out of Health!" << endl;
									}
									else{
										fightPosition = switchTest;
									}

								}
							}

							else if(option == "RUN"){
								cout << "You ran away!" << endl;
								break;
							}

						}

					}
					else if(input == "NO"){
						cout << "You ran away!" << endl;
					}
					cout << "Done fighting" << endl;
					cout << "back here" << endl;
				}

				}

			else if(user_input == "CHALLENGE"){
				if(user.getAlive() == false){
					cout << "Can't go into the Wild, out of usable BokiMon!" << endl;
				}
				else{
					cout << "You decided to challenge the gym boss!" << endl;
					if(bossNumber == 1 or bossNumber == 2 or bossNumber == 3){
						cout << "Fighting the gym!" << endl;
						user.populateEnemy(bossNumber);
						int bossPosition = 0;
						while(bossPosition != 3){
							fightPosition = user.battleCheck(fightPosition);
							if(fightPosition == 7){
								cout << "Out of BOKIMON! Running away!" << endl;
								break;
							}

							else if(fightPosition == 10){
								cout << "You're Ally has fainted! Please Choose Another combatant!" << endl;
								user.battleTeamPrint();
								bool switchBool = false;
								string switchName;
								while(switchBool == false){
									cout << "Who would you like to switch with?" << endl;
									cout << "Enter a nickname: ";
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										cout << "Can't find nickname in the team" << endl;
									}
									else if(switchTest == 15){
										cout << "Cannot send in BokiMon, out of Health!" << endl;
									}
									else{
										fightPosition = switchTest;
										switchBool = true;
									}
								}
							}

							user.printBoss1Fight(bossPosition,fightPosition);
							cout << "ACTIONS:" << endl;
							cout << "\t ATTACK" << endl;
							cout << "\t POTIONS" << endl;
							cout << "\t BOKIMON" << endl;
							cout << "OPTION: " << endl;
							string option;
							getline(cin, option);
							while(option != "ATTACK" and option != "POTIONS" and option != "BOKIMON"){
								cout << "That's not an option, dumbass. try again: " << endl;
								getline(cin, option);
							}

							if(option == "BOKIMON"){
								user.battleTeamPrint();
								cout << "Would you like to switch BokiMons? YES or NO" << endl;
								string switchOption;
								getline(cin, switchOption);
								while(switchOption != "YES" and switchOption != "NO"){
									cout << "That's not an option, dumbass. try again: " << endl;
									getline(cin, switchOption);
								}
								if(switchOption == "YES"){
									cout << "Who would you like to switch with?" << endl;
									cout << "Enter a nickname: ";
									string switchName;
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										cout << "Can't find nickname in the team" << endl;
									}
									else if(switchTest == 15){
										cout << "Cannot send in BokiMon, out of Health!" << endl;
									}
									else{
										fightPosition = switchTest;
									}

								}
							}

							else if(option == "ATTACK"){
								cout << "Attacking!" << endl;
								user.fightWild(fightPosition);
								user.fightBoss(bossPosition, fightPosition);
							}

							else if(option == "POTIONS"){
								int pot = potions.potionUse();
								if(pot == 0){
									cout << "No potions left to use!" << endl;
								}
								else{
									cout << "Healing!" << endl;
									user.potionHeal(fightPosition, pot);
								}
							}

							else if(option == "QUIT"){
								cout << "quitting" << endl;
								break;
							}

							if(user.nextBossCheck(bossPosition) == false){
								bossPosition++;
							}
							if(bossPosition == 3){
								cout << "You won the GYM BATTLE!" << endl;
								user.levelUpTeam();
								bossNumber++;
								break;
							}

						}
					}

					else if(bossNumber == 4){
						cout << "You're now able to challenge the CHAMPION!" << endl;
						cout << "When you arrive inside the building, you see you rival, " << rivalname << "!!!" << endl;
						cout << "Prepare to meet your doom, " << name << "!" << endl;
						cout << "Fighting " << rivalname << "!" << endl;
						user.populateEnemy(bossNumber);
						int bossPosition = 0;
						while(bossPosition != 6){
							fightPosition = user.battleCheck(fightPosition);
							if(fightPosition == 7){
								cout << "Out of BOKIMON! Running away!" << endl;
								break;
							}

							else if(fightPosition == 10){
								cout << "You're Ally has fainted! Please Choose Another combatant!" << endl;
								user.battleTeamPrint();
								bool switchBool = false;
								string switchName;
								while(switchBool == false){
									cout << "Who would you like to switch with?" << endl;
									cout << "Enter a nickname: ";
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										cout << "Can't find nickname in the team" << endl;
									}
									else if(switchTest == 15){
										cout << "Cannot send in BokiMon, out of Health!" << endl;
									}
									else{
										fightPosition = switchTest;
										switchBool = true;
									}
								}
							}

							user.printBoss1Fight(bossPosition,fightPosition);
							cout << "ACTIONS:" << endl;
							cout << "\t ATTACK" << endl;
							cout << "\t POTIONS" << endl;
							cout << "\t BOKIMON" << endl;
							cout << "OPTION: " << endl;
							string option;
							getline(cin, option);
							while(option != "ATTACK" and option != "POTIONS" and option != "BOKIMON"){
								cout << "That's not an option, dumbass. try again: " << endl;
								getline(cin, option);
							}

							if(option == "BOKIMON"){
								user.battleTeamPrint();
								cout << "Would you like to switch BokiMons? YES or NO" << endl;
								string switchOption;
								getline(cin, switchOption);
								while(switchOption != "YES" and switchOption != "NO"){
									cout << "That's not an option, dumbass. try again: " << endl;
									getline(cin, switchOption);
								}
								if(switchOption == "YES"){
									cout << "Who would you like to switch with?" << endl;
									cout << "Enter a nickname: ";
									string switchName;
									getline(cin, switchName);
									int switchTest = user.switchPokemonBattle(switchName);
									if(switchTest == -5){
										cout << "Can't find nickname in the team" << endl;
									}
									else if(switchTest == 15){
										cout << "Cannot send in BokiMon, out of Health!" << endl;
									}
									else{
										fightPosition = switchTest;
									}

								}
							}

							else if(option == "ATTACK"){
								cout << "Attacking!" << endl;
								user.fightWild(fightPosition);
								user.fightBoss(bossPosition, fightPosition);
							}

							else if(option == "POTIONS"){
								int pot = potions.potionUse();
								if(pot == 0){
									cout << "No potions left to use!" << endl;
								}
								else{
									cout << "Healing!" << endl;
									user.potionHeal(fightPosition, pot);
								}
							}

							else if(option == "QUIT"){
								cout << "quitting" << endl;
								break;
							}

							if(user.nextBossCheck(bossPosition) == false){
								bossPosition++;
							}
							if(bossPosition == 6){
								cout << "You've done it! You have became the BOKIMON CHAMPION!!!" << endl;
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
