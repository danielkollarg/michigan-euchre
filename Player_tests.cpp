#include "Player.h"
#include "unit_test_framework.h"

#include <iostream>

using namespace std;

TEST(test_player_get_name) {
    Player * alice = Player_factory("Alice", "Simple");
    ASSERT_EQUAL("Alice", alice->get_name());

    delete alice;
}

TEST(test_get_name) {
	Player * dude = Player_factory("Dude", "Simple");
	string name = dude->get_name();
	ASSERT_EQUAL(name, "Dude");

	delete dude;
}

TEST(test_add_card) {
	Player * dude = Player_factory("Dude", "Simple");
	Card two_spades = Card(Card::RANK_TWO, Card::SUIT_SPADES);
	Card king_spades = Card(Card::RANK_KING, Card::SUIT_SPADES);
	Card queen_spades = Card(Card::RANK_QUEEN, Card::SUIT_SPADES);
	Card nine_spades(Card::RANK_NINE, Card::SUIT_SPADES);
	dude->add_card(two_spades);
	dude->add_card(two_spades);
	dude->add_card(two_spades);
	dude->add_card(two_spades);
	dude->add_card(two_spades);

	string trump = Card::SUIT_CLUBS;

	bool orderup = dude->make_trump(nine_spades, false, 1, trump);
	ASSERT_FALSE(orderup);
	ASSERT_EQUAL(trump, Card::SUIT_CLUBS);

	

	delete dude;
}

TEST(test_make_trump) {
	Player * dude = Player_factory("Dude", "Simple");
	Card two_spades = Card(Card::RANK_TWO, Card::SUIT_SPADES);
	Card king_spades = Card(Card::RANK_KING, Card::SUIT_SPADES);
	Card queen_spades = Card(Card::RANK_QUEEN, Card::SUIT_SPADES);
	Card nine_spades(Card::RANK_NINE, Card::SUIT_SPADES);
	dude->add_card(two_spades);
	dude->add_card(two_spades);
	dude->add_card(two_spades);
	dude->add_card(queen_spades);
	dude->add_card(king_spades);

	string trump = Card::SUIT_CLUBS;

	//round one, two face cards of upcard suit
	bool orderup = dude->make_trump(nine_spades, false, 1, trump);
	ASSERT_TRUE(orderup);
	ASSERT_EQUAL(trump, Card::SUIT_SPADES);

	Player * man = Player_factory("Man", "Simple");
	Card jack_clubs = Card(Card::RANK_JACK, Card::SUIT_CLUBS);
	man->add_card(two_spades);
	man->add_card(two_spades);
	man->add_card(two_spades);
	man->add_card(jack_clubs);
	man->add_card(king_spades);

	//round one, left bower and face card of upcard suit
	orderup = man->make_trump(nine_spades, false, 1, trump);
	ASSERT_TRUE(orderup);
	ASSERT_EQUAL(trump, Card::SUIT_SPADES);
	
	Player * woman = Player_factory("Woman", "Simple");
	Card king_clubs = Card(Card::RANK_KING, Card::SUIT_CLUBS);
	woman->add_card(two_spades);
	woman->add_card(two_spades);
	woman->add_card(two_spades);
	woman->add_card(two_spades);
	woman->add_card(king_clubs);
	
	//round 2, has one face card of next suit, clubs is ordered up
	orderup = woman->make_trump(nine_spades, false, 2, trump);
	ASSERT_TRUE(orderup);
	ASSERT_EQUAL(trump, Card::SUIT_CLUBS);

	Player * kid = Player_factory("Kid", "Simple");
	kid->add_card(two_spades);
	kid->add_card(two_spades);
	kid->add_card(two_spades);
	kid->add_card(two_spades);
	kid->add_card(two_spades);

	//round2, is dealer and is forced to order up at the end
	orderup = kid->make_trump(nine_spades, true, 2, trump);
	ASSERT_TRUE(orderup);
	ASSERT_EQUAL(trump, Card::SUIT_CLUBS);

	delete dude;
	delete man;
	delete woman;
	delete kid;

}

TEST(test_add_and_discard) {
	Player * man = Player_factory("Man", "Simple");
	Card two_spades = Card(Card::RANK_TWO, Card::SUIT_SPADES);
	man->add_card(two_spades);
	man->add_card(two_spades);
	man->add_card(two_spades);
	man->add_card(two_spades);
	man->add_card(two_spades);

	Card nine_spades = Card(Card::RANK_NINE, Card::SUIT_SPADES);
	man->add_and_discard(nine_spades);
	
	Card led = man->lead_card(Card::SUIT_CLUBS);
	ASSERT_EQUAL(led, nine_spades);

	Card ten_spades = Card(Card::RANK_TEN, Card::SUIT_SPADES);
	man->add_and_discard(ten_spades);
	led = man->lead_card(Card::SUIT_CLUBS);
	ASSERT_EQUAL(led, ten_spades);

	delete man;
}

TEST(test_lead_card) {
	Player * man = Player_factory("Man", "Simple");
	Card two_spades = Card(Card::RANK_TWO, Card::SUIT_SPADES);
	Card nine_hearts = Card(Card::RANK_NINE, Card::SUIT_HEARTS);
	Card ace_spades = Card(Card::RANK_ACE, Card::SUIT_SPADES);
	Card jack_hearts = Card(Card::RANK_JACK, Card::SUIT_HEARTS);
	man->add_card(two_spades);
	man->add_card(two_spades);
	man->add_card(nine_hearts);
	man->add_card(ace_spades);
	man->add_card(jack_hearts);
	
	Card lead = man->lead_card(Card::SUIT_HEARTS);
	ASSERT_EQUAL(lead, ace_spades);

	Player * dude = Player_factory("Dude", "Simple");
	dude->add_card(nine_hearts);
	dude->add_card(nine_hearts);
	dude->add_card(nine_hearts);
	dude->add_card(nine_hearts);
	dude->add_card(jack_hearts);

	lead = man->lead_card(Card::SUIT_HEARTS);
	ASSERT_EQUAL(lead, jack_hearts);

	//has left bower in hand, trump is hearts
	Player * woman = Player_factory("Woman", "Simple");
	Card jack_diamonds = Card(Card::RANK_JACK, Card::SUIT_DIAMONDS);
	woman->add_card(ace_spades);
	woman->add_card(jack_diamonds);
	woman->add_card(nine_hearts);
	lead = woman->lead_card(Card::SUIT_HEARTS);
	ASSERT_EQUAL(lead, ace_spades);

	Player * kid = Player_factory("Kid", "Simple");
	kid->add_card(nine_hearts);
	kid->add_card(jack_hearts);
	kid->add_card(jack_diamonds);
	lead = kid->lead_card(Card::SUIT_HEARTS);
	ASSERT_EQUAL(lead, jack_hearts);


	delete man;
	delete dude;
	delete woman;

}

TEST(test_play_card) {
	Player * man = Player_factory("Man", "Simple");
	Card nine_hearts(Card::RANK_NINE, Card::SUIT_HEARTS);
	Card jack_hearts(Card::RANK_JACK, Card::SUIT_HEARTS);
	Card ace_clubs(Card::RANK_ACE, Card::SUIT_CLUBS);
	Card king_spades(Card::RANK_KING, Card::SUIT_SPADES);
	Card nine_spades(Card::RANK_NINE, Card::SUIT_SPADES);
	man->add_card(nine_hearts);
	man->add_card(jack_hearts);
	man->add_card(ace_clubs);
	man->add_card(king_spades);
	man->add_card(nine_spades);

	string trump = Card::SUIT_HEARTS;
	Card two_spades = Card(Card::RANK_TWO, Card::SUIT_SPADES);
	Card jack_diamonds = Card(Card::RANK_JACK, Card::SUIT_DIAMONDS);
	Card two_diamonds = Card(Card::RANK_TWO, Card::SUIT_DIAMONDS);

	Card play = man->play_card(two_spades, trump);
	ASSERT_EQUAL(play, king_spades);
	play = man->play_card(two_spades, trump);
	ASSERT_EQUAL(play, nine_spades);
	play = man->play_card(two_spades, trump);
	ASSERT_EQUAL(play, ace_clubs);
	play = man->play_card(two_spades, trump);
	ASSERT_EQUAL(play, nine_hearts);
	play = man->play_card(two_spades, trump);
	ASSERT_EQUAL(play, jack_hearts);

	Player * dude = Player_factory("Dude", "Simple");
	dude->add_card(jack_diamonds);
	dude->add_card(nine_spades);
	dude->add_card(ace_clubs);
	dude->add_card(jack_hearts);
	dude->add_card(king_spades);

	play = dude->play_card(two_diamonds, trump);
	ASSERT_EQUAL(play, nine_spades);
	
	Player * woman = Player_factory("Woman", "Simple");
	woman->add_card(nine_hearts);
	woman->add_card(ace_clubs);
	play = woman->play_card(jack_diamonds, trump);
	ASSERT_EQUAL(play, nine_hearts);

	Player * guy = Player_factory("Guy", "Simple");
	trump = Card::SUIT_SPADES;
	Card nine_clubs = Card(Card::RANK_NINE, Card::SUIT_CLUBS);
	Card ten_clubs = Card(Card::RANK_TEN, Card::SUIT_CLUBS);
	Card queen_diamonds = Card(Card::RANK_QUEEN, Card::SUIT_DIAMONDS);
	Card jack_clubs = Card(Card::RANK_JACK, Card::SUIT_CLUBS);
	Card ace_spades = Card(Card::RANK_ACE, Card::SUIT_SPADES);
	guy->add_card(nine_clubs);
	guy->add_card(ten_clubs);
	guy->add_card(queen_diamonds);
	play = guy->play_card(jack_clubs, trump);
	ASSERT_EQUAL(play, nine_clubs);
	play = guy->play_card(ace_spades, trump);
	ASSERT_EQUAL(play, ten_clubs);
	play = guy->play_card(king_spades, trump);
	ASSERT_EQUAL(play, queen_diamonds);


	delete man;
	delete dude;
	delete woman;
	delete guy;
	

}


TEST_MAIN()
