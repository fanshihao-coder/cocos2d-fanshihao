#pragma once
#include <string>

/**
 * @file CardResConfig.h
 * @brief 卡牌 UI 资源配置
 *
 * 定义卡牌图片资源的路径规则和背面图片路径。
 * 属于 configs 层，仅提供静态资源路径配置，不含业务逻辑。
 */
struct CardResConfig
{
    /**
     * @brief 获取卡牌底板图片路径（正面/背面共用）
     * @return 底板路径 "card_general.png"
     */
    static std::string getCardBasePath()
    {
        return "card_general.png";
    }

    /**
     * @brief 生成卡牌正面图片资源路径
     * @param suitName  花色名称字符串（"clubs" / "diamonds" / "hearts" / "spades"）
     * @param faceName  点数名称字符串（"ace" / "2" / ... / "king"）
     * @return 资源相对路径，例如 "cards/clubs_ace.png"
     */
    static std::string getCardFrontPath(const std::string& suitName,
                                        const std::string& faceName)
    {
        return "cards/" + suitName + "_" + faceName + ".png";
    }

    /**
     * @brief 获取卡牌背面图片资源路径（使用底板图片）
     * @return 背面图片路径 "card_general.png"
     */
    static std::string getCardBackPath()
    {
        return "card_general.png";
    }

    /**
     * @brief 获取大号数字图片路径
     * @param color     颜色（"black" / "red"）
     * @param faceName  点数简称（"A" / "2" / ... / "K"）
     * @return 例如 "number/big_black_A.png"
     */
    static std::string getBigNumberPath(const std::string& color,
                                        const std::string& faceName)
    {
        return "number/big_" + color + "_" + faceName + ".png";
    }

    /**
     * @brief 获取小号数字图片路径
     * @param color     颜色（"black" / "red"）
     * @param faceName  点数简称（"A" / "2" / ... / "K"）
     * @return 例如 "number/small_red_2.png"
     */
    static std::string getSmallNumberPath(const std::string& color,
                                          const std::string& faceName)
    {
        return "number/small_" + color + "_" + faceName + ".png";
    }

    /**
     * @brief 获取花色图标路径
     * @param suitName 花色名（"clubs" / "diamonds" / "hearts" / "spades"）
     * @return 例如 "suits/club.png"（自动去掉末尾 's'）
     */
    static std::string getSuitIconPath(const std::string& suitName)
    {
        std::string baseName = suitName;
        if (!baseName.empty() && baseName.back() == 's')
            baseName.pop_back();
        return "suits/" + baseName + ".png";
    }

    /**
     * @brief 获取回退按钮图片资源路径
     * @return 回退按钮路径 "ui/btn_undo.png"
     */
    static std::string getUndoBtnPath()
    {
        return "ui/btn_undo.png";
    }
};
