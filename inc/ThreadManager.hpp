#pragma once

#include <thread>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <shared_mutex>
#include <atomic>

#include "Dungeon.hpp"

struct BattleTask {
    NPC* attacker;
    NPC* defender;
};

class ThreadManager {
public:
    ThreadManager(Dungeon& dungeon, const std::vector<std::shared_ptr<IObserver>>& observers);
    ~ThreadManager();

    void Start();
    void Stop();

private:
    void MovementThread();
    void BattleThread();
    void RenderThread();

    void EnqueueBattle(NPC* attacker, NPC* defender);

    Dungeon& dungeon_;
    const std::vector<std::shared_ptr<IObserver>>& observers_;

    std::queue<BattleTask> battle_queue_;
    std::mutex queue_mutex_;
    std::condition_variable queue_cv_;

    std::thread movement_thread_;
    std::thread battle_thread_;
    std::thread render_thread_;

    std::atomic<bool> running_{false};
    std::mutex cout_mutex_; // Для вывода
};