#include "../include/army_manager.h"
#include "../include/enemy.h"



namespace abyss {

// 在这里实现管理类
shared_ptr<Unit> attackenemystage1(vector<shared_ptr<Unit>> &units)
{
    vector <shared_ptr<Unit>>temp;
    copy_if(units.begin(),units.end(),back_inserter(temp),[](shared_ptr<Unit> u){return !u->IsHero()&&u->Alive();});
    if(temp.size()==0) return nullptr;
    auto it=temp[0];
    return it;
}
shared_ptr<Unit> attackherostage3(vector<shared_ptr<Unit>> &units)
{
    vector <shared_ptr<Unit>>temp;
    copy_if(units.begin(),units.end(),back_inserter(temp),[](shared_ptr<Unit> u){return u->Alive()&&u->IsHero();});
    if(temp.size()==0) return nullptr;
    for(int i=0;i<temp.size();i++)
    {
        shielder*temp1=dynamic_cast<shielder*>(temp[i].get());
        if(temp1!=nullptr) return temp[i];
    }
    auto it=temp[0];
    return it;
}
shared_ptr<Unit> attackhero(vector<shared_ptr<Unit>> &units)
{
    vector <shared_ptr<Unit>>temp;
    copy_if(units.begin(),units.end(),back_inserter(temp),[](shared_ptr<Unit> u){return u->Alive()&&u->IsHero();});
    if(temp.size()==0) return nullptr;
    for(int i=0;i<temp.size();i++)
    {
        shielder*temp1=dynamic_cast<shielder*>(temp[i].get());
        if(temp1!=nullptr) return temp[i];
    }
    auto it=max_element(temp.begin(),temp.end(),[](shared_ptr<Unit> u1,shared_ptr<Unit> u2){return u1->Hp()<u2->Hp();});
    return *it;
}
shared_ptr<Unit> attackenemy(vector<shared_ptr<Unit>> &units)
{
    vector <shared_ptr<Unit>>temp;
    copy_if(units.begin(),units.end(),back_inserter(temp),[](shared_ptr<Unit> u){return !u->IsHero()&&u->Alive();});
    if(temp.size()==0) return nullptr;
    auto it=min_element(temp.begin(),temp.end(),[](shared_ptr<Unit> u1,shared_ptr<Unit> u2){return u1->Hp()<u2->Hp();});
    return *it;
}
shared_ptr<Unit>attackenemystage2(vector<shared_ptr<Unit>> &units)
{
    for(int i=0;i<units.size();i++)
    {
        fashi*temp=dynamic_cast<fashi*>(units[i].get());
        if(temp!=nullptr&&temp->Alive()) return units[i];
    }
    return attackenemy(units);
}
shared_ptr<Unit>attackenemystage3(vector<shared_ptr<Unit>> &units)
{
    vector<shared_ptr<Unit>>temp;
    copy_if(units.begin(),units.end(),back_inserter(temp),[](shared_ptr<Unit> u){return !u->IsHero()&&u->Alive();});
    if(temp.size()==1) return temp[0];
    if(temp.size()==2&&temp[1]->Alive()) return temp[0];
    return nullptr;
}
rocked rockpointer;


  void battle:: SpawnEnemy(const std::string& id, const std::string& name,int hp, int atk)
  {
    play.push_back(make_shared<enemy>(id, name, hp, atk));
    play.back()->Announce();
  }
  void battle::SpawnEnemyUnit(std::shared_ptr<class Unit> unit)
  {
    play.push_back(unit);
    unit->Announce();
  }
  vector<class Unit*> battle::AliveOf(bool hero_side)
  {
    vector<Unit*> alive;vector<Unit*> temp;
    for(int i=0;i<play.size();i++)
    {
        temp.push_back(play[i].get());
    }
    copy_if(temp.begin(),temp.end(),back_inserter(alive),[hero_side](Unit *a){return a->IsHero() == hero_side&& a->Alive();});
    return alive;
  }
  void battle::Petrify(const std::string& unit_id, int turns)
  {
    auto it=find_if(play.begin(),play.end(),[unit_id](shared_ptr<Unit> a){return a->Id() == unit_id;});
    if(it!=play.end())
    {
        rockpointer.rockid=*it;
        rockpointer.rocktime=2;
    }
  }



}  // namespace abyss
