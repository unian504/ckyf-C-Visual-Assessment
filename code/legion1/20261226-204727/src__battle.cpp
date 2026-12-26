#include "battle.h"
#include "../include/army_manager.h"
#include "../include/robot.h"
#include "../include/enemy.h"
#include "../include/stages.h"
#include "../include/report.h"

namespace abyss {

// 在这里实现三关的主循环
shared_ptr<Unit> getmin()
{
    vector<shared_ptr<Unit>> temp;
    copy_if(play.begin(),play.end(),back_inserter(temp),[](auto &p){return p->Alive()&&p->IsHero();});
    if(temp.empty()) return nullptr;
    auto it=min_element(temp.begin(),temp.end(),[](auto &p1,auto &p2){return p1->Hp()<p2->Hp();});
    return *it;
}
bool win()
{
    vector<shared_ptr<Unit>> temp;
    copy_if(play.begin(),play.end(),back_inserter(temp),[](auto &p){return !p->IsHero();});
    return all_of(temp.begin(),temp.end(),[](auto &p){return !p->Alive();});
}
bool lose()
{
    vector<shared_ptr<Unit>> temp;
    copy_if(play.begin(),play.end(),back_inserter(temp),[](auto &p){return p->IsHero();});
    return all_of(temp.begin(),temp.end(),[](auto &p){return !p->Alive();});
}
void RunAllStages()
{
    battle ctx;
    StageMark(1,"stage1");
    stage1();
    while(!win()&&!lose())
    {
        for(int i=0;i<play.size();i++)
        {
            if(!play[i]->Alive()) continue;
            bool t=play[i]->IsHero();
            if(t)
           {
              if(i==2)
              {
                auto h=dynamic_cast<healer*>(play[i].get());
                if(!h) continue;
                h->giveheal(getmin());
              }
              else
              {
                auto it=attackenemystage1(play);
                if(!it) continue;
                auto dmg=it->TakeDamage(play[i]->Atk());
                Attack(play[i]->Id(),it->Id(),dmg);
                if(!it->Alive()) Die(it->Id());
              }
            }
            else
            {
                auto it=attackhero(play);
                if(!it) continue;
                auto dmg=it->TakeDamage(play[i]->Atk());
                Attack(play[i]->Id(),it->Id(),dmg);
                if(!it->Alive()) Die(it->Id());
            }
        }
    }
    bool a=lose();
    while(!play.empty()) play.pop_back();
    if(a)  cout<<"LOSE"<<endl;
    else cout<<"WIN"<<endl;
}

}  // namespace abyss
