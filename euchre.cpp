#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <string>
#include <array>
#include <vector>
#include <sstream>
#include "Player.h"
#include "Pack.h"
#include "Card.h"

using namespace std;


bool error_check(int &argc, int &points, string &shuffle);

bool strategy_check(string &strategy);

void deal(array<Player*, 4> players, int &dealer, Pack &pack);

string makeTrump(array<Player*, 4> players, int &playerUp, int &dealer, Card &upcard, array<string, 4> strategy, int &orderUpPlayer);

Card leadCard(array<Player*, 4> players, int &playerUp, string &trump, array<string, 4> strategy);

Card playCard(array <Player*, 4> players, int &playerUp, string &trump, Card &ledCard, array<string, 4> strategy, int &numTricks1, int &numTricks2);

int trick_winner(array<Player*, 4> players, array<Card, 4> trick, string trump, Card ledCard);

void hand_score(array<Player*, 4> players, int &orderupPlayer, int &numTricks1, int &numTricks2, int &total1, int &total2);

//int finalScore(array <Player*, 4> players, int score)




int main(int argc, char *argv[]) {
	
	//needs to keep track of dealer
	//needs to keep track of whose turn it is
	//needs to be a loop and reset after every round

	//calling error checking function
	//returns true or false
	int score = atoi(argv[3]);
	string shuffle = argv[2];
	bool errorCheck = error_check(argc, score, shuffle);

	bool strategyCheck;
	for (int i = 5; i < 12; i += 2) {
		string strategy = argv[i];
		strategyCheck = strategy_check(strategy);
		if (strategyCheck == false) {
			i = 12;
		}
	}

	if (errorCheck == false || strategyCheck == false) {
		cout << "Usage: euchre PACK_FILENAME [shuffle|noshuffle] POINTS_TO_WIN NAME1 TYPE1 NAME2 TYPE2 NAME3 TYPE3 NAME4 TYPE4" << endl;
		return 1;
	}

	cout << argv[0] << " " << argv[1] << " " << argv[2] << " " << argv[3] << " " << argv[4] << " " << argv[5] << " " << argv[6] << " " << argv[7]
		<< " " << argv[8] << " " << argv[9] << " " << argv[10] << " " << argv[11] << " " << endl;

	//needs to create the players
	//implement the selected game parameters
	Player * player0 = Player_factory(argv[4], argv[5]);
	Player * player1 = Player_factory(argv[6], argv[7]);
	Player * player2 = Player_factory(argv[8], argv[9]);
	Player * player3 = Player_factory(argv[10], argv[11]);

	array<Player*, 4> players = { player0, player1, player2, player3 };
	array<string, 4> strategy = { argv[5], argv[7], argv[9], argv[11] };

	ifstream ins;
	string pack_filename = argv[1];
	ins.open(pack_filename);
	if (!ins.is_open())
	{
		cout << "Error opening " << pack_filename << endl;
		return 1;
	}
	Pack pack = Pack(ins);
	//if statements for shuffling or nonshuffling
	//while loop for playing game until score is reached
	int total1 = 0;
	int total2 = 0;
	int hand = 0;
	int dealer = 0;
	int playerUp;
	

	while (total1 < score && total2 < score) {
		if (dealer == 3) {
			playerUp = 0;
		 }
		else {
			playerUp = dealer + 1;
		}

		if (shuffle == "shuffle") {
			pack.shuffle();
		}
		else {
			pack.reset();
		}

		//function for dealing
		deal(players, dealer, pack);

		//writing out annoucement of hand
		cout << "Hand " << hand << endl;
		cout << *players[dealer] << " deals" << endl;
		Card upcard = pack.deal_one();
		cout << upcard << " turned up" << endl;

		//propose upcard then go around the circle
		//call making trump for either simple or human players
		//while loop until a loop is ordered up
		//returns true when suit is ordered up
		//dealer has option during round one of taking upcard
		int orderUpPlayer = 0;
		string trump = makeTrump(players, playerUp, dealer, upcard, strategy, orderUpPlayer);

		if (dealer == 3) {
			playerUp = 0;
		}
		else {
		playerUp = dealer + 1;
		}

		
		int numTricks1 = 0;
		int numTricks2 = 0;
		
		Card lCard;
		Card playedCard;

		//call leading card for either human or simple
		//starts with player who ordered up
		//returns who wins the hand
		//loops through until hand is empty

		playedCard = playCard(players, playerUp, trump, lCard, strategy, numTricks1, numTricks2);
		hand_score(players, orderUpPlayer, numTricks1, numTricks2, total1, total2);

		cout << *players[0] << " and " << *players[2] << " have " << total1 << " points" << endl;
		cout << *players[1] << " and " << *players[3] << " have " << total2 << " points" << endl << endl;

		//determines score of game
		//determines if total score is reached
		//determines winner if score is reached
		if (dealer == 3) {
			dealer = 0;
		}
		else {
			dealer++;
		}
		hand++;
	}

	if (total1 > total2) {
		cout << *players[0] << " and " << *players[2] << " win!" << endl;
	}
	else {
		cout << *players[1] << " and " << *players[3] << " win!" << endl;
	}

	delete player0;
	delete player1;
	delete player2;
	delete player3;
	//remeber to delete players at end of game

	return 0;
}

bool error_check(int &argc, int &points, string &shuffle) {

	if (argc != 12) {
		return false;
	}
	if (points < 1 || points > 100) {
		return false;
	}
	if (shuffle != "shuffle" && shuffle != "noshuffle") {
		return false;
	}
	return true;
}

bool strategy_check(string &strategy) {
	
	if (strategy != "Simple" && strategy != "Human") {
		return false;
	}
	return true;

}

void deal(array<Player*, 4> players, int &dealer, Pack &pack) {

	//3-2-3-2 deal
	for (int i = 0; i < 10; i++) {
		Card dealt = pack.deal_one();
		if (i < 3) {
			//deals to dealer + 1
			if (dealer == 3) {
				players[0]->add_card(dealt);
			}
			else {
				players[dealer + 1]->add_card(dealt);
			}
		}
		else if (i < 5) {
			//deals to dealer + 2
			if (dealer == 3) {
				players[1]->add_card(dealt);
			}
			else if (dealer == 2) {
				players[0]->add_card(dealt);
			}
			else {
				players[dealer + 2]->add_card(dealt);
			}
		}
		else if (i < 8) {
			if (dealer == 3) {
				players[2]->add_card(dealt);
			}
			else if (dealer == 2) {
				players[1]->add_card(dealt);
			}
			else if (dealer == 1) {
				players[0]->add_card(dealt);
			}
			else {
				players[dealer + 3]->add_card(dealt);
			}
			//deals to dealer + 3
		}
		else {
			players[dealer]->add_card(dealt);
			//deals to dealer
		}

	}
		//2-3-2-3
		for (int i = 0; i < 10; i++) {
			Card dealt = pack.deal_one();
			if (i < 2) {
				//deals to dealer + 1
				if (dealer == 3) {
					players[0]->add_card(dealt);
				}
				else {
					players[dealer + 1]->add_card(dealt);

				}
			}
			else if (i < 5) {
				//deals to dealer + 2
				if (dealer == 3) {
					players[1]->add_card(dealt);
				}
				else if (dealer == 2) {
					players[0]->add_card(dealt);
				}
				else {
					players[dealer + 2]->add_card(dealt);
				}
			}
			else if (i < 7) {
				if (dealer == 3) {
					players[2]->add_card(dealt);
				}
				else if (dealer == 2) {
					players[1]->add_card(dealt);
				}
				else if (dealer == 1) {
					players[0]->add_card(dealt);
				}
				else {
					players[dealer + 3]->add_card(dealt);
				}
				//deals to dealer + 3
			}
			else {
				players[dealer]->add_card(dealt);
				//deals to dealer
			}
		}
}


string makeTrump(array<Player*, 4> players, int &playerUp, int &dealer, Card &upcard, array<string, 4> strategy, int &orderUpPlayer) {

	string orderUpSuit;
	bool orderUp = false;

	for (int round = 1; round < 3; round++) {
		for (int player = 0; player < 4; player++) {
			if (strategy[playerUp] == "Simple") {
				if (playerUp == dealer) {
					orderUp = players[playerUp]->make_trump(upcard, true, round, orderUpSuit);
				}
				else {
					orderUp = players[playerUp]->make_trump(upcard, false, round, orderUpSuit);
				}	
				if (orderUp == false) {
					cout << *players[playerUp];
					cout << " passes" << endl;
				}
				else {
					cout << *players[playerUp];
					cout << " orders up " << orderUpSuit << endl << endl;
					orderUpPlayer = playerUp;
					if (round == 1) {
						players[dealer]->add_and_discard(upcard);
					}
					player = 4;
					round = 3;
				}
			}
			else if (strategy[playerUp] == "Human") {
				if (playerUp == dealer) {
					orderUp = players[playerUp]->make_trump(upcard, true, round, orderUpSuit);
				}
				else {
					orderUp = players[playerUp]->make_trump(upcard, false, round, orderUpSuit);
				}
				if (orderUp == false) {
					cout << *players[playerUp] << " passes" << endl;
				}
				else {
					cout << *players[playerUp] << " orders up " << orderUpSuit << endl << endl;
					orderUpPlayer = playerUp;
					if (round == 1) {
						players[dealer]->add_and_discard(upcard);
					}
					player = 4;
					round = 3;
				}
			}
			if (playerUp < 3) {
				playerUp++;
			}
			else {
				playerUp = 0;
			}
		}
	}

	return orderUpSuit;

}

Card leadCard(array<Player*, 4> players, int &playerUp, string &trump, array<string, 4> strategy) {

	Card lead_card;
	
	if (strategy[playerUp] == "Simple") {
		lead_card = players[playerUp]->lead_card(trump);
		cout << lead_card << " led by " << *players[playerUp] << endl;
	}
	else if (strategy[playerUp] == "Human") {
		lead_card = players[playerUp]->lead_card(trump);
		cout << lead_card << " led by " << *players[playerUp] << endl;
	}

	return lead_card;

}

Card playCard(array <Player*, 4> players, int &playerUp, string &trump, Card &ledCard, array<string, 4> strategy, int &numTricks1, int &numTricks2) {
	Card play_card;
	array<Card, 4> trick;

	for (int hand = 0; hand < 5; hand++) {
		Card ledCard = leadCard(players, playerUp, trump, strategy);
		trick[playerUp] = ledCard;
		if (playerUp == 3) {
			playerUp = 0;
		}
		else {
			playerUp++;
		}
		for (int player = 0; player < 3; player++) {
			if (strategy[playerUp] == "Simple") {
				play_card = players[playerUp]->play_card(ledCard, trump);
				trick[playerUp] = play_card;
				cout << play_card << " played by " << *players[playerUp] << endl;
			}
			else if (strategy[playerUp] == "Human") {
				play_card = players[playerUp]->play_card(ledCard, trump);
				trick[playerUp] = play_card;
				cout << play_card << " played by " << *players[playerUp] << endl;
			}
			if (playerUp == 3) {
				playerUp = 0;
			}
			else {
				playerUp++;
			}
		}
		int winner = trick_winner(players, trick, trump, ledCard);
		cout << *players[winner] << " takes the trick" << endl << endl;
		if (winner == 0 || winner == 2) {
			numTricks1++;
		}
		else {
			numTricks2++;
		}
		playerUp = winner;
	}
	return play_card;
}


int trick_winner(array<Player*, 4> players, array<Card, 4> trick, string trump, Card ledCard) {

	Card maxCard = Card(Card::RANK_TWO, Card::SUIT_CLUBS);
	int record = 0;

	for (int i = 0; i < 4; i++) {
		if (Card_less(maxCard, trick[i], ledCard, trump)) {
			maxCard = trick[i];
			record = i;
		}
	}

	return record;

}

void hand_score(array<Player*, 4> players, int &orderupPlayer, int &numTricks1, int &numTricks2, int &total1, int &total2) {

	if (numTricks1 > numTricks2) {
		cout << *players[0] << " and " << *players[2] << " win the hand" << endl;
		if (orderupPlayer == 0 || orderupPlayer == 2) {
			if (numTricks1 == 3 || numTricks1 == 4) {
				total1 = total1 + 1;
			}
			else if (numTricks1 == 5) {
				total1 = total1 + 2;
				cout << "march!" << endl;
			}
		}
		else {
			total1 = total1 + 2;
			cout << "euchred!" << endl;
		}
	}
	else if (numTricks2 > numTricks1) {
		cout << *players[1] << " and " << *players[3] << " win the hand" << endl;
		if (orderupPlayer == 1 || orderupPlayer == 3) {
			if (numTricks2 == 3 || numTricks2 == 4) {
				total2 = total2 + 1;
			}
			else if (numTricks2 == 5) {
				total2 = total2 + 2;
				cout << "march!" << endl;
			}
		}
		else {
			total2 = total2 + 2;
			cout << "euchred!" << endl;
		}
	}
}
