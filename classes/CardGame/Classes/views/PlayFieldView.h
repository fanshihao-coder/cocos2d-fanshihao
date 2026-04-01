#pragma once
#include "cocos2d.h"
#include "CardView.h"
#include "../models/CardModel.h"
#include <vector>
#include <unordered_map>
#include <functional>
#include <memory>

/**
 * @file PlayFieldView.h
 * @brief 主牌区视图组件
 *
 * 负责主牌区所有卡牌的创建、布局与显示。
 * 通过回调接口与 Controller 通信，不持有业务逻辑。
 *
 * 职责：
 *   - 根据 CardModel 列表创建并布局 CardView
 *   - 转发卡牌点击事件给 Controller
 *   - 执行桌面牌移动到手牌区的平移动画
 */
class PlayFieldView : public cocos2d::Node
{
public:
    /// 卡牌点击回调，参数为卡牌 ID
    using OnCardClickCallback = std::function<void(int cardId)>;

    /**
     * @brief 工厂方法
     * @return 创建成功返回 PlayFieldView*，否则 nullptr
     */
    static PlayFieldView* create();

    /**
     * @brief 注册卡牌点击回调（由 Controller 注册）
     * @param cb 回调函数
     */
    void setOnCardClickCallback(const OnCardClickCallback& cb)
    {
        _onCardClickCallback = cb;
    }

    /**
     * @brief 根据 CardModel 列表初始化/重建所有卡牌视图
     * @param cards CardModel 列表（只读），由 Controller 传入
     */
    void initCards(const std::vector<std::shared_ptr<CardModel>>& cards);

    /**
     * @brief 刷新指定卡牌的显示状态（翻开/覆盖）
     * @param cardId 卡牌 ID
     * @param faceUp  是否翻开
     */
    void refreshCard(int cardId, bool faceUp);

    /**
     * @brief 设置指定卡牌是否允许点击
     * @param cardId  卡牌 ID
     * @param enabled 是否可点击
     */
    void setCardClickEnabled(int cardId, bool enabled);

    /**
     * @brief 播放桌面牌平移到目标坐标的动画
     * @param cardId     要移动的卡牌 ID
     * @param targetPos  目标世界坐标
     * @param onComplete 动画完成回调
     */
    void playCardMoveAnimation(int cardId,
                               const cocos2d::Vec2& targetPos,
                               const std::function<void()>& onComplete = nullptr);

    /**
     * @brief 将卡牌视图移除显示（消除后）
     * @param cardId 要移除的卡牌 ID
     */
    void removeCard(int cardId);

    /**
     * @brief 将一个已有的 CardView 重新添加到主牌区（回退还原）
     * @param cardView  要还原的 CardView（不为空）
     * @param worldPos  目标世界坐标
     */
    void restoreCard(CardView* cardView, const cocos2d::Vec2& worldPos);

    /**
     * @brief 根据卡牌 ID 获取 CardView（用于回退动画）
     * @param  cardId 卡牌 ID
     * @return 对应 CardView*，不存在返回 nullptr
     */
    CardView* getCardView(int cardId) const;

private:
    bool init();

    /// 卡牌 ID -> CardView 映射表
    std::unordered_map<int, CardView*> _cardViewMap;

    OnCardClickCallback _onCardClickCallback; ///< 卡牌点击回调
};
