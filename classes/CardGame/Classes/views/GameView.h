#pragma once
#include "cocos2d.h"
#include "ui/CocosGUI.h"
#include "PlayFieldView.h"
#include "StackView.h"
#include <functional>

/**
 * @file GameView.h
 * @brief 游戏主场景视图
 *
 * 作为游戏的根视图节点，负责：
 *   - 组合 PlayFieldView 和 StackView
 *   - 提供回退按钮并转发点击事件给 Controller
 *   - 对外暴露子视图引用，供各子 Controller 使用
 */
class GameView : public cocos2d::Scene
{
public:
    /// 回退按钮点击回调
    using OnUndoBtnClickCallback = std::function<void()>;

    /**
     * @brief 工厂方法，创建游戏主场景
     * @return 创建成功返回 GameView*，否则 nullptr
     */
    static GameView* create();

    /**
     * @brief 注册回退按钮点击回调（由 GameController 注册）
     * @param cb 点击回调
     */
    void setOnUndoBtnClickCallback(const OnUndoBtnClickCallback& cb)
    {
        _onUndoBtnClickCallback = cb;
    }

    /**
     * @brief 获取主牌区视图（只读引用，供 PlayFieldController 使用）
     * @return PlayFieldView*
     */
    PlayFieldView* getPlayFieldView() const { return _playFieldView; }

    /**
     * @brief 获取底部区域视图（只读引用，供 StackController 使用）
     * @return StackView*
     */
    StackView* getStackView() const { return _stackView; }

    /**
     * @brief 设置回退按钮是否可用（有回退记录时启用）
     * @param enabled true 可用
     */
    void setUndoBtnEnabled(bool enabled);

private:
    bool init();

    /// 初始化背景和布局
    void setupBackground();

    /// 初始化回退按钮
    void setupUndoButton();

    PlayFieldView*           _playFieldView;           ///< 主牌区视图
    StackView*               _stackView;               ///< 底部区域视图
    cocos2d::ui::Button*     _undoButton;              ///< 回退按钮
    OnUndoBtnClickCallback   _onUndoBtnClickCallback;  ///< 回退按钮回调
};
