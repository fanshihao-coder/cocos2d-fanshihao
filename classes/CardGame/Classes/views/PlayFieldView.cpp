#include "PlayFieldView.h"
#include "../utils/CardTypes.h"

USING_NS_CC;

PlayFieldView* PlayFieldView::create()
{
    PlayFieldView* view = new (std::nothrow) PlayFieldView();
    if (view && view->init())
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool PlayFieldView::init()
{
    if (!Node::init())
        return false;

    this->setContentSize(Size(GameConstants::kPlayfieldWidth,
                              GameConstants::kPlayfieldHeight));
    return true;
}

void PlayFieldView::initCards(const std::vector<std::shared_ptr<CardModel>>& cards)
{
    // 清除旧视图
    for (auto& pair : _cardViewMap)
    {
        if (pair.second)
            pair.second->removeFromParent();
    }
    _cardViewMap.clear();

    for (const auto& model : cards)
    {
        if (!model) continue;

        auto cardView = CardView::create(model.get());
        if (!cardView) continue;

        cardView->setPosition(model->getPosition());
        cardView->refreshDisplay(model->isFaceUp());
        cardView->setClickEnabled(model->isFaceUp());

        // 注册点击回调
        cardView->setOnClickCallback([this](int cardId) {
            if (_onCardClickCallback)
                _onCardClickCallback(cardId);
        });

        addChild(cardView, 1);
        _cardViewMap[model->getId()] = cardView;
    }
}

void PlayFieldView::refreshCard(int cardId, bool faceUp)
{
    auto it = _cardViewMap.find(cardId);
    if (it != _cardViewMap.end() && it->second)
        it->second->refreshDisplay(faceUp);
}

void PlayFieldView::setCardClickEnabled(int cardId, bool enabled)
{
    auto it = _cardViewMap.find(cardId);
    if (it != _cardViewMap.end() && it->second)
        it->second->setClickEnabled(enabled);
}

void PlayFieldView::playCardMoveAnimation(int cardId,
                                          const Vec2& targetPos,
                                          const std::function<void()>& onComplete)
{
    auto it = _cardViewMap.find(cardId);
    if (it == _cardViewMap.end() || !it->second) return;

    // 将目标世界坐标转换为本地坐标
    Vec2 localTarget = this->convertToNodeSpace(targetPos);
    it->second->playMoveAnimation(localTarget,
                                  GameConstants::kCardMoveDuration,
                                  onComplete);
}

void PlayFieldView::removeCard(int cardId)
{
    auto it = _cardViewMap.find(cardId);
    if (it != _cardViewMap.end() && it->second)
    {
        it->second->removeFromParent();
        _cardViewMap.erase(it);
    }
}

void PlayFieldView::restoreCard(CardView* cardView, const Vec2& worldPos)
{
    if (!cardView) return;

    Vec2 localPos = this->convertToNodeSpace(worldPos);
    cardView->setPosition(localPos);
    addChild(cardView, 1);
    _cardViewMap[cardView->getCardId()] = cardView;
}

CardView* PlayFieldView::getCardView(int cardId) const
{
    auto it = _cardViewMap.find(cardId);
    if (it != _cardViewMap.end())
        return it->second;
    return nullptr;
}
