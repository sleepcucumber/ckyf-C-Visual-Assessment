// 所有敌方单位的类声明
#ifndef ENEMY_H_
#define ENEMY_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的敌人类型

//哥布林/骷髅弓箭手（第一关）召唤骷髅（第二关）
Class EzEnemy : public Unit{
    EzEnemy(std::string id, std::string name, int hp, int atk);   
    ~EzEnemy() override;
    bool IsHero() const override;
    void Onturn (BattleContext& ctx) override;
}

//深渊法师（第二关，召唤，治疗）
Class Mage : public Unit{
    Mage(std::string id, std::string name, int hp, int atk);
    ~Mage() override;
    bool IsHero() const override;
    void Onturn (BattleContext& ctx) override;
    void Summon(std::shared_ptr<int> enm_cnt);
    int Recover(std::unique_ptr<Unit> enm);
}
//骨甲卫士（第二关，带物理抗性，重写takedamage）
Class Sage : public Unit{
    Sage(std::string id, std::string name, int hp, int atk);
    ~Mage() override;
    bool IsHero() const override;
    void Onturn (BattleContext& ctx) override;
    int TakeDamage(int damage) override;
}
//深渊巨龙（第三关，三形态，改变：物抗，攻击，有物抗无护甲，切形态时为我方施加石化）

//龙灵（第三关，巨龙血量小于等于25%时出现，为巨龙回满血量，有物抗，施加灵魂侵蚀，出现后在场时巨龙不攻击但换形态并对hero施加石化）




}  // namespace abyss

#endif  // ENEMY_H_
