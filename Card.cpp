#include "Card.h"
#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <string>
#include <array>
#include <vector>
#include <sstream>

using namespace std;

Card::Card()
	:rank(RANK_TWO), suit(SUIT_SPADES) {}


Card::Card(const std::string &rank_in, const std::string &suit_in)
	: rank(rank_in), suit(suit_in) {

	/*bool validRank = false;
	bool validSuit = false;

	for (int cardRank = 0; cardRank < NUM_RANKS; cardRank++) {
		if (rank_in == RANK_NAMES_BY_WEIGHT[cardRank]) {
			validRank = true;
		}
	}
	for (int cardSuit = 0; cardSuit < NUM_SUITS; cardSuit++) {
		if (suit_in == SUIT_NAMES_BY_WEIGHT[cardSuit]) {
			validSuit = true;
		}
	}*/
}

std::string Card::get_rank() const {
	return rank;
}

std::string Card::get_suit() const {
	return suit;
}

std::string Card::get_suit(const std::string &trump) const {

	if (rank == RANK_JACK && get_suit() == Suit_next(trump)) {
		return trump;
	}
	else {
		return suit;
	}
}

bool Card::is_face() const {
	string rank = get_rank();

	if ((rank == RANK_JACK) || (rank == RANK_QUEEN) || (rank == RANK_KING) || (rank == RANK_ACE)) {
		return true;
	}
	return false;
}

bool Card::is_right_bower(const std::string &trump) const {
	if (get_suit() == trump && get_rank() == RANK_JACK) {
		return true;
	}
	return false;
}

bool Card::is_left_bower(const std::string &trump) const {
	if (get_suit() == Suit_next(trump) && get_rank() == RANK_JACK) {
		return true;
	}
	return false;
}

bool Card::is_trump(const std::string &trump) const {

	if (get_suit() == trump || is_left_bower(trump)) {
		return true;
	}
	return false;
}

bool operator<(const Card &lhs, const Card &rhs) {
	int count1 = 0;
	int count2 = 0;
	string lhsRank = lhs.get_rank();
	string rhsRank = rhs.get_rank();

	for (int i = 0; i < NUM_RANKS; i++) {
		if (lhsRank == RANK_NAMES_BY_WEIGHT[i]) {
			count1 = i;
		}
		if (rhsRank == RANK_NAMES_BY_WEIGHT[i]) {
			count2 = i;
		}
	}

	if (count1 < count2) {
		return true;
	}
	else if (count1 > count2) {
		return false;
	}

	string lhsSuit = lhs.get_suit();
	string rhsSuit = rhs.get_suit();

	for (int i = 0; i < NUM_SUITS; i++) {
		if (lhsSuit == SUIT_NAMES_BY_WEIGHT[i]) {
			count1 = i;
		}
		if (rhsSuit == SUIT_NAMES_BY_WEIGHT[i]) {
			count2 = i;
		}
	}

	if (count1 < count2) {
		return true;
	}
	else if (count1 > count2) {
		return false;
	}

	return false;


	/*if (lhs.get_rank() < rhs.get_rank()) {
		return true;
	}
	else if (lhs.get_suit() == rhs.get_suit()) {
		if (lhs.get_rank() < rhs.get_rank()) {
			return true;
		}
	}
	return false;*/
}

bool operator>(const Card &lhs, const Card &rhs) {
	int count1 = 0;
	int count2 = 0;
	string lhsRank = lhs.get_rank();
	string rhsRank = rhs.get_rank();

	for (int i = 0; i < NUM_RANKS; i++) {
		if (lhsRank == RANK_NAMES_BY_WEIGHT[i]) {
			count1 = i;
		}
		if (rhsRank == RANK_NAMES_BY_WEIGHT[i]) {
			count2 = i;
		}
	}

	if (count1 > count2) {
		return true;
	}
	else if (count1 < count2) {
		return false;
	}

	string lhsSuit = lhs.get_suit();
	string rhsSuit = rhs.get_suit();

	for (int i = 0; i < NUM_SUITS; i++) {
		if (lhsSuit == SUIT_NAMES_BY_WEIGHT[i]) {
			count1 = i;
		}
		if (rhsSuit == SUIT_NAMES_BY_WEIGHT[i]) {
			count2 = i;
		}
	}

	if (count1 > count2) {
		return true;
	}
	else if (count1 < count2) {
		return false;
	}

	return false;


	/*if (lhs.get_suit() > rhs.get_suit()) {
		return true;
	}
	else if (lhs.get_suit() == rhs.get_suit()) {
		if (lhs.get_rank() < rhs.get_rank()) {
			return true;
		}
	}
	return false;*/
}

bool operator==(const Card &lhs, const Card &rhs) {

	/*if ((lhs.get_suit() == rhs.get_suit()) && (lhs.get_rank() == rhs.get_rank())) {
		return true;
	}
	return false;*/

	return ((lhs.get_suit() == rhs.get_suit()) && (lhs.get_rank() == rhs.get_rank()));

}

bool operator!=(const Card &lhs, const Card &rhs) {

	/*if ((lhs.get_suit() != rhs.get_suit()) || (lhs.get_rank() != rhs.get_rank())) {
		return true;
	}
	return false;*/

	return ((lhs.get_suit() != rhs.get_suit()) || (lhs.get_rank() != rhs.get_rank()));

}

std::string Suit_next(const std::string &suit) {
	if (suit == Card::SUIT_SPADES) {
		return Card::SUIT_CLUBS;
	}
	else if (suit == Card::SUIT_CLUBS) {
		return Card::SUIT_SPADES;
	}
	else if (suit == Card::SUIT_DIAMONDS) {
		return Card::SUIT_HEARTS;
	}
	else if (suit == Card::SUIT_HEARTS) {
		return Card::SUIT_DIAMONDS;
	}
	
	return suit;
	
	/*for (int i = 0; i < NUM_SUITS; i++) {
		if (suit == SUIT_NAMES_BY_WEIGHT[NUM_SUITS - 1]) {
			return SUIT_NAMES_BY_WEIGHT[0];
		}
		else if (suit == SUIT_NAMES_BY_WEIGHT[i]) {
			return SUIT_NAMES_BY_WEIGHT[i + 1];
		}
	}
	return suit;*/
}

std::ostream & operator <<(std::ostream &os, const Card & card) {

	os << card.get_rank() << " of " << card.get_suit();
	return os;
}

bool Card_less(const Card &a, const Card &b, const std::string &trump) {

	if (b.is_right_bower(trump)) {
		return true;
	}
	else if (a.is_right_bower(trump)) {
		return false;
	}
	else if (b.is_left_bower(trump)) {
		return true;
	}
	else if (a.is_left_bower(trump)) {
		return false;
	}

	string aSuit = a.get_suit();
	string bSuit = b.get_suit();

	if (aSuit == trump && bSuit != trump) {
		return false;
	}
	else if (aSuit != trump && bSuit == trump) {
		return true;
	}

	if (operator<(a, b)) {
		return true;
	}
	else {
		return false;
	}
	
	return false;

}

bool Card_less(const Card &a, const Card &b, const Card & led_card, const std::string &trump) {
	//first checks if they are bowers
	if (b.is_right_bower(trump)) {
		return true;
	}
	else if (a.is_right_bower(trump)) {
		return false;
	}
	else if (b.is_left_bower(trump)) {
		return true;
	}
	else if (a.is_left_bower(trump)) {
		return false;
	}

	//then checks if either of the cards are of the trump suit or led suit
	string aSuit = a.get_suit();
	string bSuit = b.get_suit();
	string ledSuit = led_card.get_suit();

	if (aSuit == trump && bSuit != trump) {
		return false;
	}
	else if (aSuit != trump && bSuit == trump) {
		return true;
	}
	else if (aSuit == ledSuit && bSuit != ledSuit) {
		return false;
	}
	else if (aSuit != ledSuit && bSuit == ledSuit) {
		return true;
	}

	//if neither are of trump or led card suit, simply checks which one has higher value
	 
	if (operator<(a, b)) {
		return true;
	}
	else {
		return false;
	}

	return false;

}
