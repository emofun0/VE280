#include "hand.h"
#include "iostream"

Hand::Hand() {
    curValue.count = 0;
    curValue.soft = false;
}

void Hand::discardAll() { //same as initializer
    curValue.count = 0;
    curValue.soft = false;
}

void Hand::addCard(Card c) {
    switch (c.spot) {
        case TWO: curValue.count += 2; break;
        case THREE: curValue.count += 3; break;
        case FOUR: curValue.count += 4; break;
        case FIVE: curValue.count += 5; break;
        case SIX: curValue.count += 6; break;
        case SEVEN: curValue.count += 7; break;
        case EIGHT: curValue.count += 8; break;
        case NINE: curValue.count += 9; break;
        case TEN: case JACK: case QUEEN: case KING: curValue.count += 10; break;
        case ACE: //if two or more "ACE"s are drawn, there can be at most one counted as 11
            if (!curValue.soft) {
                curValue.count += 11;
                curValue.soft = true;
            } else {
                curValue.count += 1; //11-10
            } break;
    }
}

HandValue Hand::handValue() const {
    HandValue cnt = {0, false};
    if (curValue.count <= 21) { cnt = curValue; }
    else {
        if (!curValue.soft) { cnt = curValue; }
        else {
            cnt.count = curValue.count - 10;
            cnt.soft = false;
        }
    }
    return cnt;
}
