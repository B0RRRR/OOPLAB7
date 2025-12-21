#include "BattleVisitor.hpp"
#include "Druid.hpp"
#include "Orc.hpp"
#include "SlaveTrader.hpp"

void BattleVisitor::Visit(Druid& attacker) {
    (void)attacker;
    can_fight_ = false;
}

void BattleVisitor::Visit(Orc& attacker) {
    can_fight_ = true;
}

void BattleVisitor::Visit(SlaveTrader& attacker) {
    if (defender_ && defender_->getType() == "Druid") {
        can_fight_ = true;
    } else {
        can_fight_ = false;
    }
}