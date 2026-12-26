#include "army_manager.h"
#include "stages.h"
namespace abyss {

// 在这里实现管理类
class  UnitList{ 
    private:
    std::vector<std::shared_ptr<Unit>> lst_; 
    int skelid_;
    public:
    UnitList(settle stage) : skelid_(1){
        //做到怪物初始化
    }
    ~UnitList() =default;
    void Addskel() {
        //专门负责召唤骷髅
    } //搭配SpawnEnemy使用；实现SE内部应该调用Add。Announce在怪物本身构造时调用，不单独SPAWN.
    void* Popunit(){
        //死亡时移除shared指针并析构
    }
    void* DragonSoul(){

    }
    std::vector<class Unit*> findalive(bool hero_side){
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



}  // namespace abyss
