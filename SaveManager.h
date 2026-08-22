#pragma once
#include <cstdio>
#include "Room.h"

struct SaveData {
    int floorSeed;              // 关卡种子
    int roomCount;
    int currentRoomId;
    int playerX, playerY;

    // 每个房间的状态
    bool roomCleared[32];
    bool roomDoorUp[32];
    bool roomDoorDown[32];
    bool roomDoorLeft[32];
    bool roomDoorRight[32];
};

class SaveManager {
public:
    static bool save(const char* path, const SaveData& data);
    static bool load(const char* path, SaveData& data);
    static bool exists(const char* path);
};
