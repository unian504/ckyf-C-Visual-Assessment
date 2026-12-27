#include "../include/enemy.h"


using namespace std;

namespace abyss {

// 在这里实现所有敌人类型
Unit* getmax(BattleContext &x)
{
    vector<Unit*> temp=x.AliveOf(true);
    if(temp.empty()) return nullptr;
    auto it=max_element(temp.begin(),temp.end(),[](Unit*a,Unit*b){return a->Hp()<b->Hp();});
    return *it;
}
int kangxing(int damage,double x){return int(damage*x);}
bool enemy::IsHero()const{return false;}
int enemy::Power() const { return atk_; }
void enemy::OnTurn(BattleContext& ctx){return;}
void fashi::giveheal(shared_ptr<Unit> u){u->Heal(14);}
void fashi::OnTurn(BattleContext& ctx)
{
    shared_ptr<Unit> u=make_shared<enemy>("skel1","召唤骷髅",35,11);
    ctx.SpawnEnemyUnit(u);
}
int enemy::TakeDamage(int damage)
{
    int actual=kangxing(damage,kang);
    int real=min(hp_,actual);
    hp_-=real;
    return real;
}


void dragon::turnstate(BattleContext &ctx)
{
    Unit* u=getmax(ctx);
    if(u!=nullptr) ctx.Petrify(u->Id(),2);
    if(s==ice) s=fire;
    else if(s==fire) s=rock;
    else s=ice;
}
double dragon::getkang()
{
    if(s==ice) return 0.5;
    if(s==fire) return 1.0;
    else return 0.9;
}
int dragon::getatk()
{
    if(s==ice) return Atk()*0.7;
    if(s==fire) return Atk()*1.5;
    else return Atk()*1.0;
}
int dragon::TakeDamage(int damage)
{
    int actual=kangxing(damage,getkang());
    int real=min(hp_,actual);
    hp_-=real;
    return real;
}
 void dragon::OnTurn(BattleContext& ctx)
 {
    
    shared_ptr<Unit> u=make_shared<dragonsoul>();
    ctx.SpawnEnemyUnit(u);
    Heal(max_hp_-hp_);
 }
}  // namespace abyss
