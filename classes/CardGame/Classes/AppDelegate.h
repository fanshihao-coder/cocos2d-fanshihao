#pragma once
#include "cocos2d.h"

/**
 * @file AppDelegate.h
 * @brief 应用程序代理类
 *
 * 继承自 cocos2d::Application，负责：
 *   - 应用启动/暂停/恢复/退出的生命周期回调
 *   - 设置设计分辨率和缩放策略
 *   - 启动游戏主场景（通过 GameController）
 */
class AppDelegate : public cocos2d::Application
{
public:
    AppDelegate();
    virtual ~AppDelegate();

    /** @brief 初始化 OpenGL 参数 */
    virtual void initGLContextAttrs() override;

    /**
     * @brief 应用启动完成回调
     * @return true 继续运行，false 异常退出
     */
    virtual bool applicationDidFinishLaunching() override;

    /** @brief 应用进入后台（失焦） */
    virtual void applicationDidEnterBackground() override;

    /** @brief 应用回到前台（获焦） */
    virtual void applicationWillEnterForeground() override;
};
