/****************************************************************************
 Copyright (c) 2017-2018 Xiamen Yaji Software Co., Ltd.
 
 http://www.cocos2d-x.org
 
 Permission is hereby granted, free of charge, to any person obtaining a copy
 of this software and associated documentation files (the "Software"), to deal
 in the Software without restriction, including without limitation the rights
 to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 copies of the Software, and to permit persons to whom the Software is
 furnished to do so, subject to the following conditions:
 
 The above copyright notice and this permission notice shall be included in
 all copies or substantial portions of the Software.
 
 THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN
 THE SOFTWARE.
 ****************************************************************************/

#include "HelloWorldScene.h"
#include "SimpleAudioEngine.h"
#include "configs/GameConfig.h"
#include "controllers/CardClick.h" 
#include "views/CardViews.h"
#include "managers/CardManager.h"
#include "services/CardMatch.h"
#include "services/CardChange.h"
#include "models/CardRecord.h"


USING_NS_CC;

Scene* HelloWorld::createScene()
{
    return HelloWorld::create();
}

// Print useful error message instead of segfaulting when files are not there.
static void problemLoading(const char* filename)
{
    printf("Error while loading: %s\n", filename);
    printf("Depending on how you compiled you might have to add 'Resources/' in front of filenames in HelloWorldScene.cpp\n");
}

// on "init" you need to initialize your instance
bool HelloWorld::init()
{
    //////////////////////////////
    // 1. super init first
    if ( !Scene::init() )
    {
        return false;
    }

    auto visibleSize = Director::getInstance()->getVisibleSize();
    Vec2 origin = Director::getInstance()->getVisibleOrigin();

    /////////////////////////////
    // 2. add a menu item with "X" image, which is clicked to quit the program
    //    you may modify it.

    // add a "close" icon to exit the progress. it's an autorelease object
    auto closeItem = MenuItemImage::create(
                                           "CloseNormal.png",
                                           "CloseSelected.png",
                                           CC_CALLBACK_1(HelloWorld::menuCloseCallback, this));

    if (closeItem == nullptr ||
        closeItem->getContentSize().width <= 0 ||
        closeItem->getContentSize().height <= 0)
    {
        problemLoading("'CloseNormal.png' and 'CloseSelected.png'");
    }
    else
    {
        float x = origin.x + visibleSize.width - closeItem->getContentSize().width/2;
        float y = origin.y + closeItem->getContentSize().height/2;
        closeItem->setPosition(Vec2(x,y));
    }

    // create menu, it's an autorelease object
    auto menu = Menu::create(closeItem, NULL);
    menu->setPosition(Vec2::ZERO);
    this->addChild(menu, 1);

    /////////////////////////////
    // 3. add your codes below...

     // 上半区卡牌
    auto topCards = CardManager::generateShuffledCards(6, 1);
    std::vector<Node*> topCardNodes;
    for (int i = 0; i < GameConfig::kTopPositions.size(); ++i) {
        auto cardSprite = CardViews::createCard(topCards[i]);
        cardSprite->setPosition(GameConfig::kTopPositions[i]);
        this->addChild(cardSprite);
        int rank = topCards[i].rank; // 获取点数
        cardSprite->setTag(rank);  // 给节点打上点数标签
        CardMatch::setClickPoint(rank); // 存到CardMatch
        topCardNodes.push_back(cardSprite);  //保存到数组
        cardSprite->setUserData(new int(topCards[i].rank));
    }

    // 下半区左卡牌
    auto leftBottomCards = CardManager::generateShuffledCards(2, 1);
    std::vector<Node*> leftBottomCardNodes;
    if (leftBottomCards.size() > 0) {
        for (int i = 0; i < std::min(GameConfig::kLeftBottomPositions.size(), leftBottomCards.size()); ++i) {
            auto cardSprite = CardViews::createCard(leftBottomCards[i]);
            cardSprite->setPosition(GameConfig::kLeftBottomPositions[i]);
            this->addChild(cardSprite);
            // 添加标签设置 
            int rank = leftBottomCards[i].rank; // 获取点数
            cardSprite->setTag(rank);  // 设置点数标签（事件处理中使用）
            // 保留userData设置
            cardSprite->setUserData(new int(rank));
            leftBottomCardNodes.push_back(cardSprite);
        }
    }

    // 下半区右卡牌
    auto rightBottomCards = CardManager::generateShuffledCards(1, 1); // 返回1张ardConfig数组
    if (!rightBottomCards.empty()) {
        auto cardSprite = CardViews::createCard(rightBottomCards[0]); // 直接取第一张卡牌
        cardSprite->setPosition(GameConfig::kRightBottomPositions[0]); // 设置右下角的位置
        this->addChild(cardSprite);  // 添加到父节点
        int rank = rightBottomCards[0].rank; // 获取点数
        cardSprite->setTag(rank);   // 给节点打上点数标签
        CardMatch::setRightBottomPoint(rank);// 存到 CardMatch
        CardRecord::addRecord(rank);        // 把初始状态加入历史记录
    }

    CardClick::bindClickEvents(topCardNodes, GameConfig::kRightBottomPositions.back()); // 上半区牌绑定点击事件
    CardClick::bindClickEventsForLeftBottom(leftBottomCardNodes, GameConfig::kRightBottomPositions.back()); // 下半区牌绑定点击事件

    // 添加回退按钮
    auto backBtn = Sprite::create(GameConfig::kBtnBackImage);
    std::vector<Node*> backBtnNodes;
    backBtn->setPosition(GameConfig::kBackBtnPosition);
    this->addChild(backBtn, 100);
    CardClick::bindBackButtonClick(backBtn);
    return true;
}

void HelloWorld::menuCloseCallback(Ref* pSender)
{
    //Close the cocos2d-x game scene and quit the application
    Director::getInstance()->end();

    #if (CC_TARGET_PLATFORM == CC_PLATFORM_IOS)
    exit(0);
#endif

    /*To navigate back to native iOS screen(if present) without quitting the application  ,do not use Director::getInstance()->end() and exit(0) as given above,instead trigger a custom event created in RootViewController.mm as below*/

    //EventCustom customEndEvent("game_scene_close_event");
    //_eventDispatcher->dispatchEvent(&customEndEvent);


}
