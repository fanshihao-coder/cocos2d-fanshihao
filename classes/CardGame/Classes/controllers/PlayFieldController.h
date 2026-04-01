#pragma once
#include "cocos2d.h"
#include "../models/GameModel.h"
#include "../views/PlayFieldView.h"
#include "../managers/UndoManager.h"
#include <functional>
#include <memory>

/**
 * @file PlayFieldController.h
 * @brief 主牌区控制器
 *
 * 处理主牌区卡牌相关的业务逻辑，包括：
 *   - 桌面牌和手牌区顶牌的匹配消除（需求2）
 *   - 匹配成功后的视图动画协调
 *   - 记录可撤销操作到 UndoManager
 *
 * 属于 controllers 层，通过回调与外部通信，
 * 不反向依赖 GameController。
 */
class PlayFieldController
{
public:
    /// 桌面牌匹配成功后的通知回调（通知 GameController 更新 tray）
    using OnCardMatchedCallback = std::function<void(int matchedCardId)>;

    PlayFieldController();
    ~PlayFieldController() = default;

    /**
     * @brief 初始化控制器
     * @param gameModel     游戏数据模型（共享所有权）
     * @param playFieldView 主牌区视图（不持有所有权）
     * @param undoManager   撤销管理器（不持有所有权）
     */
    void init(std::shared_ptr<GameModel> gameModel,
              PlayFieldView* playFieldView,
              UndoManager* undoManager);

    /**
     * @brief 初始化主牌区视图（在 GameView 创建后调用）
     */
    void initView();

    /**
     * @brief 处理桌面牌点击事件
     *
     * 检查该牌是否可与当前手牌顶牌匹配，若可以则：
     *   1. 向 UndoManager 记录回退数据
     *   2. 更新 GameModel（从主牌区移除该牌）
     *   3. 播放平移动画
     *   4. 触发 OnCardMatchedCallback 通知外部更新 tray
     *
     * @param cardId 被点击的卡牌 ID
     * @return true 表示匹配成功
     */
    bool handleCardClick(int cardId);

    /**
     * @brief 执行回退：将已消除的桌面牌还原到主牌区
     *
     * 由 GameController 在撤销流程中调用，传入 UndoModel 数据。
     *
     * @param movedCardId   需要还原的卡牌 ID
     * @param prevPos       该牌的原始坐标
     * @param onComplete    动画完成回调
     */
    void undoPlayfieldCard(int movedCardId,
                           const cocos2d::Vec2& prevPos,
                           const std::function<void()>& onComplete);

    /**
     * @brief 注册桌面牌匹配成功回调
     * @param cb 回调函数，参数为匹配的桌面牌 ID
     */
    void setOnCardMatchedCallback(const OnCardMatchedCallback& cb)
    {
        _onCardMatchedCallback = cb;
    }

    /**
     * @brief 公开接口：刷新主牌区卡牌点击状态
     * 在 tray 变更后由 GameController 调用，无需重建视图。
     */
    void refreshClickStates();

    /**
     * @brief 是否有动画正在播放
     */
    bool isAnimating() const { return _isAnimating; }

private:
    /**
     * @brief 刷新主牌区所有牌的点击状态（匹配项高亮/禁用）
     * 仅翻开且满足匹配规则的牌允许点击。
     */
    void refreshCardClickStates();

    std::shared_ptr<GameModel>  _gameModel;              ///< 游戏数据模型
    PlayFieldView*              _playFieldView;          ///< 主牌区视图
    UndoManager*                _undoManager;            ///< 撤销管理器
    OnCardMatchedCallback       _onCardMatchedCallback;  ///< 匹配成功回调
    bool                        _isAnimating;            ///< 动画播放中标志
};
