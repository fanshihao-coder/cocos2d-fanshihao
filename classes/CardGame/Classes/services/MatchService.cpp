#include "MatchService.h"
#include <cmath>

bool MatchService::canMatch(const CardModel& playfieldCard, const CardModel& trayCard)
{
    // 只有翻开的牌才能参与消除
    if (!playfieldCard.isFaceUp()) return false;

    int diff = std::abs(playfieldCard.getFace() - trayCard.getFace());
    return diff == 1;
}

bool MatchService::isCardOperable(const CardModel& card)
{
    return card.isFaceUp();
}
