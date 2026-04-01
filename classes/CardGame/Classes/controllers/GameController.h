#pragma once
#include "cocos2d.h"
#include "../models/GameModel.h"
#include "../views/GameView.h"
#include "../managers/UndoManager.h"
#include "PlayFieldController.h"
#include "StackController.h"
#include <memory>

/**
 * @file GameController.h
 * @brief 游戏总控制器
 *
 * 管理整个游戏的生命周期，协调子控制器（PlayFieldController、StackController）、
 * 管理器（UndoManager）和视图（GameView）之间的交互。
 *
 * 属于 controllers 层，负责：
 *   - 游戏初始化（加载关卡、生成 GameModel、创建视图）
 *   - 协调子控制器的通信（通过回调接口）
 *   - 处理回退按钮点击（需求3）
 *   - 维护游戏状态
 */
class GameController
{
public:
    GameController();
    ~GameController() = default;

    /**
     * @brief 启动游戏，加载指定关卡
     *
     * 执行完整的初始化流程：
     *   1. 通过 LevelConfigLoader 加载关卡配置
     *   2. 通过 GameModelFromLevelGenerator 生成 GameModel
     *   3. 创建 GameView 并添加到场景
     *   4. 初始化各子控制器
     *   5. 初始化各子视图
     *
     * @param levelId  关卡 ID（从 1 开始）
     * @param parent   父节点（通常为场景根节点）
     */
    void startGame(int levelId, cocos2d::Node* parent);

    /**
     * @brief 处理回退按钮点击（需求3）
     *
     * 从 UndoManager 弹出最近一条回退记录，
     * 根据操作类型执行对应的还原逻辑和反向动画。
     */
    void handleUndo();

private:
    /**
     * @brief 处理桌面牌匹配成功后的 tray 更新
     * @param matchedCardId 匹配的桌面牌 ID
     */
    void onCardMatched(int matchedCardId);

    /**
     * @brief 处理手牌区顶牌更新完成（刷新主牌区点击状态）
     */
    void onTrayUpdated();

    /**
     * @brief 处理 UndoManager 栈状态变化（更新回退按钮可用状态）
     * @param hasUndo 是否有可回退记录
     */
    void onUndoStackChanged(bool hasUndo);

    /**
     * @brief 执行桌面牌回退（PLAYFIELD_TO_TRAY 类型）
     * @param record 回退记录
     */
    void undoPlayfieldToTray(const UndoModel& record);

    /**
     * @brief 执行备用牌翻牌回退（STACK_TO_TRAY 类型）
     * @param record 回退记录
     */
    void undoStackToTray(const UndoModel& record);

    // =====================
    // 成员变量
    // =====================

    std::shared_ptr<GameModel>  _gameModel;              ///< 游戏数据模型
    GameView*                   _gameView;               ///< 游戏主视图（不持有所有权）

    PlayFieldController         _playFieldController;    ///< 主牌区子控制器
    StackController             _stackController;        ///< 底部区域子控制器
    UndoManager                 _undoManager;            ///< 撤销管理器
};
