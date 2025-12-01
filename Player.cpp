#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <string>
#include <array>
#include <vector>
#include <sstream>
#include <algorithm>
#include "Player.h"

using namespace std;

//Simple
class Simple : public Player {
public:

	Simple(string name_in);

	Simple(string name_in, vector<Card> hand_in);

	virtual const string & get_name() const;

	virtual void add_card(const Card &c);

	virtual bool make_trump(const Card &upcard, bool is_dealer,
		int round, std::string &order_up_suit) const;

	virtual void add_and_discard(const Card &upcard);

	virtual Card lead_card(const std::string &trump);

	virtual Card play_card(const Card &led_card, const std::string &trump);

private:

	string name;
	//need variable that represents the hand of the player
	vector<Card> hand;

};

class Human : public Player {
public:

	Human(string name_in);

	Human(string name_in, vector<Card> hand_in);

	virtual const std::string & get_name() const;

	virtual void add_card(const Card &c);

	virtual bool make_trump(const Card &upcard, bool is_dealer,
		int round, std::string &order_up_suit) const;

	virtual void add_and_discard(const Card &upcard);

	virtual Card lead_card(const std::string &trump);

	virtual Card play_card(const Card &led_card, const std::string &trump);

private:
	string name;
	//need variable that represents the hand of the player
	vector<Card> hand;
};


Simple::Simple(string name_in)
	: name(name_in) {}

Simple::Simple(string name_in, vector<Card> hand_in)
	: name(name_in), hand(hand_in) {}

const string & Simple::get_name() const {
	return name;
}

void Simple::add_card(const Card &c) {
	int size = hand.size();
	if (size < MAX_HAND_SIZE) {
		hand.push_back(c);
	}
}

bool Simple::make_trump(const Card &upcard, bool is_dealer, int round, string &order_up_suit) const {
	int size = hand.size();
	int count = 0;
	string upcardSuit = upcard.get_suit();
	string sameColor = Suit_next(upcardSuit);
	

	if (round == 1) {
		for (int i = 0; i < size; i++) {
			string suit = hand[i].get_suit();
			string rank = hand[i].get_rank();
			if (suit == upcardSuit && hand[i].is_face()) {
				count++;
			}
			else if (suit == sameColor && rank == Card::RANK_JACK) {
				count++;
			}
		}
	}
	else {
		for (int i = 0; i < size; i++) {
			string suit = hand[i].get_suit();
			string rank = hand[i].get_rank();
			if (suit == sameColor && hand[i].is_face()) {
				count++;
			}
			else if (suit == upcardSuit && rank == Card::RANK_JACK) {
				count++;
			}
		}
	}


	if (round == 1 && count > 1) {
		order_up_suit = upcardSuit;
		return true;
	}
	else if (round == 2 && count > 0) {
		order_up_suit = sameColor;
		return true;
	}
	else if (round == 2 && is_dealer) {
		order_up_suit = sameColor;
		return true;
	}
	//does not add/discard upcard for dealer if round one

	return false;

}

void Simple::add_and_discard(const Card &upcard) {
	int size = hand.size();
	int record = 0;
	string trump = upcard.get_suit();
	Card min = upcard;

	for (int i = 0; i < size; i++) {
		if (Card_less(hand[i], min, trump)) {
			min = hand[i];
			record = i;
		}
	}

	//replaces lowest card with upcard, or does nothing and leaves upcard out of hand
	if (operator!=(min, upcard)) {
		hand[record] = upcard;
	}
}

Card Simple::lead_card(const string &trump) {
	Card temp;
	int size = hand.size();
	int record = -1;
	string sameColor = Suit_next(trump);

	for (int i = 0; i < size; i++) {
		//string suit = hand[i].get_suit();
		//string rank = hand[i].get_rank();
		//makes sure card is not of trump suit, including left bower
		if (!(hand[i].is_trump(trump)) && !(hand[i].is_left_bower(trump))) {
			if (operator>(hand[i], temp)) {
				temp = hand[i];
				record = i;
			}
		}
	}

	//considers if temp has changed cards, if not means all cards are of trump suit
	if (record != -1) {
		//remove card from hand
		hand.erase(hand.begin() + record);
		return temp;
	}
	//if all cards are of trump suit, determines highest trump card
	else {
		for (int i = 0; i < size; i++) {
			if (Card_less(temp, hand[i], trump)) {
				temp = hand[i];
				record = i;
			}
		}
		//removes card from hand and returns removed card
		//need actual language to be printed through driver
		hand.erase(hand.begin() + record);
		return temp;
	}

}

Card Simple::play_card(const Card &led_card, const string &trump) {
	int size = hand.size();
	Card temp = Card(Card::RANK_TWO, Card::SUIT_CLUBS);
	string suitLedCard;
	string suitLedCard1;
	if (led_card.is_left_bower(trump)) {
		suitLedCard = trump;
	}
	else {
		suitLedCard = led_card.get_suit();
	}
	int record = -1;

	for (int i = 0; i < size; i++) {
		string suit = hand[i].get_suit();
		//considers cards that are of the same suit first
		if (suit != trump && (!hand[i].is_left_bower(trump))) {
			if (suit == suitLedCard) {
				if (operator>(hand[i], temp)) {
					temp = hand[i];
					record = i;
				}
			}
		}
		else {
			if ((suit == suitLedCard && (!hand[i].is_left_bower(trump))) || (hand[i].is_left_bower(trump) && Suit_next(suit) == suitLedCard)) {
				if (Card_less(temp, hand[i], trump)) {
					temp = hand[i];
					record = i;
				}
			}

		}
	}
	
	//if hand has a card with same suit as led card, plays that card
	if (record != -1) {
		hand.erase(hand.begin() + record);
		return temp;
	}
	//if not, plays lowest card
	else {
		temp = Card(Card::RANK_JACK, trump);
		for (int i = 0; i < size; i++) {
			if (Card_less(hand[i], temp, trump)) {
				temp = hand[i];
				record = i;
			}
		}
		hand.erase(hand.begin() + record);
		return temp;
	}

}


//Human

Human::Human(string name_in)
	: name(name_in) {}

Human::Human(string name_in, vector<Card> hand_in)
	: name(name_in), hand(hand_in) {}

const string & Human::get_name() const {
	return name;
}

void Human::add_card(const Card  &c) {
	int size = hand.size();

	if (size < MAX_HAND_SIZE) {
		hand.push_back(c);
	}
}

bool Human::make_trump(const Card &upcard, bool is_dealer, int round, string &order_up_suit) const {
	//does not sort hand before this function
	vector<Card> temp = hand;

	sort(temp.begin(), temp.end());
	int size = hand.size();
	string upCardSuit = upcard.get_suit();
	string sameColor = Suit_next(upCardSuit);
	
	//prints out hand
	for (int i = 0; i < size; i++) {
		cout << "Human player " << name << "'s hand: [" << i << "] ";
		operator<<(cout, temp[i]);
		cout << endl;
	}

	string answer;
	cout << "Human player " << name << ", please enter a suit, or \"pass\":";
	cin >> answer;
	cout << endl;

	
	//does not prompt dealer to add and discard during round one
	if (answer != "pass") {
		order_up_suit = answer;
		return true;
	}
	else {
		return false;
	}
	return false;
}

void Human::add_and_discard(const Card &upcard) {
	//prints out hand
	sort(hand.begin(), hand.end());
	int size = hand.size();
	for (int i = 0; i < size; i++) {
		cout << "Human player " << name << "'s hand: [" << i << "] ";
		operator<<(cout, hand[i]);
		cout << endl;
	}
	//asks which card player wants to discard
	cout << "Discard upcard: [-1]" << endl;
	cout << "Human player " << name << ", please select a card to discard: ";

	int answer;
	cin >> answer;
	//replaces selected card with upcard
	if (answer != -1) {
		hand[answer] = upcard;
	}
	cout << endl;
}

Card Human::lead_card(const string &trump) {
	//prints out hand
	sort(hand.begin(), hand.end());
	int size = hand.size();
	for (int i = 0; i < size; i++) {
		cout << "Human player " << name << "'s hand: [" << i << "] ";
		operator<<(cout, hand[i]);
		cout << endl;
	}

	cout << "Human player " << name << ", please select a card:";
	int answer;
	cin >> answer;
	cout << endl;

	Card temp = hand[answer];

	hand.erase(hand.begin() + answer); //removes card from hand
	return temp;
	
}

Card Human::play_card(const Card &led_card, const string &trump) {
	//prints out hand
	sort(hand.begin(), hand.end());
	int size = hand.size();
	for (int i = 0; i < size; i++) {
		cout << "Human player " << name << "'s hand: [" << i << "] ";
		operator<<(cout, hand[i]);
		cout << endl;
	}

	cout << "Human player " << name << ", please select a card:";
	int answer;
	cin >> answer;
	cout << endl;

	Card temp = hand[answer];

	hand.erase(hand.begin() + answer); //removes card from hand
	return temp;
	
}

//extra functions

Player * Player_factory(const string &name, const string &strategy) {
	
	if (strategy == "Simple") {
		return new Simple(name); //does not set the hand
	}
	if (strategy == "Human") {
		return new Human(name); //does not set the hand
	}

	return new Simple(name);
	//make sure to delete each player after game is over
}

ostream & operator<<(ostream &os, const Player &p) {
	
	string name = p.get_name();

	os << name;
	return os;
}