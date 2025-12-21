#include "ThreadManager.hpp"
#include "BattleVisitor.hpp"
#include "Utils.hpp"

#include <chrono>
#include <iostream>
#include <random>
#include <algorithm>

ThreadManager::ThreadManager(Dungeon& dungeon, const std::vector<std::shared_ptr<IObserver>>& observers)
    : dungeon_(dungeon), observers_(observers) {}

ThreadManager::~ThreadManager() {
    Stop();
}

void ThreadManager::Start() {
    running_ = true;
    movement_thread_ = std::thread(&ThreadManager::MovementThread, this);
    battle_thread_   = std::thread(&ThreadManager::BattleThread, this);
    render_thread_   = std::thread(&ThreadManager::RenderThread, this);
}

void ThreadManager::Stop() {
    running_ = false;
    queue_cv_.notify_all();
    if (movement_thread_.joinable()) movement_thread_.join();
    if (battle_thread_.joinable()) battle_thread_.join();
    if (render_thread_.joinable()) render_thread_.join();
}

void ThreadManager::MovementThread() {
    static thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<double> dir(-1.0, 1.0);

    while (running_) {
        {
            std::unique_lock lock(dungeon_.GetMutex());
            auto& npcs = dungeon_.GetNPCs();

            // 1. Перемещение
            for (auto& npc : npcs) {
                if (!npc->isAlive()) continue;
                double speed = (npc->getType() == "Druid") ? 10.0 : 5.0;
                
                double dx = dir(gen) * speed;
                double dy = dir(gen) * speed;

                double nx = std::clamp(npc->getX() + dx, 0.0, 100.0);
                double ny = std::clamp(npc->getY() + dy, 0.0, 100.0);

                npc->setPosition(nx, ny);
            }

            // 2. Проверка расстояний
            for (size_t i = 0; i < npcs.size(); ++i) {
                if (!npcs[i]->isAlive()) continue;
                
                for (size_t j = i + 1; j < npcs.size(); ++j) {
                    if (!npcs[j]->isAlive()) continue;

                    double d = Distance(npcs[i]->getX(), npcs[i]->getY(),
                                        npcs[j]->getX(), npcs[j]->getY());
                    
                    if (d <= 10.0) {
                        EnqueueBattle(npcs[i].get(), npcs[j].get());
                    }
                }
            }
        }
        
        std::this_thread::sleep_for(std::chrono::milliseconds(100));
    }
}

void ThreadManager::EnqueueBattle(NPC* attacker, NPC* defender) {
    std::lock_guard lock(queue_mutex_);
    battle_queue_.push({attacker, defender});
    queue_cv_.notify_one();
}

void ThreadManager::BattleThread() {
    static thread_local std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<int> dice(1, 6);

    while (running_) {
        BattleTask task{nullptr, nullptr};
        {
            std::unique_lock qlock(queue_mutex_);
            queue_cv_.wait(qlock, [&] { return !battle_queue_.empty() || !running_; });
            if (!running_) break;
            
            task = battle_queue_.front();
            battle_queue_.pop();
        }

        std::unique_lock dlock(dungeon_.GetMutex());

        if (!task.attacker || !task.defender) continue;
        if (!task.attacker->isAlive() || !task.defender->isAlive()) continue;
        if (task.attacker == task.defender) continue;

        
        // 1. Атака А на Б
        BattleVisitor visitorA;
        visitorA.SetDefender(task.defender);
        task.attacker->Accept(visitorA);

        if (visitorA.CanFight()) {
            int attack = dice(gen);
            int defense = dice(gen);
            if (attack > defense) {
                task.defender->kill();
                for (const auto& obs : observers_) {
                    obs->onKill(task.attacker->getName(), task.defender->getName());
                }
            }
        }

        // 2. Если Б выжил, он может попробовать ударить А
        if (task.defender->isAlive() && task.attacker->isAlive()) {
            BattleVisitor visitorB;
            visitorB.SetDefender(task.attacker);
            task.defender->Accept(visitorB);

            if (visitorB.CanFight()) {
                int attack = dice(gen);
                int defense = dice(gen);
                if (attack > defense) {
                    task.attacker->kill();
                    for (const auto& obs : observers_) {
                        obs->onKill(task.defender->getName(), task.attacker->getName());
                    }
                }
            }
        }
    }
}

void ThreadManager::RenderThread() {
    while (running_) {
        {
            std::shared_lock lock(dungeon_.GetMutex());
            // Блокируем cout, чтобы вывод не смешивался
            std::lock_guard out_lock(cout_mutex_);
            dungeon_.Print();
        }
        std::this_thread::sleep_for(std::chrono::seconds(1));
    }
}