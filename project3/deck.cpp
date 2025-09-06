#include "deck.h"

Deck::Deck() {
    auto suitName = SPADES;
    for (int i = 0; i < 4; i++){ //initialize deck[52]
        if (i == 0) { suitName = SPADES; }
        else if (i == 1) { suitName = HEARTS; }
        else if (i == 2) { suitName = CLUBS; }
        else { suitName = DIAMONDS; }

        deck[0 + 13 * i].spot = TWO; deck[0 + 13 * i].suit = suitName;
        deck[1 + 13 * i].spot = THREE; deck[1 + 13 * i].suit = suitName;
        deck[2 + 13 * i].spot = FOUR; deck[2 + 13 * i].suit = suitName;
        deck[3 + 13 * i].spot = FIVE; deck[3 + 13 * i].suit = suitName;
        deck[4 + 13 * i].spot = SIX; deck[4 + 13 * i].suit = suitName;
        deck[5 + 13 * i].spot = SEVEN; deck[5 + 13 * i].suit = suitName;
        deck[6 + 13 * i].spot = EIGHT; deck[6 + 13 * i].suit = suitName;
        deck[7 + 13 * i].spot = NINE; deck[7 + 13 * i].suit = suitName;
        deck[8 + 13 * i].spot = TEN; deck[8 + 13 * i].suit = suitName;
        deck[9 + 13 * i].spot = JACK; deck[9 + 13 * i].suit = suitName;
        deck[10 + 13 * i].spot = QUEEN; deck[10 + 13 * i].suit = suitName;
        deck[11 + 13 * i].spot = KING; deck[11 + 13 * i].suit = suitName;
        deck[12 + 13 * i].spot = ACE; deck[12 + 13 * i].suit = suitName;
    }
    next = 0; //initialize next
}

void Deck::reset() { //same with Deck, as no information is conserved in a reset process
    auto suitName = SPADES;
    for (int i = 0; i < 4; i++){
        if (i == 0) { suitName = SPADES; }
        else if (i == 1) { suitName = HEARTS; }
        else if (i == 2) { suitName = CLUBS; }
        else { suitName = DIAMONDS; }

        deck[0 + 13 * i].spot = TWO; deck[0 + 13 * i].suit = suitName;
        deck[1 + 13 * i].spot = THREE; deck[1 + 13 * i].suit = suitName;
        deck[2 + 13 * i].spot = FOUR; deck[2 + 13 * i].suit = suitName;
        deck[3 + 13 * i].spot = FIVE; deck[3 + 13 * i].suit = suitName;
        deck[4 + 13 * i].spot = SIX; deck[4 + 13 * i].suit = suitName;
        deck[5 + 13 * i].spot = SEVEN; deck[5 + 13 * i].suit = suitName;
        deck[6 + 13 * i].spot = EIGHT; deck[6 + 13 * i].suit = suitName;
        deck[7 + 13 * i].spot = NINE; deck[7 + 13 * i].suit = suitName;
        deck[8 + 13 * i].spot = TEN; deck[8 + 13 * i].suit = suitName;
        deck[9 + 13 * i].spot = JACK; deck[9 + 13 * i].suit = suitName;
        deck[10 + 13 * i].spot = QUEEN; deck[10 + 13 * i].suit = suitName;
        deck[11 + 13 * i].spot = KING; deck[11 + 13 * i].suit = suitName;
        deck[12 + 13 * i].spot = ACE; deck[12 + 13 * i].suit = suitName;
    }
    next = 0;
}

void Deck::shuffle(int n) {
    if (n < 0 or n > DeckSize) { return; } else {
        next = 0; //reset deal memory
        Card leftSubDeck[n]; Card rightSubDeck[DeckSize - n];
        for (int i = 0; i < DeckSize; i++){ //divide two sub decks
            if (i < n) {leftSubDeck[i] = deck[i];} else {rightSubDeck[i - n] = deck[i];}
        }
        int leftPtr = 0, rightPtr = 0;
        while (true) { //deal one by one
            if (leftPtr + rightPtr > DeckSize - 1) { break; }
            else if (leftPtr >= n) {deck[leftPtr + rightPtr] = rightSubDeck[rightPtr]; rightPtr++; }
            else if (rightPtr >= DeckSize - n) {deck[leftPtr + rightPtr] = leftSubDeck[leftPtr]; leftPtr++; }
            else {
                if (leftPtr >= rightPtr) { deck[leftPtr + rightPtr] = rightSubDeck[rightPtr]; rightPtr++; }
                else { deck[leftPtr + rightPtr] = leftSubDeck[leftPtr]; leftPtr++; }
            }
        }
    }
}

Card Deck::deal() {
    next++;
    if (cardsLeft() < 0){
        DeckEmpty noCard;
        throw noCard; //every deal should be inside "try...catch (DeckEmpty)..."
    }
    return deck[next - 1];
}

int Deck::cardsLeft() {
    return DeckSize - next;
}
