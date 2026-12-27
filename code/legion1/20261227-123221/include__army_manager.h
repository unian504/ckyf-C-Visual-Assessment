// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"
#include "robot.h"
#include "stages.h"
using namespace std;

namespace abyss {

// 在这里声明你的管理类
shared_ptr<Unit> attackherostage3(vector<shared_ptr<Unit>> &units);
shared_ptr<Unit> attackenemystage1(vector<shared_ptr<Unit>> &units);
shared_ptr<Unit> attackhero(vector<shared_ptr<Unit>> &units);
shared_ptr<Unit> attackenemy(vector<shared_ptr<Unit>> &units);
shared_ptr<Unit> attackenemystage2(vector<shared_ptr<Unit>> &units);
shared_ptr<Unit> attackenemystage3(vector<shared_ptr<Unit>> &units);
struct rocked
{
    weak_ptr<Unit> rockid;
    int rocktime=0;
};
extern rocked rockpointer;
class battle:public BattleContext
{
  public:
  void SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk);
  void SpawnEnemyUnit(std::shared_ptr<class Unit> unit);
  vector<class Unit*> AliveOf(bool hero_side);
  void Petrify(const std::string& unit_id, int turns);
};

}  // namespace abyss

#endif  // ARMY_MANAGER_H_
