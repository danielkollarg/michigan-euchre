#include "Card.h"
#include "unit_test_framework.h"
#include <iostream>

using namespace std;


TEST(test_card_ctor) {
    Card c(Card::RANK_ACE, Card::SUIT_HEARTS);
    ASSERT_EQUAL(Card::RANK_ACE, c.get_rank());
    ASSERT_EQUAL(Card::SUIT_HEARTS, c.get_suit());
}

// Add more test cases here

TEST(test_get_rank_suit) {
	Card c(Card::RANK_ACE, Card::SUIT_HEARTS);
	ASSERT_EQUAL(Card::RANK_ACE, c.get_rank());
	ASSERT_EQUAL(Card::SUIT_HEARTS, c.get_suit());
}

TEST(test_is_face) {
	Card c(Card::RANK_ACE, Card::SUIT_HEARTS);
	Card c2(Card::RANK_TEN, Card::SUIT_SPADES);
	Card c3(Card::RANK_KING, Card::SUIT_CLUBS);
	Card c4(Card::RANK_QUEEN, Card::SUIT_CLUBS);
	Card c5(Card::RANK_JACK, Card::SUIT_CLUBS);
	ASSERT_TRUE(c.is_face());
	ASSERT_FALSE(c2.is_face());
	ASSERT_TRUE(c3.is_face());
	ASSERT_TRUE(c4.is_face());
	ASSERT_TRUE(c5.is_face());
}

TEST(test_is_right_bower) {
	Card c(Card::RANK_JACK, Card::SUIT_CLUBS);
	string trump = Card::SUIT_CLUBS;
	ASSERT_TRUE(c.is_right_bower(trump));

	Card c2(Card::RANK_JACK, Card::SUIT_SPADES);
	ASSERT_FALSE(c2.is_right_bower(trump));
}

TEST(test_is_left_bower) {
	Card c(Card::RANK_JACK, Card::SUIT_CLUBS);
	Card c2(Card::RANK_JACK, Card::SUIT_SPADES);
	string trump = Card::SUIT_CLUBS;

	ASSERT_TRUE(c2.is_left_bower(trump));
	ASSERT_FALSE(c.is_left_bower(trump));
}

TEST(test_is_trump) {
	Card c(Card::RANK_JACK, Card::SUIT_CLUBS);
	Card c2(Card::RANK_JACK, Card::SUIT_SPADES);
	string trump = Card::SUIT_CLUBS;

	ASSERT_TRUE(c.is_trump(trump));
	ASSERT_TRUE(c2.is_trump(trump));

}


TEST(test_operator_less) {
	Card c(Card::RANK_ACE, Card::SUIT_CLUBS);
	Card c2(Card::RANK_TEN, Card::SUIT_SPADES);
	Card c3(Card::RANK_ACE, Card::SUIT_DIAMONDS);

	ASSERT_TRUE(c2 < c);
	ASSERT_FALSE(c < c2);
	ASSERT_FALSE(c < c);
	ASSERT_TRUE(c < c3);

}

TEST(test_operator_greater) {
	Card c(Card::RANK_ACE, Card::SUIT_CLUBS);
	Card c2(Card::RANK_TEN, Card::SUIT_SPADES);
	Card c3(Card::RANK_ACE, Card::SUIT_DIAMONDS);

	ASSERT_TRUE(c > c2);
	ASSERT_FALSE(c2 > c);
	ASSERT_FALSE(c > c);
	ASSERT_TRUE(c3 > c);

}

TEST(test_operator_equal) {
	Card c(Card::RANK_ACE, Card::SUIT_CLUBS);
	Card c2(Card::RANK_TEN, Card::SUIT_SPADES);
	Card c3(Card::RANK_ACE, Card::SUIT_DIAMONDS);
	Card c4(Card::RANK_NINE, Card::SUIT_SPADES);

	ASSERT_TRUE(c == c);
	ASSERT_FALSE(c == c2);
	ASSERT_FALSE(c == c3);
	ASSERT_FALSE(c2 == c4);
}

TEST(test_operator_not_equal) {
	Card c(Card::RANK_ACE, Card::SUIT_CLUBS);
	Card c2(Card::RANK_TEN, Card::SUIT_SPADES);
	Card c3(Card::RANK_ACE, Card::SUIT_DIAMONDS);
	Card c4(Card::RANK_NINE, Card::SUIT_SPADES);

	ASSERT_TRUE(c != c2);
	ASSERT_FALSE(c != c);
	ASSERT_TRUE(c3 != c);
	ASSERT_TRUE(c4 != c2);
}

TEST(test_Suit_next) {
	string spades = Card::SUIT_SPADES;
	string clubs = Card::SUIT_CLUBS;
	string diamonds = Card::SUIT_DIAMONDS;
	string hearts = Card::SUIT_HEARTS;

	ASSERT_EQUAL(Suit_next(spades), clubs);
	ASSERT_EQUAL(Suit_next(clubs), spades);
	ASSERT_EQUAL(Suit_next(diamonds), hearts);
	ASSERT_EQUAL(Suit_next(hearts), diamonds);
}

TEST(test_operator_out) {
	Card c(Card::RANK_ACE, Card::SUIT_CLUBS);
	string correct = "Ace of Clubs";

	ostringstream oss;
	operator<<(oss, c);
	
	ASSERT_EQUAL(oss.str(), correct);

}

TEST(test_card_less_1) {
	string trump = Card::SUIT_DIAMONDS;
	Card ace_diamonds(Card::RANK_ACE, Card::SUIT_DIAMONDS);
	Card jack_diamonds(Card::RANK_JACK, Card::SUIT_DIAMONDS);
	Card jack_hearts(Card::RANK_JACK, Card::SUIT_HEARTS);
	Card two_clubs(Card::RANK_TWO, Card::SUIT_CLUBS);

	ASSERT_TRUE(Card_less(ace_diamonds, jack_diamonds, trump));
	ASSERT_TRUE(Card_less(ace_diamonds, jack_hearts, trump));
	ASSERT_TRUE(Card_less(jack_hearts, jack_diamonds, trump));
	ASSERT_FALSE(Card_less(jack_diamonds, jack_hearts, trump));
	ASSERT_TRUE(Card_less(two_clubs, ace_diamonds, trump));

}

TEST(test_card_less_2) {
	string trump = Card::SUIT_DIAMONDS;
	Card led_card(Card::RANK_TEN, Card::SUIT_HEARTS);
	Card ten_hearts(Card::RANK_TEN, Card::SUIT_HEARTS);
	Card jack_diamonds(Card::RANK_JACK, Card::SUIT_DIAMONDS); //right bower
	Card jack_hearts(Card::RANK_JACK, Card::SUIT_HEARTS);//left bower
	Card ten_diamonds(Card::RANK_TEN, Card::SUIT_DIAMONDS);
	Card ace_clubs(Card::RANK_ACE, Card::SUIT_CLUBS);

	ASSERT_TRUE(Card_less(jack_hearts, jack_diamonds, led_card, trump));
	ASSERT_TRUE(Card_less(ace_clubs, ten_hearts, led_card, trump));
	ASSERT_TRUE(Card_less(ten_hearts, ten_diamonds, led_card, trump));
	ASSERT_TRUE(Card_less(ace_clubs, ten_hearts, led_card, trump));

	Card ace_hearts(Card::RANK_ACE, Card::SUIT_HEARTS);
	trump = Card::SUIT_HEARTS;
	ASSERT_TRUE(Card_less(ace_hearts, jack_hearts, led_card, trump));
	ASSERT_TRUE(Card_less(ace_hearts, jack_diamonds, led_card, trump));
	ASSERT_TRUE(Card_less(ace_clubs, ten_hearts, led_card, trump));
	

}


TEST_MAIN()
