#pragma once
#include "cocos2d.h"
#include "configs/GameConfig.h"

class CardViews : public cocos2d::Node {
public:
    //宏生成
    CREATE_FUNC(CardViews);

    //用CardConfig创建牌
    static CardViews* createCard(const CardConfig& config);

    // 覆写 init
    virtual bool init() override {
        if (!Node::init()) return false;
        return true;
    }
};