// 军队管理类：所有单位的增删查改
#ifndef ARMY_MANAGER_H_
#define ARMY_MANAGER_H_

#include <memory>
#include <string>
#include <vector>

#include "unit.h"
#include "robot.h"
using namespace std;

namespace abyss {

// 在这里声明你的管理类
shared_ptr<Unit> attackhero(vector<shared_ptr<Unit>> &units);
shared_ptr<Unit> attackenemy(vector<shared_ptr<Unit>> &units);
shared_ptr<Unit> attackenemystage2(vector<shared_ptr<Unit>> &units);
shared_ptr<Unit> attackenemystage3(vector<shared_ptr<Unit>> &units);

}  // namespace abyss

#endif  // ARMY_MANAGER_H_
