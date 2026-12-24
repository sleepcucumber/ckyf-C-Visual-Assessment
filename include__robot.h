// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"

namespace abyss {

// 在这里声明你的三个我方单位类
class Warrior : public Unit{
    private:
    int armor_;
    public:
    Warrior(std::string id, std::string name, int hp, int atk,int armor);
    ~Warrior() override;
    bool IsHero() const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;//基于护甲的减伤
};

class Sheild : public Unit{
    private:
    int armor_;
    public:
    Warrior(std::string id, std::string name, int hp, int atk,int armor);
    ~Warrior() override;
    bool IsHero() const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;//基于护甲的减伤
};

class Cleric : public Unit{
    private:
    int armor_;
    public:
    Warrior(std::string id, std::string name, int hp, int atk,int armor);
    ~Warrior() override;
    bool IsHero() const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;//基于护甲的减伤
    int Recover(std::unique_ptr<Unit> hero);
};

}  // namespace abyss

#endif  // ROBOT_H_
//当前为基于第一关的声明，已完工。后续涉及抗性时另加。当前进度：三位我方单位已设计完成，都有护甲值armor，并且cleric额外有一个
//治疗函数Recover，后续也可用于带治疗技能的敌方类