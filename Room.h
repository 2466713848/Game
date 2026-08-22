#pragma once
#include <vector>
#include <string>
#include "RoomShape.h"

enum class Dir { Up = 0, Down = 1, Left = 2, Right = 3 };

enum class RoomType { Start, Battle, Boss };

struct RoomNode {
    int id;
    int x, y;
    RoomType type = RoomType::Battle;
    RoomShape shape = RoomShape::Normal;
    int neighbor[4] = { -1, -1, -1, -1 };
    bool doorOpen[4] = { true, true, true, true };
    bool cleared = false;                    // 已清过怪
};

class Level {
public:
    Level(int roomCount);
    const RoomNode& getRoom(int id) const;
    RoomNode& getRoom(int id);
    int roomCount() const { return rooms.size(); }

private:
    std::vector<RoomNode> rooms;

    void generate();                    // 主生成逻辑
    void addNeighbor(int from, Dir dir, int to);
    int countNeighbors(int id) const;
};
