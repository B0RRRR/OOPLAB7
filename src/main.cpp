#include "Dungeon.hpp"
#include "NPCFactory.hpp"
#include "Observer.hpp"
#include "ThreadManager.hpp"

#include <iostream>
#include <memory>
#include <random>
#include <thread>
#include <vector>

int main() {
    Dungeon dungeon;
    
    auto consoleObs = std::make_shared<ConsoleObserver>();
    auto fileObs = std::make_shared<FileObserver>();
    dungeon.AddObserver(consoleObs);
    dungeon.AddObserver(fileObs);

    std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<> coord(0, 100); 
    std::uniform_int_distribution<> typeDist(0, 2);
    const std::vector<std::string> types = {"Druid", "Orc", "SlaveTrader"};

    std::cout << "Generating NPCs" << std::endl;
    for (int i = 0; i < 50; ++i) {
        std::string type = types[typeDist(gen)];
        std::string name = type + "_" + std::to_string(i + 1);
        dungeon.AddNPC(NPCFactory::CreateNPC(type, name, coord(gen), coord(gen)));
    }

    // Запуск потоков
    std::cout << "Starting simulation" << std::endl;
    ThreadManager manager(dungeon, {consoleObs, fileObs});
    manager.Start();

    std::this_thread::sleep_for(std::chrono::seconds(30));
    manager.Stop();

    std::cout << "\nSimulation finished. Survivors:\n";
    dungeon.Print();

    return 0;
}