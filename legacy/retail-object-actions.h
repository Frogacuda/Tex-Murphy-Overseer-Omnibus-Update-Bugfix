#ifndef OVERSEER_OBJECT_ACTIONS_H
#define OVERSEER_OBJECT_ACTIONS_H

// Values used by the room object menu and the script bytecode.
enum ObjectAction {
    ActionLook = 0x1,
    ActionGet = 0x2,
    ActionMove = 0x4,
    ActionOpen = 0x8,
    ActionTalk = 0x10,
    ActionOn = 0x20,
    ActionInventory = 0x40,
    ActionClose = 0x80,
    ActionOff = 0x100,
    ActionTimer = 0x200
};

#endif
