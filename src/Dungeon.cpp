#include "Dungeon.hpp"
#include "BattleVisitor.hpp"
#include "NPCFactory.hpp"
#include <algorithm>
#include <fstream>
#include <iostream>
#include <mutex>

void Dungeon::AddNPC(std::unique_ptr<NPC> npc) {
    std::unique_lock lock(dungeon_mutex_);
    npcs_.push_back(std::move(npc));
}

void Dungeon::AddObserver(std::shared_ptr<IObserver> observer) {
    std::unique_lock lock(dungeon_mutex_);
    observers_.push_back(observer);
}

void Dungeon::SaveToFile(const std::string& filename) const {
    std::shared_lock lock(dungeon_mutex_);
    std::ofstream out(filename);
    for (const auto& npc : npcs_) {
        out << *npc << "\n";
    }
}

void Dungeon::LoadFromFile(const std::string& filename) {
    std::unique_lock lock(dungeon_mutex_);
    std::ifstream in(filename);
    if (!in.is_open()) throw std::runtime_error("File not found");

    npcs_.clear();
    std::string type, name;
    double x, y;
    while (in >> type >> name >> x >> y) {
        npcs_.push_back(NPCFactory::CreateNPC(type, name, x, y));
    }
}

void Dungeon::Print() const {
    std::shared_lock lock(dungeon_mutex_);
    for (const auto& npc : npcs_) {
        if (npc->isAlive()) {
            std::cout << npc->getType() << " " << npc->getName()
                      << " (" << npc->getX() << ", " << npc->getY() << ")"
                      << std::endl;
        }
    }
}


std::vector<std::unique_ptr<NPC>>& Dungeon::GetNPCs() {
    return npcs_;
}

const std::vector<std::unique_ptr<NPC>>& Dungeon::GetNPCs() const {
    return npcs_;
}

std::shared_mutex& Dungeon::GetMutex() {
    return dungeon_mutex_;
}

const std::vector<std::shared_ptr<IObserver>>& Dungeon::GetObservers() const {
    return observers_;
}
