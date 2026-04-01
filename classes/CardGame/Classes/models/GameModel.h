#pragma once
#include "CardModel.h"
#include <vector>
#include <memory>

/**
 * @file GameModel.h
 * @brief 游戏整体运行时数据模型
 *
 * 存储完整的游戏运行状态，包括主牌区卡牌、备用牌堆、手牌区（底牌堆）顶牌。
 * 属于 models 层，不包含业务逻辑，支持序列化/反序列化用于存档功能。
 *
 * 字段说明：
 *   - playfieldCards : 主牌区所有卡牌（包含翻开和覆盖两种状态）
 *   - stackCards     : 备用牌堆（从顶到底顺序，index 0 为堆顶）
 *   - trayCard       : 手牌区当前顶牌（底牌堆最上面一张，是消除操作的目标牌）
 *   - currentLevelId : 当前关卡 ID
 */
class GameModel
{
public:
    using CardPtr = std::shared_ptr<CardModel>;

    GameModel();

    // ============================
    // 主牌区操作
    // ============================

    /** @brief 获取主牌区所有卡牌（只读） */
    const std::vector<CardPtr>& getPlayfieldCards() const { return _playfieldCards; }

    /** @brief 获取主牌区所有卡牌（可修改） */
    std::vector<CardPtr>& getPlayfieldCards() { return _playfieldCards; }

    /**
     * @brief 根据 ID 查找主牌区卡牌
     * @param cardId 卡牌唯一 ID
     * @return 找到返回 shared_ptr，否则返回 nullptr
     */
    CardPtr findPlayfieldCard(int cardId) const;

    /**
     * @brief 从主牌区移除指定卡牌
     * @param cardId 要移除的卡牌 ID
     * @return 移除成功返回 true
     */
    bool removePlayfieldCard(int cardId);

    // ============================
    // 备用牌堆操作
    // ============================

    /** @brief 获取备用牌堆（只读） */
    const std::vector<CardPtr>& getStackCards() const { return _stackCards; }

    /** @brief 获取备用牌堆（可修改） */
    std::vector<CardPtr>& getStackCards() { return _stackCards; }

    /**
     * @brief 从备用牌堆顶部取出一张牌
     * @return 取出的牌；若堆为空返回 nullptr
     */
    CardPtr popStackCard();

    /** @brief 将一张牌压回备用牌堆顶部（用于回退） */
    void pushStackCard(const CardPtr& card);

    // ============================
    // 手牌区顶牌（Tray）操作
    // ============================

    /** @brief 获取当前手牌顶牌（只读） */
    const CardPtr& getTrayCard() const { return _trayCard; }

    /** @brief 设置手牌顶牌 */
    void setTrayCard(const CardPtr& card) { _trayCard = card; }

    // ============================
    // 关卡 ID
    // ============================

    int getCurrentLevelId() const { return _currentLevelId; }
    void setCurrentLevelId(int id) { _currentLevelId = id; }

    // ============================
    // 序列化支持（存档/读档）
    // ============================

    /** @brief 序列化整个游戏状态为 ValueMap */
    cocos2d::ValueMap serialize() const;

    /** @brief 从 ValueMap 反序列化恢复游戏状态 */
    void deserialize(const cocos2d::ValueMap& data);

private:
    std::vector<CardPtr> _playfieldCards;  ///< 主牌区卡牌列表
    std::vector<CardPtr> _stackCards;      ///< 备用牌堆（index 0 为堆顶）
    CardPtr              _trayCard;        ///< 手牌区当前顶牌
    int                  _currentLevelId;  ///< 当前关卡 ID
};
