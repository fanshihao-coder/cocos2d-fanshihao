#include "GameView.h"
#include "../utils/CardTypes.h"
#include "../configs/models/CardResConfig.h"
#include "ui/CocosGUI.h"

USING_NS_CC;

GameView* GameView::create()
{
    GameView* view = new (std::nothrow) GameView();
    if (view && view->init())
    {
        view->autorelease();
        return view;
    }
    CC_SAFE_DELETE(view);
    return nullptr;
}

bool GameView::init()
{
    if (!Scene::init())
        return false;

    setupBackground();

    // 创建主牌区视图（上半部分）
    _playFieldView = PlayFieldView::create();
    if (_playFieldView)
    {
        _playFieldView->setPosition(Vec2(0.0f, GameConstants::kStackAreaHeight));
        addChild(_playFieldView, 1);
    }

    // 创建底部区域视图（下半部分）
    _stackView = StackView::create();
    if (_stackView)
    {
        _stackView->setPosition(Vec2::ZERO);
        addChild(_stackView, 1);
    }

    setupUndoButton();
    return true;
}

void GameView::setupBackground()
{
    auto bg = LayerColor::create(Color4B(34, 85, 34, 255),
                                  GameConstants::kDesignWidth,
                                  GameConstants::kDesignHeight);
    if (bg)
        addChild(bg, 0);
}

void GameView::setupUndoButton()
{
    // 尝试用图片创建按钮
    _undoButton = ui::Button::create(
        CardResConfig::getUndoBtnPath(),
        CardResConfig::getUndoBtnPath(),
        CardResConfig::getUndoBtnPath());

    if (!_undoButton)
    {
        // 图片资源不存在时用纯色按钮代替
        _undoButton = ui::Button::create();
        _undoButton->setTitleText("UNDO");
        _undoButton->setTitleFontSize(32);
        _undoButton->setTitleColor(Color3B::WHITE);
        _undoButton->setContentSize(Size(200, 80));
    }

    _undoButton->setAnchorPoint(Vec2::ANCHOR_MIDDLE);
    // 放置在底部区域右侧
    _undoButton->setPosition(Vec2(GameConstants::kDesignWidth - 150.0f, 200.0f));

    _undoButton->addClickEventListener([this](Ref*) {
        if (_onUndoBtnClickCallback)
            _onUndoBtnClickCallback();
    });

    addChild(_undoButton, 5);
    setUndoBtnEnabled(false);
}

void GameView::setUndoBtnEnabled(bool enabled)
{
    if (_undoButton)
    {
        _undoButton->setEnabled(enabled);
        _undoButton->setOpacity(enabled ? 255 : 128);
    }
}
