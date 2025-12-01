#include "Pack.h"
#include "unit_test_framework.h"

#include <iostream>

using namespace std;

TEST(test_pack_default_ctor) {
    Pack pack;
    Card first = pack.deal_one();
    ASSERT_EQUAL(Card::RANK_NINE, first.get_rank());
    ASSERT_EQUAL(Card::SUIT_SPADES, first.get_suit());
}

// Add more tests here

TEST(test_pack_default) {
	Pack pack;
	Card first = pack.deal_one();
	for (int i = 0; i < 22; i++) {
		pack.deal_one();
	}
	Card last = pack.deal_one();
	ASSERT_EQUAL(Card::RANK_NINE, first.get_rank());
	ASSERT_EQUAL(Card::SUIT_SPADES, first.get_suit());
	ASSERT_EQUAL(Card::RANK_ACE, last.get_rank());
	ASSERT_EQUAL(Card::SUIT_DIAMONDS, last.get_suit());
}

TEST(test_pact_custom) {
	string pack;

	pack = "Nine of Spades\n";
	pack = pack + "Ten of Spades\n";
	pack = pack + "Jack of Spades\n";
	pack = pack + "Queen of Spades\n";
	pack = pack + "King of Spades\n";
	pack = pack + "Ace of Spades\n";
	pack = pack + "Nine of Hearts\n";
	pack = pack + "Ten of Hearts\n";
	pack = pack + "Jack of Hearts\n";
	pack = pack + "Queen of Hearts\n";
	pack = pack + "King of Hearts\n";
	pack = pack + "Ace of Hearts\n";
	pack = pack + "Nine of Clubs\n";
	pack = pack + "Ten of Clubs\n";
	pack = pack + "Jack of Clubs\n";
	pack = pack + "Queen of Clubs\n";
	pack = pack + "King of Clubs\n";
	pack = pack + "Ace of Clubs\n";
	pack = pack + "Nine of Diamonds\n";
	pack = pack + "Ten of Diamonds\n";
	pack = pack + "Jack of Diamonds\n";
	pack = pack + "Queen of Diamonds\n";
	pack = pack + "King of Diamonds\n";
	pack = pack + "Ace of Diamonds\n";

	istringstream ins(pack);

	Pack p(ins);

	Card first = p.deal_one();
	ASSERT_EQUAL(Card::RANK_NINE, first.get_rank());
	ASSERT_EQUAL(Card::SUIT_SPADES, first.get_suit());

	for (int i = 0; i < 22; i++) {
		p.deal_one();
	}

	Card last = p.deal_one();
	ASSERT_EQUAL(Card::RANK_ACE, last.get_rank());
	ASSERT_EQUAL(Card::SUIT_DIAMONDS, last.get_suit());
		
}

TEST(test_reset) {
	Pack pack;
	pack.deal_one();
	pack.deal_one();
	pack.reset();

	Card first = pack.deal_one();
	ASSERT_EQUAL(Card::RANK_NINE, first.get_rank());
	ASSERT_EQUAL(Card::SUIT_SPADES, first.get_suit());

}

TEST(test_shuffle) {
	Pack pack;
	pack.shuffle();

	Card first = pack.deal_one();
	ASSERT_EQUAL(Card::RANK_KING, first.get_rank());
	ASSERT_EQUAL(Card::SUIT_CLUBS, first.get_suit());
}

TEST(test_empty) {
	Pack pack;
	for (int i = 0; i < 24; i++) {
		pack.deal_one();
	}
	ASSERT_TRUE(pack.empty());
}




TEST_MAIN()
