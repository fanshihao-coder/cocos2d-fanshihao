#include "GameModelFromLevelGenerator.h"

USING_NS_CC;

int GameModelFromLevelGenerator::_nextCardId = 0;

std::shared_ptr<GameModel> GameModelFromLevelGenerator::generateGameModel(
    const LevelConfig& levelConfig)
{
    auto gameModel = std::make_shared<GameModel>();
    gameModel->setCurrentLevelId(levelConfig.levelId);
    _nextCardId = 0;  // 每次生成关卡重置 ID

    // 生成主牌区卡牌（默认翻开）
    for (const auto& cfg : levelConfig.playfieldCards)
    {
        Vec2 pos(cfg.posX, cfg.posY);
        auto card = std::make_shared<CardModel>(_nextCardId++, cfg.cardFace, cfg.cardSuit, pos);
        card->setFaceUp(true);
        gameModel->getPlayfieldCards().push_back(card);
    }

    // 生成备用牌堆（背面朝上）
    // 第一张作为初始手牌顶牌
    bool firstStack = true;
    for (const auto& cfg : levelConfig.stackCards)
    {
        auto card = std::make_shared<CardModel>(_nextCardId++, cfg.cardFace, cfg.cardSuit, Vec2::ZERO);
        card->setFaceUp(false);

        if (firstStack)
        {
            // 第一张设为手牌区顶牌（翻开）
            card->setFaceUp(true);
            gameModel->setTrayCard(card);
            firstStack = false;
        }
        else
        {
            gameModel->getStackCards().push_back(card);
        }
    }

    CCLOG("[GameModelFromLevelGenerator] Generated level %d: %d playfield, %d stack, tray: %s",
          levelConfig.levelId,
          (int)gameModel->getPlayfieldCards().size(),
          (int)gameModel->getStackCards().size(),
          gameModel->getTrayCard() ? "yes" : "no");

    return gameModel;
}
