#pragma once

#include "NPC.hpp"

class Druid;
class Orc;
class SlaveTrader;


class BattleVisitor {
public:
    BattleVisitor() = default;

    void SetDefender(NPC* defender) { defender_ = defender; }
    
    bool CanFight() const { return can_fight_; }

    void Visit(Druid& attacker);
    void Visit(Orc& attacker);
    void Visit(SlaveTrader& attacker);

private:
    NPC* defender_ = nullptr;
    bool can_fight_ = false;
};