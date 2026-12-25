#include "army_manager.h"
#include "enemy.h"

namespace abyss {

// 在这里实现管理类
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
    if(temp.size()==2&&temp[1]->Alive()) return temp[1];
    return nullptr;
}


}  // namespace abyss
