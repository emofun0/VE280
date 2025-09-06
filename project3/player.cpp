#include "player.h"
//#include "iostream"
class Simple_Player : public Player {
public:
    Simple_Player() = default;

    int bet(unsigned int bankroll, unsigned int minimum) override {
        if (bankroll < minimum) { return 0; }
        else { return int(minimum); }
    }

    bool draw(Card dealer, const Hand &player) override {
        if (!player.handValue().soft) {
            if (player.handValue().count <= 11) { return true; }
            else if (player.handValue().count == 12) {
                return !(dealer.spot == FOUR or dealer.spot == FIVE or dealer.spot == SIX);
            } else if (player.handValue().count >= 13 and player.handValue().count <= 16) {
                return !(dealer.spot >= TWO and dealer.spot <= SIX);
            } else { return false; } //>=17
        } else {
            if (player.handValue().count <= 17) { return true; }
            else if (player.handValue().count == 18) {
                return !(dealer.spot == TWO or dealer.spot == SEVEN or dealer.spot == EIGHT);
            } else { return false; } //>=19
        }
    }

    void expose(Card c) override {}

    void shuffled() override {}
};


class Counting_Player : public Player {
public:
    int count;

    Counting_Player() { //initialize count
        count = 0;
    }

    void expose(Card c) override {
        if (c.spot >= TEN and c.spot <= ACE) { count--; }
        else if (c.spot >= TWO and c.spot <= SIX) { count++; }
        //std::cout << "counting is " << count << std::endl;
    }

    void shuffled() override {
        count = 0;
    }

    int bet(unsigned int bankroll, unsigned int minimum) override {
        if (bankroll < minimum) { return 0; }
        else if (bankroll < 2 * minimum){ return int(minimum); }
        else {
            if (count >= 2) { return 2 * int(minimum); }
            else { return int(minimum); }
        }
    }

    bool draw(Card dealer, const Hand &player) override { //same with simple player
        if (!player.handValue().soft) {
            if (player.handValue().count <= 11) { return true; }
            else if (player.handValue().count == 12) {
                return !(dealer.spot == FOUR or dealer.spot == FIVE or dealer.spot == SIX);
            } else if (player.handValue().count >= 13 and player.handValue().count <= 16) {
                return !(dealer.spot >= TWO and dealer.spot <= SIX);
            } else { return false; } //>=17
        } else {
            if (player.handValue().count <= 17) { return true; }
            else if (player.handValue().count == 18) {
                return !(dealer.spot == TWO or dealer.spot == SEVEN or dealer.spot == EIGHT);
            } else { return false; } //>=19
        }
    }
};

extern Player *get_Simple() { static Simple_Player ps; return &ps; }
extern Player *get_Counting() { static Counting_Player pc; return &pc; }
