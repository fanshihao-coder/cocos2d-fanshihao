#include "CardStringUtils.h"
#include "CardTypes.h"

std::string CardStringUtils::getSuitName(int suit)
{
    switch (suit)
    {
        case CST_CLUBS:    return "clubs";
        case CST_DIAMONDS: return "diamonds";
        case CST_HEARTS:   return "hearts";
        case CST_SPADES:   return "spades";
        default:           return "none";
    }
}

std::string CardStringUtils::getFaceName(int face)
{
    switch (face)
    {
        case CFT_ACE:   return "ace";
        case CFT_TWO:   return "2";
        case CFT_THREE: return "3";
        case CFT_FOUR:  return "4";
        case CFT_FIVE:  return "5";
        case CFT_SIX:   return "6";
        case CFT_SEVEN: return "7";
        case CFT_EIGHT: return "8";
        case CFT_NINE:  return "9";
        case CFT_TEN:   return "10";
        case CFT_JACK:  return "jack";
        case CFT_QUEEN: return "queen";
        case CFT_KING:  return "king";
        default:        return "none";
    }
}

std::string CardStringUtils::getCardImageName(int suit, int face)
{
    return getSuitName(suit) + "_" + getFaceName(face);
}

std::string CardStringUtils::getSuitColor(int suit)
{
    switch (suit)
    {
        case CST_DIAMONDS: return "red";
        case CST_HEARTS:   return "red";
        case CST_CLUBS:    return "black";
        case CST_SPADES:   return "black";
        default:           return "black";
    }
}

std::string CardStringUtils::getResourceFaceName(int face)
{
    switch (face)
    {
        case CFT_ACE:   return "A";
        case CFT_TWO:   return "2";
        case CFT_THREE: return "3";
        case CFT_FOUR:  return "4";
        case CFT_FIVE:  return "5";
        case CFT_SIX:   return "6";
        case CFT_SEVEN: return "7";
        case CFT_EIGHT: return "8";
        case CFT_NINE:  return "9";
        case CFT_TEN:   return "10";
        case CFT_JACK:  return "J";
        case CFT_QUEEN: return "Q";
        case CFT_KING:  return "K";
        default:        return "A";
    }
}
