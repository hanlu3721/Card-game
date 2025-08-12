#include "CardViews.h"
#include <string>

USING_NS_CC;

CardViews* CardViews::createCard(const CardConfig& config) {
    auto cardViews = CardViews::create();

    // 创建底牌
    auto base = Sprite::create(GameConfig::kCardBaseImage);

    //底牌名称为base
    base->setName("base");
    cardViews->addChild(base);

    // 让CardViews本身的点击区域和底牌一样大
    cardViews->setContentSize(base->getContentSize());

    // 共用的边距
    float margin = 5.0f;

    // 创建大数字，判断花色
    bool isRed = (config.suit == Suit::HEARTS || config.suit == Suit::DIAMONDS);
    std::string colorPrefix = isRed ? "big_red_" : "big_black_";

    // 拼接路径
    std::string basePath = "res/number/" + colorPrefix;

    // 创建大数字
    std::string rankFile;
    switch (config.rank) {
    case 1:  rankFile = basePath + "A.png"; break;
    case 2:  rankFile = basePath + "2.png"; break;
    case 3:  rankFile = basePath + "3.png"; break;
    case 4:  rankFile = basePath + "4.png"; break;
    case 5:  rankFile = basePath + "5.png"; break;
    case 6:  rankFile = basePath + "6.png"; break;
    case 7:  rankFile = basePath + "7.png"; break;
    case 8:  rankFile = basePath + "8.png"; break;
    case 9:  rankFile = basePath + "9.png"; break;
    case 10: rankFile = basePath + "10.png"; break;
    case 11: rankFile = basePath + "J.png"; break;
    case 12: rankFile = basePath + "Q.png"; break;
    case 13: rankFile = basePath + "K.png"; break;
    default: rankFile = std::to_string(config.rank) + ".png"; break;
    }
    auto rankSprite = Sprite::create(rankFile);

    // 大数字在中心
    rankSprite->setPosition(Vec2(0, 0));
    cardViews->addChild(rankSprite);

    // 创建小数字,判断花色
    std::string SmallcolorPrefix = isRed ? "small_red_" : "small_black_";

    // 拼接路径
    std::string SmallbasePath = "res/number/" + SmallcolorPrefix;

    //创建小数字
    std::string SmallrankFile;
    switch (config.rank) {
    case 1:  SmallrankFile = SmallbasePath + "A.png"; break;
    case 2:  SmallrankFile = SmallbasePath + "2.png"; break;
    case 3:  SmallrankFile = SmallbasePath + "3.png"; break;
    case 4:  SmallrankFile = SmallbasePath + "4.png"; break;
    case 5:  SmallrankFile = SmallbasePath + "5.png"; break;
    case 6:  SmallrankFile = SmallbasePath + "6.png"; break;
    case 7:  SmallrankFile = SmallbasePath + "7.png"; break;
    case 8:  SmallrankFile = SmallbasePath + "8.png"; break;
    case 9:  SmallrankFile = SmallbasePath + "9.png"; break;
    case 10: SmallrankFile = SmallbasePath + "10.png"; break;
    case 11: SmallrankFile = SmallbasePath + "J.png"; break;
    case 12: SmallrankFile = SmallbasePath + "Q.png"; break;
    case 13: SmallrankFile = SmallbasePath + "K.png"; break;
    default: SmallrankFile = std::to_string(config.rank) + ".png"; break;
    }
    auto SmallrankSprite = Sprite::create(SmallrankFile);

    //小数字在左上角
    SmallrankSprite->setAnchorPoint(Vec2(0, 1)); // 左上角锚点
    SmallrankSprite->setPosition(Vec2(margin + 10, base->getContentSize().height - margin - 10));
    base->addChild(SmallrankSprite);

    // 创建花色
    std::string suitFile;
    switch (config.suit) {
    case Suit::HEARTS:   suitFile = "res/suits/heart.png"; break;
    case Suit::DIAMONDS: suitFile = "res/suits/diamond.png"; break;
    case Suit::CLUBS:    suitFile = "res/suits/club.png"; break;
    case Suit::SPADES:   suitFile = "res/suits/spade.png"; break;
    }
    auto suitSprite = Sprite::create(suitFile);

    // 图案在右上角
    suitSprite->setAnchorPoint(Vec2(1, 1)); // 右上角锚点
    suitSprite->setPosition(Vec2(base->getContentSize().width - margin, base->getContentSize().height - margin - 10));
    base->addChild(suitSprite);

    return cardViews;
}