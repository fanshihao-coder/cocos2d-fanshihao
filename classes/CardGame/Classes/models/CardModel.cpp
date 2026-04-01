#include "CardModel.h"

USING_NS_CC;

CardModel::CardModel(int id, int face, int suit, Vec2 pos)
    : _id(id)
    , _face(face)
    , _suit(suit)
    , _position(pos)
    , _isFaceUp(false)
{
}

ValueMap CardModel::serialize() const
{
    ValueMap data;
    data["id"]      = Value(_id);
    data["face"]    = Value(_face);
    data["suit"]    = Value(_suit);
    data["posX"]    = Value(_position.x);
    data["posY"]    = Value(_position.y);
    data["faceUp"]  = Value(_isFaceUp);
    return data;
}

void CardModel::deserialize(const ValueMap& data)
{
    auto it = data.find("id");
    if (it != data.end()) _id = it->second.asInt();

    it = data.find("face");
    if (it != data.end()) _face = it->second.asInt();

    it = data.find("suit");
    if (it != data.end()) _suit = it->second.asInt();

    float x = 0.0f, y = 0.0f;
    it = data.find("posX");
    if (it != data.end()) x = it->second.asFloat();
    it = data.find("posY");
    if (it != data.end()) y = it->second.asFloat();
    _position = Vec2(x, y);

    it = data.find("faceUp");
    if (it != data.end()) _isFaceUp = it->second.asBool();
}
