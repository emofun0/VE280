#include "card.h"
#include "deck.h"
#include "hand.h"
#include "player.h"
#include "rand.h"
#include <iostream>
#include <string>

using namespace std;

#define MIN_BET 5

void shuffle(Deck &d, Player *p){
    cout << "Shuffling the deck\n";
    int cut;
    for (int i = 0; i < 7; i++){
        cut = get_cut();
        cout << "cut at " << cut << endl;
        d.shuffle(cut);
    }
    p->shuffled(); //tell the player
}

Card deal(Deck &d, Player *p, Hand &h, const string& name, bool is_up) {
    Card c = d.deal();
    if (is_up) { //exposed
        p->expose(c); //let player see the card
        h.addCard(c);
        cout << name << " dealt " << SpotNames[c.spot] << " of " << SuitNames[c.suit] << endl;
    } else {
        h.addCard(c);
    }
    return c;
}

int main(int argc, char* argv[]){
    if (argc != 4) { return -1; }
    else {
        int bankroll = std::stoi(argv[1]), hands = std::stoi(argv[2]); //the input is required
        Player *p;
        if (argv[3][0] == 's') { p = get_Simple(); } else { p = get_Counting(); } //add player
        Deck deck;
        shuffle(deck, p);
        //start
        int thishand = 1; Hand handPlayer, handDealer; Card dealer_first{}, dealer_second{};
        //each loop is a hand
        while (bankroll >= MIN_BET and thishand <= hands) {
            cout << "Hand " << thishand << " bankroll " << bankroll << endl;
            handPlayer.discardAll(); handDealer.discardAll(); //initialize
            if (deck.cardsLeft() < 20) { shuffle(deck,p); }
            int wager = p->bet(bankroll, MIN_BET);
            cout << "Player bets " << wager << endl;
            //deal card
            deal(deck, p, handPlayer, "Player", true); //the initial 4 deals
            dealer_first = deal(deck, p, handDealer, "Dealer", true); //this used by player's draw decision
            deal(deck, p, handPlayer, "Player", true);
            dealer_second = deal(deck, p, handDealer, "Dealer", false); //hole card
            //test natural 21
            if (handPlayer.handValue().count == 21) {
                bankroll += 3 * wager / 2;
                cout << "Player dealt natural 21\n";
                thishand++;//this hand ends
            } else {
                while (p->draw(dealer_first, handPlayer)) { //! the deck might run out here, but it will throw deck empty
                    deal(deck, p, handPlayer, "Player", true);
                }
                if (handPlayer.handValue().count > 21) { //player busts
                    cout << "Player busts\n";
                    bankroll -= wager;
                    thishand++; //this hand ends
                } else {
                    cout << "Player's total is " << handPlayer.handValue().count << endl;
                    //expose hidden card
                    cout << "Dealer's hole card is " << SpotNames[dealer_second.spot] << " of " << SuitNames[dealer_second.suit] << endl;
                    p->expose(dealer_second);
                    //dealer plays
                    while (handDealer.handValue().count < 17) {
                        deal(deck, p, handDealer, "Dealer", true);
                    }
                    cout << "Dealer's total is " << handDealer.handValue().count << endl;
                    if (handDealer.handValue().count > 21) { //dealer busts
                        cout << "Dealer busts\n";
                        bankroll += wager;
                        thishand++; //this hand ends
                    } else { //final comparison
                        if (handPlayer.handValue().count > handDealer.handValue().count) { //player wins
                            cout << "Player wins\n";
                            bankroll += wager;
                            thishand++; //this hand ends
                        } else if (handPlayer.handValue().count < handDealer.handValue().count) { //player loses
                            cout << "Dealer wins\n";
                            bankroll -= wager;
                            thishand++; //this hand ends
                        } else { //push
                            cout << "Push\n";
                            thishand++; //this hand ends
                        }
                    }
                }
            }
        }
        cout << "Player has " << bankroll << " after " << thishand - 1 << " hands\n"; //ending
        return 0;
    }
}