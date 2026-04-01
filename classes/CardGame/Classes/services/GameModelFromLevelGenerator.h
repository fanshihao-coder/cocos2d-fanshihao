#pragma once
#include "../models/GameModel.h"
#include "../configs/models/LevelConfig.h"

/**
 * @file GameModelFromLevelGenerator.h
 * @brief 将关卡静态配置转换为游戏运行时数据模型的服务
 *
 * 属于 services 层，提供无状态的数据生成逻辑。
 * 自身不持有任何数据，输入：LevelConfig，输出：GameModel。
 *
 * 职责：
 *   - 将 LevelConfig 中的 CardConfig 转换为 CardModel
 *   - 分配唯一卡牌 ID
 *   - 初始化手牌区顶牌（备用牌堆第一张翻开作为初始底牌）
 *   - 主牌区所有牌初始为翻开状态（后续可根据需求扩展覆盖逻辑）
 */
class GameModelFromLevelGenerator
{
public:
    /**
     * @brief 根据关卡配置生成游戏运行时数据模型
     * @param levelConfig 关卡静态配置（只读）
     * @return 生成的 GameModel（所有权归调用方）
     *
     * 生成规则：
     *   - 主牌区（Playfield）所有牌默认翻开（isFaceUp = true）
     *   - 备用牌堆（Stack）从第二张开始（index >= 1），第一张作为初始手牌顶牌
     *   - 若 Stack 为空，则 trayCard 为 nullptr
     */
    static std::shared_ptr<GameModel> generateGameModel(const LevelConfig& levelConfig);

private:
    /// 全局自增 ID 计数器（仅在一次游戏会话内有效）
    static int _nextCardId;
};
