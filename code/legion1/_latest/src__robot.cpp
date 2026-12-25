#include "robot.h"

namespace abyss {

// 在这里实现三个我方单位
bool hero::IsHero() const { return true; }
int hero::Power() const { return atk_; }
void hero::OnTurn(BattleContext& ctx){return;}
int hero::TakeDamage(int damage)
{
    int actual=max(0,damage-hu);
    int real=min(hp_,actual);
    hp_-=real;
    return real;
}
void healer::giveheal(shared_ptr<Unit> u){u->Heal(15);}

}  // namespace abyss
