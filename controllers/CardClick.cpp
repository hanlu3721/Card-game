#include "CardClick.h"
#include "services/CardMatch.h"
#include "services/CardChange.h"
#include "models/CardRecord.h"

USING_NS_CC;
Vec2 CardClick::_targetPos = Vec2::ZERO; // 初始化
std::unordered_map<Node*, CardArea> CardClick::_cardAreaMap;
int CardClick::topZ = 1000; // 初始顶层

// 所有卡牌规则：移动时置顶
int CardClick::moveCardWithTop(Node* card, const Vec2& pos, float time)
{
    if (!card) return -1;
    int assignedZ = ++CardClick::topZ;
    card->setLocalZOrder(assignedZ);
    auto moveAction = MoveTo::create(time, pos);
    card->runAction(moveAction);
    return assignedZ;
}

// 上半区卡牌移动规则
void CardClick::bindClickEvents(const std::vector<Node*>& cards, const Vec2& targetPos)
{
    _targetPos = targetPos;    //目标位置牌堆（右侧下）
    // 绑定上半区卡牌点击事件
    for (auto cardNode : cards)
    {
        _cardAreaMap[cardNode] = CardArea::TopArea;    // 记录区域     
        auto listener = EventListenerTouchOneByOne::create();  // 创建点击事件     
        listener->setSwallowTouches(true);    // 防止穿透
        //设置触摸开始回调函数
        listener->onTouchBegan = [](Touch* touch, Event* event) {
            return CardClick::onCardTouchBegan(touch, event);
            };
        //设置触摸结束回调函数
        listener->onTouchEnded = [](Touch* touch, Event* event) {
            CardClick::onCardTouchEnded(touch, event);
            };
        //绑定监听器（卡牌节点）
        Director::getInstance()->getEventDispatcher()
            ->addEventListenerWithSceneGraphPriority(listener, cardNode);
    }
}

// 下半区卡牌移动规则
void CardClick::bindClickEventsForLeftBottom(const std::vector<Node*>& cards, const Vec2& targetPos)
{
    _targetPos = targetPos;    // 目标位置
    CardChange::order(cards);
    // 绑定下半区左侧卡牌点击事件
    for (auto cardNode : cards)
    {
        _cardAreaMap[cardNode] = CardArea::LeftBottom;    // 记录区域   
        auto listener = EventListenerTouchOneByOne::create();    // 创建点击事件     
        listener->setSwallowTouches(true);    // 防止穿透
        //设置触摸开始回调函数
        listener->onTouchBegan = [](Touch* touch, Event* event) {
            return CardClick::onCardTouchBegan(touch, event);
            };
        //设置触摸结束回调函数
        listener->onTouchEnded = [](Touch* touch, Event* event) {
            CardClick::onCardTouchEnded(touch, event);
            };
        //绑定监听器（卡牌节点）
        Director::getInstance()->getEventDispatcher()
            ->addEventListenerWithSceneGraphPriority(listener, cardNode);
    }
}

// 触摸开始
bool CardClick::onCardTouchBegan(Touch* touch, Event* event)
{
    auto target = static_cast<Node*>(event->getCurrentTarget());
    Vec2 locationInNode = target->convertToNodeSpaceAR(touch->getLocation()); // 锚点坐标
    Size size = target->getContentSize();
    Rect rect(-size.width / 2, -size.height / 2, size.width, size.height); // 中心点为基准

    if (rect.containsPoint(locationInNode))
    {
        int rank = target->getTag();
        CardMatch::setClickPoint(rank);
        target->setScale(1.05f);
        return true;
    }
    return false;
}

// 触摸结束
void CardClick::onCardTouchEnded(Touch* touch, Event* event)
{
    auto target = static_cast<Node*>(event->getCurrentTarget());
    target->setScale(1.0f);  // 卡牌还原原大小 
    target->setLocalZOrder(999);    // 卡牌置顶 
    auto area = _cardAreaMap[target];    // 获取区域
    bool canMove = false;    // 设置移动条件（返回值） 
    int currentRank = target->getTag();   // 重新设置当前卡牌的点数
    CardMatch::setClickPoint(currentRank); // 重新设置，保证是最新的
    // 判断区域
    if (area == CardArea::TopArea)
    {
        //调用cardmatch进行比较
        if (abs(currentRank - CardMatch::getRightBottomPoint()) == 1) {
            canMove = true;
            CardMatch::setRightBottomPoint(currentRank);
        }
    }
    else if (area == CardArea::LeftBottom)
    {
        if (!CardChange::canClick(target)) {
            canMove = false;
        }
        else {
            canMove = true;
            CardMatch::setRightBottomPoint(currentRank);
        }
    }
    if (canMove)
    {
        int oldRightBottom = CardMatch::getRightBottomPoint();  //移动前保存旧的点数
        int oldIndex = CardChange::getNextIndex(); // 先保存当前可点击牌的索引
        // 保存移动前状态
        Vec2 oldPos = target->getPosition();
        int oldZ = target->getLocalZOrder();
        int prevRightBottom = CardMatch::getRightBottomPoint(); // 这是回退时要恢复的值
        int assignedZ = CardClick::moveCardWithTop(target, _targetPos, 0.3f);       // 移动并置顶
        // 保存历史记录
        CardRecord::addRecord(target,
            target->getPosition(),
            target->getLocalZOrder(),
            _targetPos,
            999,
            oldRightBottom,
            oldIndex);
        CardMatch::setRightBottomPoint(currentRank);   // 更新右下角点数为当前卡牌点数
    }
}

// 执行回退逻辑
void CardClick::bindBackButtonClick(Node* buttonNode) {
    // 一个触摸事件
    auto listener = EventListenerTouchOneByOne::create();
    listener->setSwallowTouches(true);
    //触摸事件开始
    listener->onTouchBegan = [buttonNode](Touch* touch, Event* event) {
        Vec2 locationInNode = buttonNode->convertToNodeSpace(touch->getLocation());//获取节点按钮
        //获取按钮范围
        Size s = buttonNode->getContentSize();
        Rect rect(0, 0, s.width, s.height);
        return rect.containsPoint(locationInNode);
        };
    listener->onTouchEnded = [](Touch* touch, Event* event) {
        CardRecord::undoLast();
        };
    buttonNode->getEventDispatcher()->addEventListenerWithSceneGraphPriority(listener, buttonNode);
}