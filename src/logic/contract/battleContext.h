#pragma once

class EntityStore;


struct BattleContext {
    EntityStore& entityPool;//允许修改？还是const引用？
};