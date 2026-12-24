// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"
using namespace std;

namespace abyss {

// 在这里声明你的敌人类型
int kangxing(int damage,double x);
class enemy : public Unit
{
    public:
    double kang;
    enemy(string name,string type,int hp,int atk) : Unit(name,type,hp,atk) ,kang(1){}
    bool IsHero()  const override;
    int Power()const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int a)  override;
};
class fashi: public enemy
{
    public:
    fashi():enemy("mage","深渊法师",130,15){}
    void OnTurn(BattleContext& ctx) override;
    void giveheal(Unit*u);
};
class guard: public enemy
{
    public:
    guard(string name):enemy(name,"骨甲卫士",75,18){kang=0.7;}
};
class dragon: public enemy
{
    public:
    dragon():enemy("dragon","深渊巨龙",360,32),s(ice){}
    typedef enum
    {
        ice,fire,rock
    }state;
    state s;
    void turnstate(BattleContext &ctx);
    int getatk();
    double getkang();
    int TakeDamage(int a)  override;
    void OnTurn(BattleContext& ctx) override;
};
class dragonsoul:public enemy
{
    public:
    dragonsoul():enemy("soul","龙灵",90,28){kang=0.7;}
};


}  // namespace abyss

#endif  // ENEMY_H_
