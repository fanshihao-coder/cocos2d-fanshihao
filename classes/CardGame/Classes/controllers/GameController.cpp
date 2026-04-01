#include "GameController.h"
#include "../configs/loaders/LevelConfigLoader.h"
#include "../services/GameModelFromLevelGenerator.h"

USING_NS_CC;

GameController::GameController()
    : _gameView(nullptr)
{
}

void GameController::startGame(int levelId, Node* parent)
{
    // ============================
    // 1. 加载关卡配置
    // ============================
    LevelConfig levelConfig = LevelConfigLoader::loadLevelConfig(levelId);

    // ============================
    // 2. 生成游戏运行时数据模型
    // ============================
    _gameModel = GameModelFromLevelGenerator::generateGameModel(levelConfig);

    // ============================
    // 3. 初始化各管理器
    // ============================
    _undoManager.clear();
    _undoManager.setOnUndoStackChangedCallback([this](bool hasUndo) {
        onUndoStackChanged(hasUndo);
    });

    // ============================
    // 4. 创建游戏主视图
    // ============================
    _gameView = GameView::create();
    if (!_gameView)
    {
        CCLOG("[GameController] Failed to create GameView");
        return;
    }
    if (parent)
        parent->addChild(_gameView);

    // 注册回退按钮回调
    _gameView->setOnUndoBtnClickCallback([this]() {
        handleUndo();
    });

    // ============================
    // 5. 初始化子控制器
    // ============================
    _playFieldController.init(
        _gameModel,
        _gameView->getPlayFieldView(),
        &_undoManager
    );
    _playFieldController.setOnCardMatchedCallback([this](int cardId) {
        onCardMatched(cardId);
    });

    _stackController.init(
        _gameModel,
        _gameView->getStackView(),
        &_undoManager
    );
    _stackController.setOnTrayUpdatedCallback([this]() {
        onTrayUpdated();
    });

    // ============================
    // 6. 初始化各子视图
    // ============================
    _stackController.initView();
    _playFieldController.initView();

    CCLOG("[GameController] Game started, level %d", levelId);
}

void GameController::onCardMatched(int matchedCardId)
{
    if (!_gameModel) return;

    // PlayFieldController 已在 handleCardClick 中将匹配的桌面牌设为新 tray，
    // 此处 tray 已是最新值，直接刷新视图即可
    auto trayCard = _gameModel->getTrayCard();
    if (!trayCard) return;

    // 让 StackController 重新初始化视图以更新 tray 显示
    _stackController.initView();

    // 刷新主牌区点击状态
    _playFieldController.initView();
}

void GameController::onTrayUpdated()
{
    // 手牌区顶牌更新完成，刷新主牌区所有牌的点击状态
    _playFieldController.initView();
}

void GameController::onUndoStackChanged(bool hasUndo)
{
    if (_gameView)
        _gameView->setUndoBtnEnabled(hasUndo);
}

void GameController::handleUndo()
{
    if (!_undoManager.hasUndo()) return;

    UndoModel record = _undoManager.popUndoRecord();

    switch (record.getType())
    {
        case UndoModel::UndoType::PLAYFIELD_TO_TRAY:
            undoPlayfieldToTray(record);
            break;
        case UndoModel::UndoType::STACK_TO_TRAY:
            undoStackToTray(record);
            break;
        default:
            CCLOG("[GameController] Unknown undo type");
            break;
    }
}

void GameController::undoPlayfieldToTray(const UndoModel& record)
{
    if (!_gameModel) return;

    int movedCardId = record.getMovedCardId();
    auto prevTrayCard = record.getPrevTrayCard();
    Vec2 prevPos = record.getPrevCardPos();

    // 当前 tray 即被移动的桌面牌（需要移回主牌区）
    auto currentTray = _gameModel->getTrayCard();
    if (!currentTray || currentTray->getId() != movedCardId)
    {
        CCLOG("[GameController] undoPlayfieldToTray: tray mismatch");
        return;
    }

    // 1. 将被消除的桌面牌加回主牌区 GameModel
    currentTray->setPosition(prevPos);
    currentTray->setFaceUp(true);
    _gameModel->getPlayfieldCards().push_back(currentTray);

    // 2. 恢复旧 tray
    _gameModel->setTrayCard(prevTrayCard);

    // 3. 刷新视图
    _stackController.initView();
    _playFieldController.initView();

    CCLOG("[GameController] Undo PLAYFIELD_TO_TRAY: card %d back to (%.0f, %.0f)",
          movedCardId, prevPos.x, prevPos.y);
}

void GameController::undoStackToTray(const UndoModel& record)
{
    if (!_gameModel) return;

    int movedCardId = record.getMovedCardId();
    auto prevTrayCard = record.getPrevTrayCard();

    // 当前 tray 即从备用牌堆翻出的牌，需要压回堆顶
    auto currentTray = _gameModel->getTrayCard();
    if (!currentTray || currentTray->getId() != movedCardId)
    {
        CCLOG("[GameController] undoStackToTray: tray mismatch");
        return;
    }

    // 1. 将当前 tray 压回备用牌堆顶部
    currentTray->setFaceUp(false);
    _gameModel->pushStackCard(currentTray);

    // 2. 恢复旧 tray
    _gameModel->setTrayCard(prevTrayCard);

    // 3. 刷新视图
    _stackController.initView();
    _playFieldController.initView();

    CCLOG("[GameController] Undo STACK_TO_TRAY: card %d back to stack", movedCardId);
}
