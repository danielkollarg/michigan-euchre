#include <iostream>
#include <fstream>
#include <cstdlib>
#include <cassert>
#include <cstring>
#include <string>
#include <array>
#include <vector>
#include <sstream>
#include "Pack.h"

using namespace std;

Pack::Pack() {
	int count = 0;

	for (int i = 0; i < NUM_SUITS; i++) {
		for (int j = 0; j < NUM_RANKS; j++) {
			if (j > 6) {
				Card temp(RANK_NAMES_BY_WEIGHT[j], SUIT_NAMES_BY_WEIGHT[i]);
				cards[count] = temp;
				count++;
			}
		}
	}

}

Pack::Pack(istream& pack_input) {
	string rank;
	string of;
	string suit;

	for (int i = 0; i < PACK_SIZE; i++) {
		pack_input >> rank >> of >> suit;
		Card temp(rank, suit);
		cards[i] = temp;
	}
}

Card Pack::deal_one() {

	if (next < 0 || next > PACK_SIZE) {
		reset();
	}

	Card temp = cards[next];
	next++;
	return temp;
	
}

void Pack::reset() {

	next = 0;

}

void Pack::shuffle() {
	int count2 = 0;

	while (count2 < 7) {
		array <Card, PACK_SIZE / 2> firstHalf;
		array <Card, PACK_SIZE / 2> secondHalf;

		for (int i = 0; i < PACK_SIZE; i++) {
			if (i < PACK_SIZE / 2) {
				firstHalf[i] = cards[i];
			}
			else {
				secondHalf[i - (PACK_SIZE / 2)] = cards[i];
			}
		}

		for (int i = 0; i < PACK_SIZE / 2; i++) {
			cards[i * 2] = secondHalf[i];
			cards[(i * 2) + 1] = firstHalf[i];
		}
		count2++;
	}

	reset();
}

bool Pack::empty() const {
	
	if (next == PACK_SIZE) {
		return true;
	}

	return false;

}