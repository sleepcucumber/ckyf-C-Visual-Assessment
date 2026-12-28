#include "army_manager.h"
#include <vector>
#include "robot.h"
#include "enemy.h"
namespace abyss {


    UnitList::UnitList(settle stage) {
        std::size_t s = (stage.idlst).size();
        std::shared_ptr<Unit> x;
        for(std::size_t i = 0;i<s;i++)
        {
            if(stage.idlst[i] == "warrior")
            {
                x = std::make_shared<Warrior>(stage.idlst[i],stage.namelst[i],stage.hplst[i],stage.atklst[i]);
            }
            else if(stage.idlst[i] == "shield")
            {
                x = std::make_shared<Shield>(stage.idlst[i],stage.namelst[i],stage.hplst[i],stage.atklst[i]);
            }
            else if(stage.idlst[i] == "cleric")
            {
                x = std::make_shared<Cleric>(stage.idlst[i],stage.namelst[i],stage.hplst[i],stage.atklst[i]);
            }
            else if(stage.idlst[i] == "mage")
            {
                x = std::make_shared<Mage>(stage.idlst[i],stage.namelst[i],stage.hplst[i],stage.atklst[i]);
            }
            else if(stage.idlst[i] == "sg1" || stage.idlst[i] == "sg2")
            {
                x = std::make_shared<Sage>(stage.idlst[i],stage.namelst[i],stage.hplst[i],stage.atklst[i]);
            }
            else if(stage.idlst[i] == "dragon")
            {
                x = std::make_shared<Dragon>(stage.idlst[i],stage.namelst[i],stage.hplst[i],stage.atklst[i]);
            }
            else
            {
                x = std::make_shared<EzEnemy>(stage.idlst[i],stage.namelst[i],stage.hplst[i],stage.atklst[i]);
            }
            //后补龙灵和龙和骨甲，先测试第一关
            lst_.push_back(x);
        }
    }
    UnitList::~UnitList() =default;
    void UnitList::Addskel(const std::string& id,const std::string& name,int hp,int atk) {
        auto x = std::make_shared<EzEnemy>(id,name,hp,atk);
        lst_.push_back(x);    
    } 

    void UnitList::DragonSoul(std::shared_ptr<class Unit> unit){
        lst_.push_back(unit);
    }
    std::vector<class Unit*> UnitList::findalive(){
        std::vector<class Unit*> output;
        for(auto x : lst_)
        { 
            if(x->Alive())
            {
                auto out = x.get();
                output.push_back(out);
            }
        }
        return output;
    }
};



 // namespace abyss
