#include "AppDelegate.h"
#include "controllers/GameController.h"
#include "utils/CardTypes.h"

USING_NS_CC;

AppDelegate::AppDelegate()
{
}

AppDelegate::~AppDelegate()
{
}

void AppDelegate::initGLContextAttrs()
{
    // 设置 OpenGL Context：红绿蓝各8位，透明度8位，深度24位，模板8位，多重采样0
    GLContextAttrs glContextAttrs = { 8, 8, 8, 8, 24, 8, 0 };
    GLView::setGLContextAttrs(glContextAttrs);
}

bool AppDelegate::applicationDidFinishLaunching()
{
    auto director    = Director::getInstance();
    auto glview      = director->getOpenGLView();

    if (!glview)
    {
#if (CC_TARGET_PLATFORM == CC_PLATFORM_WIN32) || \
    (CC_TARGET_PLATFORM == CC_PLATFORM_MAC)  || \
    (CC_TARGET_PLATFORM == CC_PLATFORM_LINUX)
        glview = GLViewImpl::createWithRect(
            "CardGame",
            cocos2d::Rect(0, 0,
                          GameConstants::kDesignWidth,
                          GameConstants::kDesignHeight),
            0.5f);
#else
        glview = GLViewImpl::create("CardGame");
#endif
        director->setOpenGLView(glview);
    }

    // 设置设计分辨率
    glview->setDesignResolutionSize(
        GameConstants::kDesignWidth,
        GameConstants::kDesignHeight,
        ResolutionPolicy::FIXED_WIDTH);

    // 显示 FPS（调试用，发布时可关闭）
    director->setDisplayStats(true);
    director->setAnimationInterval(1.0f / 60);

    // 创建游戏控制器并启动关卡1
    auto gameController = new (std::nothrow) GameController();
    if (gameController)
    {
        // 创建一个临时场景作为 parent
        auto scene = Scene::create();
        director->runWithScene(scene);
        gameController->startGame(1, scene);
    }

    return true;
}

void AppDelegate::applicationDidEnterBackground()
{
    Director::getInstance()->stopAnimation();
}

void AppDelegate::applicationWillEnterForeground()
{
    Director::getInstance()->startAnimation();
}
