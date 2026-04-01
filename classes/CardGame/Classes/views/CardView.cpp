#include "CardView.h"
#include "../configs/models/CardResConfig.h"
#include "../utils/CardStringUtils.h"
#include "../utils/CardTypes.h"

USING_NS_CC;

CardView* CardView::create(const CardModel* model)
{
    CardView* view = new (std::nothrow) CardView();
    if (view && view->init(model))
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool CardView::init(const CardModel* model)
{
    if (!Node::init())
        return false;

    _cardId        = model->getId();
    _face          = model->getFace();
    _suit          = model->getSuit();
    _clickEnabled  = false;
    _touchListener = nullptr;
    _frontNode     = nullptr;
    _backNode      = nullptr;

    // ---- 背面节点 ----
    _backNode = Node::create();
    {
        auto base = Sprite::create(CardResConfig::getCardBasePath());
        if (base)
        {
            base->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            base->setColor(Color3B(80, 120, 220));   // 蓝色 = 背面
            _backNode->addChild(base);
            _backNode->setContentSize(base->getContentSize());
        }
    }
    _backNode->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    addChild(_backNode, 0);

    // ---- 正面节点 ----
    _frontNode = Node::create();
    {
        auto base = Sprite::create(CardResConfig::getCardBasePath());
        if (base)
        {
            base->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            _frontNode->addChild(base, 0);
            _frontNode->setContentSize(base->getContentSize());
        }

        std::string suitName = CardStringUtils::getSuitName(_suit);
        std::string faceName = CardStringUtils::getResourceFaceName(_face);
        std::string color    = CardStringUtils::getSuitColor(_suit);

        // 大号数字（居中偏上）
        auto bigNum = Sprite::create(
            CardResConfig::getBigNumberPath(color, faceName));
        if (bigNum)
        {
            bigNum->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            bigNum->setPosition(0.0f, 25.0f);
            _frontNode->addChild(bigNum, 1);
        }

        // 花色图标（中央偏下）
        auto suitIcon = Sprite::create(
            CardResConfig::getSuitIconPath(suitName));
        if (suitIcon)
        {
            suitIcon->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            suitIcon->setPosition(0.0f, -58.0f);
            _frontNode->addChild(suitIcon, 1);
        }

        // 左上角小数字
        auto smallNum = Sprite::create(
            CardResConfig::getSmallNumberPath(color, faceName));
        if (smallNum)
        {
            smallNum->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
            smallNum->setPosition(-55.0f, 105.0f);
            _frontNode->addChild(smallNum, 1);
        }
    }
    _frontNode->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    _frontNode->setVisible(false);
    addChild(_frontNode, 1);

    refreshDisplay(model->isFaceUp());
    setupTouchListener();
    return true;
}

void CardView::setupTouchListener()
{
    _touchListener = EventListenerTouchOneByOne::create();
    _touchListener->setSwallowTouches(true);

    _touchListener->onTouchBegan = [this](Touch* touch, Event*) -> bool {
        if (!_clickEnabled) return false;
        Vec2 localPos = this->convertToNodeSpace(touch->getLocation());
        Rect rect(-91.0f, -141.0f, 182.0f, 282.0f);
        return rect.containsPoint(localPos);
    };

    _touchListener->onTouchEnded = [this](Touch*, Event*) {
        if (_onClickCallback)
            _onClickCallback(_cardId);
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(_touchListener, this);
}

void CardView::refreshDisplay(bool faceUp)
{
    if (_frontNode) _frontNode->setVisible(faceUp);
    if (_backNode)  _backNode->setVisible(!faceUp);
}

void CardView::setClickEnabled(bool enabled)
{
    _clickEnabled = enabled;
}

void CardView::playMoveAnimation(const Vec2& targetPos,
                                  float duration,
                                  const std::function<void()>& onComplete)
{
    auto moveTo = MoveTo::create(duration, targetPos);
    if (onComplete)
    {
        auto callFunc = CallFunc::create(onComplete);
        runAction(Sequence::create(moveTo, callFunc, nullptr));
    }
    else
    {
        runAction(moveTo);
    }
}
