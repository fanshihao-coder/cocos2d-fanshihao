#include "GameModel.h"

USING_NS_CC;

GameModel::GameModel()
    : _currentLevelId(0)
{
}

GameModel::CardPtr GameModel::findPlayfieldCard(int cardId) const
{
    for (const auto& card : _playfieldCards)
    {
        if (card && card->getId() == cardId)
            return card;
    }
    return nullptr;
}

bool GameModel::removePlayfieldCard(int cardId)
{
    for (auto it = _playfieldCards.begin(); it != _playfieldCards.end(); ++it)
    {
        if (*it && (*it)->getId() == cardId)
        {
            _playfieldCards.erase(it);
            return true;
        }
    }
    return false;
}

GameModel::CardPtr GameModel::popStackCard()
{
    if (_stackCards.empty())
        return nullptr;

    CardPtr top = _stackCards.front();
    _stackCards.erase(_stackCards.begin());
    return top;
}

void GameModel::pushStackCard(const CardPtr& card)
{
    _stackCards.insert(_stackCards.begin(), card);
}

ValueMap GameModel::serialize() const
{
    ValueMap data;
    data["levelId"] = Value(_currentLevelId);

    // 序列化主牌区
    ValueVector playfieldArr;
    for (const auto& card : _playfieldCards)
    {
        if (card)
            playfieldArr.push_back(Value(card->serialize()));
    }
    data["playfield"] = Value(playfieldArr);

    // 序列化备用牌堆
    ValueVector stackArr;
    for (const auto& card : _stackCards)
    {
        if (card)
            stackArr.push_back(Value(card->serialize()));
    }
    data["stack"] = Value(stackArr);

    // 序列化手牌顶牌
    if (_trayCard)
        data["tray"] = Value(_trayCard->serialize());

    return data;
}

void GameModel::deserialize(const ValueMap& data)
{
    auto it = data.find("levelId");
    if (it != data.end())
        _currentLevelId = it->second.asInt();

    _playfieldCards.clear();
    int idCounter = 0;

    it = data.find("playfield");
    if (it != data.end() && it->second.getType() == Value::Type::VECTOR)
    {
        for (const auto& v : it->second.asValueVector())
        {
            auto card = std::make_shared<CardModel>(idCounter++, 0, 0, Vec2::ZERO);
            card->deserialize(v.asValueMap());
            _playfieldCards.push_back(card);
        }
    }

    _stackCards.clear();
    it = data.find("stack");
    if (it != data.end() && it->second.getType() == Value::Type::VECTOR)
    {
        for (const auto& v : it->second.asValueVector())
        {
            auto card = std::make_shared<CardModel>(idCounter++, 0, 0, Vec2::ZERO);
            card->deserialize(v.asValueMap());
            _stackCards.push_back(card);
        }
    }

    it = data.find("tray");
    if (it != data.end() && it->second.getType() == Value::Type::MAP)
    {
        _trayCard = std::make_shared<CardModel>(idCounter++, 0, 0, Vec2::ZERO);
        _trayCard->deserialize(it->second.asValueMap());
    }
}
