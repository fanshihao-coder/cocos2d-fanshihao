#include "StackView.h"
#include "../configs/models/CardResConfig.h"
#include "../utils/CardTypes.h"

USING_NS_CC;

StackView* StackView::create()
{
    StackView* view = new (std::nothrow) StackView();
    if (view && view->init())
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool StackView::init()
{
    if (!Node::init())
        return false;

    this->setContentSize(Size(GameConstants::kStackAreaWidth,
                              GameConstants::kStackAreaHeight));

    // 备用牌堆背面图片（蓝色着色表示背面）
    _stackSprite = Sprite::create(CardResConfig::getCardBackPath());
    if (!_stackSprite)
        _stackSprite = Sprite::create();
    _stackSprite->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    _stackSprite->setColor(Color3B(80, 120, 220));  // 蓝色 = 背面
    _stackSprite->setPosition(GameConstants::kStackPositionX,
                              GameConstants::kStackPositionY - (GameConstants::kDesignHeight - GameConstants::kStackAreaHeight));
    addChild(_stackSprite, 1);

    // 备用牌数量标签
    _stackCountLabel = Label::createWithSystemFont("0", "Arial", 28);
    if (_stackCountLabel)
    {
        _stackCountLabel->setPosition(_stackSprite->getPosition() + Vec2(0, -GameConstants::kCardHeight * 0.5f - 20));
        _stackCountLabel->setColor(Color3B::WHITE);
        addChild(_stackCountLabel, 2);
    }

    _trayCardView = nullptr;

    setupStackTouchListener();
    return true;
}

void StackView::setupStackTouchListener()
{
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);

    listener->onTouchBegan = [this](Touch* touch, Event* event) -> bool {
        if (!_stackSprite) return false;
        Vec2 localPos = _stackSprite->convertToNodeSpace(touch->getLocation());
        Size sz = _stackSprite->getContentSize();
        Rect rect(-sz.width * 0.5f, -sz.height * 0.5f, sz.width, sz.height);
        return rect.containsPoint(localPos);
    };

    listener->onTouchEnded = [this](Touch* touch, Event* event) {
        if (_onStackClickCallback)
            _onStackClickCallback();
    };

    _eventDispatcher->addEventListenerWithSceneGraphPriority(listener, this);
}

void StackView::initTrayCard(const CardModel* trayModel)
{
    if (_trayCardView)
    {
        _trayCardView->removeFromParent();
        _trayCardView = nullptr;
    }

    if (!trayModel) return;

    _trayCardView = CardView::create(trayModel);
    if (!_trayCardView) return;

    // 手牌区顶牌位置（本地坐标）
    Vec2 localTrayPos = this->convertToNodeSpace(
        Vec2(GameConstants::kTrayPositionX, GameConstants::kTrayPositionY));
    _trayCardView->setPosition(localTrayPos);
    _trayCardView->refreshDisplay(true);
    _trayCardView->setClickEnabled(false);  // 手牌顶牌不可点击
    addChild(_trayCardView, 2);
}

void StackView::refreshStackCount(int count)
{
    if (_stackCountLabel)
    {
        _stackCountLabel->setString(std::to_string(count));
    }
    // 若备用牌耗尽，隐藏备用牌堆图片
    if (_stackSprite)
        _stackSprite->setVisible(count > 0);
}

void StackView::playReplaceTrayAnimation(const CardModel* newCardModel,
                                          const Vec2& fromWorldPos,
                                          const std::function<void()>& onComplete)
{
    if (!newCardModel) return;

    // 创建新手牌顶牌视图，起始位置为 fromWorldPos
    auto newTrayView = CardView::create(newCardModel);
    if (!newTrayView) return;

    Vec2 localFrom = this->convertToNodeSpace(fromWorldPos);
    Vec2 localTo   = this->convertToNodeSpace(
        Vec2(GameConstants::kTrayPositionX, GameConstants::kTrayPositionY));

    newTrayView->setPosition(localFrom);
    newTrayView->refreshDisplay(true);
    newTrayView->setClickEnabled(false);
    addChild(newTrayView, 3);

    // 移除旧 tray view
    CardView* oldTray = _trayCardView;

    newTrayView->playMoveAnimation(localTo, GameConstants::kCardMoveDuration,
        [this, newTrayView, oldTray, onComplete]() {
            if (oldTray)
                oldTray->removeFromParent();
            _trayCardView = newTrayView;
            if (onComplete) onComplete();
        });
}

Vec2 StackView::getTrayWorldPosition() const
{
    return Vec2(GameConstants::kTrayPositionX, GameConstants::kTrayPositionY);
}

Vec2 StackView::getStackWorldPosition() const
{
    return Vec2(GameConstants::kStackPositionX, GameConstants::kStackPositionY);
}
