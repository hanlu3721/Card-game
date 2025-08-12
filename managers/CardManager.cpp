#include "CardManager.h"
#include <algorithm> // for std::shuffle

// 随机洗牌规则
std::vector<CardConfig> CardManager::generateShuffledCards(int count, int startRank)
{
    std::vector<CardConfig> cards;
    for (int i = 0; i < count; ++i)
    {
        CardConfig cardConfig;
        cardConfig.suit = static_cast<Suit>(i % 4); // 花色循环
        cardConfig.rank = startRank + i;            // 点数递增
        cards.push_back(cardConfig);
    }
    std::shuffle(cards.begin(), cards.end(), _getRandomEngine());   // 洗牌
    return cards;
}
// 梅森旋转随机数引擎
std::mt19937& CardManager::_getRandomEngine()
{
    static std::random_device rd;
    static std::mt19937 engine(rd());
    return engine;
}