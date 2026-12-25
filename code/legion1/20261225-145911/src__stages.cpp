// 三关的敌人配置
//
// 每一关的敌人名单与数值见左侧任务简报的「关卡设计表」。
// 你要自己设计一种数据结构，把三关的配置表达出来。
#include "include/robot.h"
#include "include/enemy.h"
#include "include/stages.h"

namespace abyss {

// 在这里定义三关的配置
vector<shared_ptr<Unit>> play;
void init()
{
    play.clear();
    shared_ptr<Unit> warrior=make_shared<sword>();
    shared_ptr<Unit> shield=make_shared<shielder>();
    shared_ptr<Unit> cleric=make_shared<healer>();
    play.push_back(warrior);
    play.push_back(shield);
    play.push_back(cleric);
}
void stage1()
{
    init();
    shared_ptr<Unit> gob1=make_shared<enemy>("gob1","哥布林",55,16);
    shared_ptr<Unit> gob2=make_shared<enemy>("gob2","哥布林",55,16);
    shared_ptr<Unit> a1=make_shared<enemy>("a1","骷髅弓箭手",40,12);
    shared_ptr<Unit> a2=make_shared<enemy>("a2","骷髅弓箭手",40,12);
    shared_ptr<Unit> a3=make_shared<enemy>("a3","骷髅弓箭手",40,12);
    play.push_back(gob1);
    play.push_back(gob2);
    play.push_back(a1);
    play.push_back(a2);
    play.push_back(a3);
    for (int i = 0; i < play.size(); i++) play[i]->Announce();
}
void stage2()
{
    init();
    shared_ptr<Unit> mage=make_shared<fashi>();
    shared_ptr<Unit> sg1=make_shared<guard>("sg1");
    shared_ptr<Unit> sg2=make_shared<guard>("sg2");
    play.push_back(mage);
    play.push_back(sg1);
    play.push_back(sg2);
    for (int i = 0; i < play.size(); i++) play[i]->Announce();
}
void stage3()
{
    init();
    shared_ptr<Unit> boss=make_shared<dragon>();
    play.push_back(boss);
    for (int i = 0; i < play.size(); i++) play[i]->Announce();
}

}  // namespace abyss
