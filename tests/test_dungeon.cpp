#include <gtest/gtest.h>

#include "Dungeon.hpp"
#include "NPCFactory.hpp"
#include "Observer.hpp"
#include "ThreadManager.hpp"

TEST(NPCFactoryTest, CreateNPCTypes) {
    auto d = NPCFactory::CreateNPC("Druid", "Galdor", 0, 0);
    auto o = NPCFactory::CreateNPC("Orc", "Morg", 0, 0);
    auto s = NPCFactory::CreateNPC("SlaveTrader", "Ruk", 0, 0);
    EXPECT_EQ(d->getType(), "Druid");
    EXPECT_EQ(o->getType(), "Orc");
    EXPECT_EQ(s->getType(), "SlaveTrader");
}

TEST(DungeonTest, SaveAndLoad) {
    Dungeon dungeon;
    dungeon.AddNPC(NPCFactory::CreateNPC("Orc", "Ork1", 10, 10));
    dungeon.SaveToFile("test_dungeon.txt");

    Dungeon loaded;
    loaded.LoadFromFile("test_dungeon.txt");

    ASSERT_EQ(loaded.GetNPCs().size(), 1);
    EXPECT_EQ(loaded.GetNPCs()[0]->getName(), "Ork1");
}

TEST(BattleVisitorTest, OrcKillsDruidInThread) {
    Dungeon dungeon;
    auto consoleObs = std::make_shared<ConsoleObserver>(); 
    dungeon.AddObserver(consoleObs);

    dungeon.AddNPC(NPCFactory::CreateNPC("Orc", "O1", 50.0, 50.0));
    dungeon.AddNPC(NPCFactory::CreateNPC("Druid", "D1", 50.1, 50.1));

    ThreadManager manager(dungeon, dungeon.GetObservers());
    manager.Start();

    std::this_thread::sleep_for(std::chrono::seconds(2));
    manager.Stop();

    auto& npcs = dungeon.GetNPCs();
    
    ASSERT_EQ(npcs.size(), 2);
    
    int alive_count = 0;
    std::string survivor_type = "";
  
    for (const auto& npc : npcs) {
        if (npc->isAlive()) {
            alive_count++;
            survivor_type = npc->getType();
        }
    }
    
    EXPECT_EQ(alive_count, 1);
    EXPECT_EQ(survivor_type, "Orc");
}


TEST(ThreadManagerTest, MultiThreadSimulation) {
    Dungeon dungeon;
    auto consoleObs = std::make_shared<ConsoleObserver>();
    dungeon.AddObserver(consoleObs);

    dungeon.AddNPC(NPCFactory::CreateNPC("Orc", "Ork1", 10, 10));
    dungeon.AddNPC(NPCFactory::CreateNPC("Druid", "Dru1", 15, 10));

    ThreadManager manager(dungeon, dungeon.GetObservers());
    manager.Start();

    std::this_thread::sleep_for(std::chrono::seconds(3));
    manager.Stop();

    auto& npcs = dungeon.GetNPCs();
    ASSERT_GE(npcs.size(), 1);
}
