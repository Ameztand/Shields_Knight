#pragma once

//class EntityStore;
struct InteractIntent;


struct BattleContext {
    InteractIntent& intent;
    //EntityStore& entityPool;//允许修改？还是const引用？
 };