#pragma once
#include "cocos2d.h"
#include "../models/GameModel.h"
#include "../views/StackView.h"
#include "../managers/UndoManager.h"
#include <functional>
#include <memory>

/**
 * @file StackController.h
 * @brief 底部区域控制器（备用牌堆 + 手牌区顶牌）
 *
 * 处理备用牌堆翻牌操作（需求1）以及手牌区顶牌的更新显示。
 * 当桌面牌匹配成功时，由 GameController 调用 updateTrayCard() 更新顶牌显示。
 *
 * 属于 controllers 层，通过回调与外部通信，
 * 不反向依赖 GameController。
 */
class StackController
{
public:
    /// 手牌区顶牌更新成功后的通知回调（通知 GameController 刷新主牌区匹配状态）
    using OnTrayUpdatedCallback = std::function<void()>;

    StackController();
    ~StackController() = default;

    /**
     * @brief 初始化控制器
     * @param gameModel  游戏数据模型（共享所有权）
     * @param stackView  底部视图（不持有所有权）
     * @param undoManager 撤销管理器（不持有所有权）
     */
    void init(std::shared_ptr<GameModel> gameModel,
              StackView* stackView,
              UndoManager* undoManager);

    /**
     * @brief 初始化底部视图
     */
    void initView();

    /**
     * @brief 当桌面牌匹配成功时，通知本控制器更新手牌区顶牌
     *
     * 桌面牌已从主牌区移除并成为新的手牌顶牌，
     * 需更新 GameModel.trayCard 并刷新视图。
     *
     * @param newTrayCardId 新的手牌顶牌 ID（被匹配的桌面牌 ID）
     * @param fromWorldPos  新牌从哪个世界坐标平移过来（桌面牌原始位置）
     */
    void updateTrayCardFromPlayfield(int newTrayCardId,
                                     const cocos2d::Vec2& fromWorldPos);

    /**
     * @brief 处理点击备用牌堆事件（需求1）
     *
     * 从备用牌堆取出一张牌，更新手牌区顶牌，
     * 记录可撤销操作，播放翻牌平移动画。
     */
    void handleStackClick();

    /**
     * @brief 将手牌区顶牌还原为旧牌（回退用）
     *
     * @param prevTrayCardId 回退后的手牌顶牌 ID
     * @param onComplete     动画完成回调
     */
    void undoTrayCard(int prevTrayCardId,
                      const std::function<void()>& onComplete = nullptr);

    /**
     * @brief 将备用牌堆顶牌还原（备用牌回退后压回堆顶）
     * @param cardId 要压回堆顶的卡牌 ID
     */
    void undoRestoreStackCard(int cardId);

    /**
     * @brief 注册手牌区顶牌更新回调
     * @param cb 回调函数
     */
    void setOnTrayUpdatedCallback(const OnTrayUpdatedCallback& cb)
    {
        _onTrayUpdatedCallback = cb;
    }

private:
    std::shared_ptr<GameModel>  _gameModel;             ///< 游戏数据模型
    StackView*                  _stackView;             ///< 底部视图
    UndoManager*                _undoManager;           ///< 撤销管理器
    OnTrayUpdatedCallback       _onTrayUpdatedCallback; ///< 手牌更新回调
};
