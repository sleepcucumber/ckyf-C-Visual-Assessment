// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的敌人类型

//哥布林/骷髅弓箭手（第一关）召唤骷髅（第二关）
class EzEnemy : public Unit{
    public:
    EzEnemy(std::string id, std::string name, int hp, int atk);   
    ~EzEnemy() override;
    bool IsHero() const override;
    void OnTurn (BattleContext& ctx) override;
};

//深渊法师（第二关，召唤，治疗）(召唤骷髅id法师自己记)
class Mage : public Unit{
    int turn_;
    int skelid_;
    public:
    Mage(std::string id, std::string name, int hp, int atk);
    ~Mage() override;
    bool IsHero() const override;
    void OnTurn (BattleContext& ctx) override;
    void Summon(BattleContext& ctx);
    void Recover(BattleContext& ctx);
};
//骨甲卫士（第二关，带物理抗性，重写takedamage）
class Sage : public Unit{
    public:
    Sage(std::string id, std::string name, int hp, int atk);
    ~Sage() override;
    bool IsHero() const override;
    void OnTurn (BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};
//深渊巨龙（第三关，三形态，改变：物抗，攻击，有物抗无护甲，切形态时为我方施加石化）
class Dragon : public Unit{
    int form_; //1冰霜，2烈焰，3岩石;构造时默认1
    int turn_; //记录回合数，默认为0
    int resist_; //100倍/100
    int power_;
    public:
    Dragon(std::string id, std::string name, int hp, int atk);
    ~Dragon() override;
    bool IsHero() const override;
    void OnTurn (BattleContext& ctx) override;
    int TakeDamage(int damage) override;
    int Power() const override;
    void Change(BattleContext& ctx); //改变形态
};


//龙灵（第三关，巨龙血量小于等于25%时出现，为巨龙回满血量，有物抗，施加灵魂侵蚀，出现后在场时巨龙不攻击但换形态并对hero施加石化）
class Soul : public Unit{
    public :
    Soul(std::string id, std::string name, int hp, int atk);//构造时应该触发一下巨龙的HEAL,类似recover，所以需要battlecontext
    ~Soul() override;
    bool IsHero() const override;
    void OnTurn (BattleContext& ctx) override;
    int TakeDamage(int damage) override;
};



}  // namespace abyss


#endif  // ENEMY_H
