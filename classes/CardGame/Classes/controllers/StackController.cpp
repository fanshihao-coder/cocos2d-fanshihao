#include "StackController.h"
#include "../models/UndoModel.h"

USING_NS_CC;

StackController::StackController()
    : _stackView(nullptr)
    , _undoManager(nullptr)
{
}

void StackController::init(std::shared_ptr<GameModel> gameModel,
                            StackView* stackView,
                            UndoManager* undoManager)
{
    _gameModel    = gameModel;
    _stackView    = stackView;
    _undoManager  = undoManager;
}

void StackController::initView()
{
    if (!_gameModel || !_stackView) return;

    // 初始化手牌区顶牌显示
    _stackView->initTrayCard(_gameModel->getTrayCard().get());

    // 刷新备用牌堆数量
    _stackView->refreshStackCount(
        static_cast<int>(_gameModel->getStackCards().size()));

    // 注册备用牌堆点击回调（View -> Controller）
    _stackView->setOnStackClickCallback([this]() {
        handleStackClick();
    });
}

void StackController::handleStackClick()
{
    if (!_gameModel || !_stackView) return;

    // 没有可翻的牌
    if (_gameModel->getStackCards().empty()) return;

    auto tray = _gameModel->getTrayCard();

    // 1. 从备用牌堆取出一张牌
    auto newCard = _gameModel->popStackCard();
    if (!newCard) return;
    newCard->setFaceUp(true);

    // 2. 记录回退数据
    if (_undoManager)
    {
        UndoModel record(
            UndoModel::UndoType::STACK_TO_TRAY,
            newCard->getId(),
            tray,
            _stackView->getStackWorldPosition()
        );
        _undoManager->pushUndoRecord(record);
    }

    // 3. 更新 GameModel 的 tray
    _gameModel->setTrayCard(newCard);

    // 4. 刷新备用牌堆数量
    _stackView->refreshStackCount(
        static_cast<int>(_gameModel->getStackCards().size()));

    // 5. 播放平移动画（备用牌堆位置 -> 手牌区顶牌位置）
    Vec2 fromPos = _stackView->getStackWorldPosition();
    _stackView->playReplaceTrayAnimation(newCard.get(), fromPos,
        [this]() {
            // 通知外部刷新主牌区匹配状态
            if (_onTrayUpdatedCallback)
                _onTrayUpdatedCallback();
        });
}

void StackController::updateTrayCardFromPlayfield(int newTrayCardId,
                                                    const Vec2& fromWorldPos)
{
    if (!_gameModel || !_stackView) return;

    // 找到已被移除的桌面牌 CardModel
    // 注意：此时该牌已从 playfieldCards 移除，tray 还未更新
    // GameController 在此之前应保存该 CardModel
    // 此处通过 GameModel 的 trayCard 来定位

    // 由 GameController 负责查找/更新 trayCard，
    // StackController 只负责驱动视图动画
    auto trayCard = _gameModel->getTrayCard();
    if (!trayCard) return;

    _stackView->playReplaceTrayAnimation(trayCard.get(), fromWorldPos,
        [this]() {
            if (_onTrayUpdatedCallback)
                _onTrayUpdatedCallback();
        });
}

void StackController::undoTrayCard(int prevTrayCardId,
                                    const std::function<void()>& onComplete)
{
    if (!_gameModel || !_stackView) return;

    // 找到要恢复为 tray 的 CardModel
    // 在 GameController::handleUndo 中已将 prevTrayCard 重新设置到 GameModel
    auto prevTray = _gameModel->getTrayCard();
    if (!prevTray)
    {
        if (onComplete) onComplete();
        return;
    }

    // 重新初始化 tray 视图显示（不做平移动画，直接刷新）
    _stackView->initTrayCard(prevTray.get());
    _stackView->refreshStackCount(
        static_cast<int>(_gameModel->getStackCards().size()));

    if (onComplete) onComplete();
}

void StackController::undoRestoreStackCard(int cardId)
{
    if (!_stackView) return;
    _stackView->refreshStackCount(
        static_cast<int>(_gameModel->getStackCards().size()));
}
