#include "PlayFieldController.h"
#include "../services/MatchService.h"
#include "../models/UndoModel.h"

USING_NS_CC;

PlayFieldController::PlayFieldController()
    : _playFieldView(nullptr)
    , _undoManager(nullptr)
    , _isAnimating(false)
{
}

void PlayFieldController::init(std::shared_ptr<GameModel> gameModel,
                                PlayFieldView* playFieldView,
                                UndoManager* undoManager)
{
    _gameModel     = gameModel;
    _playFieldView = playFieldView;
    _undoManager   = undoManager;
}

void PlayFieldController::initView()
{
    if (!_gameModel || !_playFieldView) return;

    // 初始化主牌区所有卡牌视图
    _playFieldView->initCards(_gameModel->getPlayfieldCards());

    // 注册卡牌点击回调（View -> Controller）
    _playFieldView->setOnCardClickCallback([this](int cardId) {
        handleCardClick(cardId);
    });

    // 刷新初始点击状态
    refreshCardClickStates();
}

bool PlayFieldController::handleCardClick(int cardId)
{
    if (!_gameModel || !_playFieldView) return false;
    if (_isAnimating) return false;

    auto card = _gameModel->findPlayfieldCard(cardId);
    if (!card) return false;

    auto tray = _gameModel->getTrayCard();
    if (!tray) return false;

    // 检查匹配规则
    if (!MatchService::canMatch(*card, *tray)) return false;

    // 1. 记录回退数据（操作前快照）
    if (_undoManager)
    {
        UndoModel record(
            UndoModel::UndoType::PLAYFIELD_TO_TRAY,
            cardId,
            tray,
            card->getPosition()
        );
        _undoManager->pushUndoRecord(record);
    }

    // 2. 更新 GameModel：从主牌区移除该牌，并将其设为新的 tray
    Vec2 cardWorldPos = card->getPosition();
    _gameModel->removePlayfieldCard(cardId);
    // 将被匹配的桌面牌设为新的手牌区顶牌（在通知 GameController 前更新好 Model）
    _gameModel->setTrayCard(card);

    // 3. 禁止动画期间的重复点击
    _isAnimating = true;
    for (const auto& c : _gameModel->getPlayfieldCards())
    {
        if (c) _playFieldView->setCardClickEnabled(c->getId(), false);
    }

    // 4. 播放平移动画到手牌区顶部
    Vec2 trayWorldPos = Vec2(GameConstants::kTrayPositionX, GameConstants::kTrayPositionY);
    _playFieldView->playCardMoveAnimation(cardId, trayWorldPos,
        [this, cardId]() {
            // 动画完成后移除 CardView
            _playFieldView->removeCard(cardId);
            // 刷新点击状态
            refreshCardClickStates();
            // 解除动画锁
            _isAnimating = false;
            // 通知外部（GameController）tray 已更新
            if (_onCardMatchedCallback)
                _onCardMatchedCallback(cardId);
        });

    return true;
}

void PlayFieldController::undoPlayfieldCard(int movedCardId,
                                             const Vec2& prevPos,
                                             const std::function<void()>& onComplete)
{
    if (!_gameModel || !_playFieldView) return;

    // 查找被移除后需要重建的 CardModel
    // 注意：匹配后 card 已从 _playfieldCards 移除，需要重新加入
    // 由 GameController 负责先将 CardModel 放回 GameModel，再调用此方法

    // 执行反向动画：从手牌区位置平移回原位
    Vec2 trayWorldPos = Vec2(GameConstants::kTrayPositionX, GameConstants::kTrayPositionY);

    // 此时 PlayFieldView 已经没有该卡牌的 View，
    // 需要先在当前手牌位置创建临时 CardView 再移回
    auto cardModel = _gameModel->findPlayfieldCard(movedCardId);
    if (!cardModel)
    {
        if (onComplete) onComplete();
        return;
    }

    // 在手牌区位置创建视图，动画移回原位
    _playFieldView->restoreCard(nullptr, prevPos);  // placeholder

    // 实际逻辑：由 GameController 创建临时视图执行动画
    // 此处通过 PlayFieldView 提供的 restoreCard 接口完成
    // 具体节点由 GameController 传入（见 GameController::handleUndo）
    if (onComplete) onComplete();
}

void PlayFieldController::refreshClickStates()
{
    refreshCardClickStates();
}

void PlayFieldController::refreshCardClickStates()
{
    if (!_gameModel || !_playFieldView) return;

    auto tray = _gameModel->getTrayCard();

    for (const auto& card : _gameModel->getPlayfieldCards())
    {
        if (!card) continue;
        bool canClick = card->isFaceUp() &&
                        tray &&
                        MatchService::canMatch(*card, *tray);
        _playFieldView->setCardClickEnabled(card->getId(), canClick);
    }
}
