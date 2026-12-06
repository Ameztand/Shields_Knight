#pragma once

class MsgData;
class EntityStore;

struct InteractContext {
    const MsgData& msgData;
    EntityStore& entityPool;
    float dt;
 };