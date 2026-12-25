// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"
using namespace std;

namespace abyss {

// 在这里声明你的三个我方单位类
class hero:public Unit
{
  public:
  int hu;
  hero(string id,string name,int hp,int atk):Unit(id,name,hp,atk),hu(0){}
  bool IsHero()  const override;
  int Power()const override;
  void OnTurn(BattleContext& ctx) override;
  int TakeDamage(int damage) override;
};
class sword:public hero
{
    public:
    sword():hero("warrior","卡尔文",150,24){hu=2;}
};
class shielder:public hero
{
    public:
    shielder():hero("shield","布莱恩",180,11){hu=4;}
};

class healer:public hero
{
    public:
    healer():hero("cleric","艾琳",130,4){}
    void giveheal(shared_ptr<Unit> unit);
};


}  // namespace abyss

#endif  // ROBOT_H_
