#pragma once

#include <memory>
#include <vector>
#include <string>
#include <shared_mutex>

#include "NPC.hpp"
#include "Observer.hpp"

class Dungeon {
public:
    void AddNPC(std::unique_ptr<NPC> npc);
    void AddObserver(std::shared_ptr<IObserver> observer);

    void SaveToFile(const std::string& filename) const;
    void LoadFromFile(const std::string& filename);
    void Print() const;

    std::vector<std::unique_ptr<NPC>>& GetNPCs();
    const std::vector<std::unique_ptr<NPC>>& GetNPCs() const;
    std::shared_mutex& GetMutex();
    const std::vector<std::shared_ptr<IObserver>>& GetObservers() const;

private:
    std::vector<std::unique_ptr<NPC>> npcs_;
    std::vector<std::shared_ptr<IObserver>> observers_;
    mutable std::shared_mutex dungeon_mutex_;
};
