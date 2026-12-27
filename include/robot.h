// 我方三个单位的类声明
#ifndef ROBOT_H_
#define ROBOT_H_

#include "unit.h"
#include "stages.h"
namespace abyss {
//我没招了，我将用IsHero 返回该单位当前是否石化，来进行相关石化判定
// 在这里声明你的三个我方单位类
class Warrior : public Unit{
    private:
    int armor_;
    public:
    int is_petrified_;
    Warrior(std::string id, std::string name, int hp, int atk);
    ~Warrior() override;
    bool IsHero() const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;//基于护甲的减伤
};

class Shield : public Unit{
    private:
    int armor_;
    public:
    bool is_petrified_;
    Shield(std::string id, std::string name, int hp, int atk);
    ~Shield() override;
    bool IsHero() const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;//基于护甲的减伤
};

class Cleric : public Unit{
    private:
    int armor_;
    public:
    bool is_petrified_;
    Cleric(std::string id, std::string name, int hp, int atk);
    ~Cleric() override;
    bool IsHero() const override;
    void OnTurn(BattleContext& ctx) override;
    int TakeDamage(int damage) override;//基于护甲的减伤
    void Recover(BattleContext& ctx);
    bool Cleric::Purify(BattleContext& ctx);
};

}  // namespace abyss

#endif  // ROBOT_H_
//当前为基于第一关的声明，已完工。后续涉及抗性时另加。当前进度：三位我方单位已设计完成，都有护甲值armor，并且cleric额外有一个
//治疗函数Recover，后续也可用于带治疗技能的敌方类