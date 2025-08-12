#ifndef __CARD_MANAGER_H__
#define __CARD_MANAGER_H__

#include <vector>
#include <random>
#include "configs/GameConfig.h"  
#include "cocos2d.h"

//生成并打乱卡牌
class CardManager
{
public:

    static std::vector<CardConfig> generateShuffledCards(int count, int startRank = 1);    // 获取一组打乱后的卡牌配置

private:

    static std::mt19937& _getRandomEngine();
};

#endif // __CARD_MANAGER_H__