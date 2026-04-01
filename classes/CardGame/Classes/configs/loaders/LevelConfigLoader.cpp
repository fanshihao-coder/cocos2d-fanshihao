#include "LevelConfigLoader.h"
#include "cocos2d.h"
#include "json/rapidjson.h"
#include "json/document.h"
#include <sstream>

USING_NS_CC;

LevelConfig LevelConfigLoader::loadLevelConfig(int levelId)
{
    std::string path = getLevelConfigPath(levelId);
    std::string content = FileUtils::getInstance()->getStringFromFile(path);
    if (content.empty())
    {
        CCLOG("[LevelConfigLoader] Failed to load config file: %s", path.c_str());
        return LevelConfig();
    }
    return parseFromJsonString(content, levelId);
}

LevelConfig LevelConfigLoader::parseFromJsonString(const std::string& jsonContent, int levelId)
{
    LevelConfig config;
    config.levelId = levelId;

    rapidjson::Document doc;
    doc.Parse(jsonContent.c_str());

    if (doc.HasParseError() || !doc.IsObject())
    {
        CCLOG("[LevelConfigLoader] JSON parse error for level %d", levelId);
        return config;
    }

    // 解析主牌区（Playfield）
    if (doc.HasMember("Playfield") && doc["Playfield"].IsArray())
    {
        const auto& playfield = doc["Playfield"];
        for (rapidjson::SizeType i = 0; i < playfield.Size(); ++i)
        {
            const auto& item = playfield[i];
            CardConfig card;
            card.cardFace = item.HasMember("CardFace") ? item["CardFace"].GetInt() : 0;
            card.cardSuit = item.HasMember("CardSuit") ? item["CardSuit"].GetInt() : 0;

            if (item.HasMember("Position") && item["Position"].IsObject())
            {
                const auto& pos = item["Position"];
                card.posX = pos.HasMember("x") ? static_cast<float>(pos["x"].GetDouble()) : 0.0f;
                card.posY = pos.HasMember("y") ? static_cast<float>(pos["y"].GetDouble()) : 0.0f;
            }
            config.playfieldCards.push_back(card);
        }
    }

    // 解析备用牌堆（Stack）
    if (doc.HasMember("Stack") && doc["Stack"].IsArray())
    {
        const auto& stack = doc["Stack"];
        for (rapidjson::SizeType i = 0; i < stack.Size(); ++i)
        {
            const auto& item = stack[i];
            CardConfig card;
            card.cardFace = item.HasMember("CardFace") ? item["CardFace"].GetInt() : 0;
            card.cardSuit = item.HasMember("CardSuit") ? item["CardSuit"].GetInt() : 0;
            card.posX = 0.0f;
            card.posY = 0.0f;
            config.stackCards.push_back(card);
        }
    }

    CCLOG("[LevelConfigLoader] Loaded level %d: %d playfield cards, %d stack cards",
          levelId,
          (int)config.playfieldCards.size(),
          (int)config.stackCards.size());

    return config;
}

std::string LevelConfigLoader::getLevelConfigPath(int levelId)
{
    std::ostringstream oss;
    oss << "configs/level_" << levelId << ".json";
    return oss.str();
}
