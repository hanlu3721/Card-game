#include "GameConfig.h"

const char* GameConfig::kCardBaseImage = "res/card_general.png";
const char* GameConfig::kBtnBackImage = "HelloWorld.png";

//上半区六张牌
std::vector<cocos2d::Vec2> GameConfig::kTopPositions = {
    {250,1500},
    {300,1300},
    {350,1100},
    {850,1500},
    {800,1300},
    {750,1100}
};
//下半区左两张牌
std::vector<cocos2d::Vec2> GameConfig::kLeftBottomPositions = {
    {250,500},
    {400,500}
};
//下半区右一张牌
std::vector<cocos2d::Vec2> GameConfig::kRightBottomPositions = {
    {700,500}
};
cocos2d::Vec2 GameConfig::kBackBtnPosition = { 850, 200 }; // 返回按钮位置

// 生成52张牌
std::vector<CardConfig> GameConfig::createDeck() {
    std::vector<CardConfig> deck;
    for (int s = 0; s < 4; ++s) {      // 四种花色
        for (int r = 1; r <= 13; ++r) { // 1~13（A-K）
            deck.emplace_back(static_cast<Suit>(s), r);
        }
    }
    return deck;
}