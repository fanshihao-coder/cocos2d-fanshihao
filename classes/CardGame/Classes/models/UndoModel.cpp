#include "UndoModel.h"

USING_NS_CC;

UndoModel::UndoModel(UndoType type,
                     int movedCardId,
                     std::shared_ptr<CardModel> prevTrayCard,
                     Vec2 prevCardPos)
    : _type(type)
    , _movedCardId(movedCardId)
    , _prevTrayCard(prevTrayCard)
    , _prevCardPos(prevCardPos)
{
}
