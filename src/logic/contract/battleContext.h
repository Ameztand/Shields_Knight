#pragma once

class EntityStore;
struct BattleIntent;


struct BattleContext {
    BattleIntent& intent;
    EntityStore& entityPool;//允许修改？还是const引用？
 };