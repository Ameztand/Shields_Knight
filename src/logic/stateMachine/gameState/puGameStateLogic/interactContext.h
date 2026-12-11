#pragma once

class MsgData;
class EntityStore;
class ButtonStore;

struct InteractContext {
    const MsgData& msgData;
    EntityStore& entityPool;
    ButtonStore& buttonStore;
    float dt;
 };
 