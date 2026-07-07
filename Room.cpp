#include "Room.h"
#include "RoomShape.h"
#include <algorithm>
#include <cstdlib>

Level::Level(int roomCount) {
    rooms.resize(roomCount);
    for (int i = 0; i < roomCount; i++)
        rooms[i].id = i;
    generate();
}

void Level::addNeighbor(int from, Dir dir, int to) {
    rooms[from].neighbor[(int)dir] = to;
    rooms[to].neighbor[(int)dir ^ 1] = from;   // 反方向互指
}

int Level::countNeighbors(int id) const {
    int n = 0;
    for (int i = 0; i < 4; i++)
        if (rooms[id].neighbor[i] >= 0) n++;
    return n;
}

void Level::generate() {
    int N = rooms.size();

    // ===== 起点 (0, 0) =====
    rooms[0].x = 0;
    rooms[0].y = 0;
    int placed = 1;

    // ===== 扩建至 N 个 =====
    while (placed < N) {
        // 随机选一个已有房间
        int from = rand() % placed;

        // 随机选一个空方向
        Dir dirs[] = { Dir::Up, Dir::Down, Dir::Left, Dir::Right };
        std::random_shuffle(std::begin(dirs), std::end(dirs));

        for (auto d : dirs) {
            if (rooms[from].neighbor[(int)d] < 0) {
                int to = placed++;
                rooms[to].x = rooms[from].x;
                rooms[to].y = rooms[from].y;
                if (d == Dir::Up)    rooms[to].y--;
                if (d == Dir::Down)  rooms[to].y++;
                if (d == Dir::Left)  rooms[to].x--;
                if (d == Dir::Right) rooms[to].x++;

                addNeighbor(from, d, to);
                break;
            }
        }
    }

    // ===== 分类型 =====
    rooms[0].type = RoomType::Start;

    // Boss：离起点最远的房间
    int farthest = 0, maxDist = 0;
    for (int i = 1; i < N; i++) {
        int dist = abs(rooms[i].x) + abs(rooms[i].y);
        if (dist > maxDist) { maxDist = dist; farthest = i; }
    }
    rooms[farthest].type = RoomType::Boss;

    // 其余：按权重随机
    for (int i = 1; i < N; i++) {
        if (i == farthest) continue;
        int r = rand() % 100;
        if (r < 10)       rooms[i].type = RoomType::Shop;
        else if (r < 25)  rooms[i].type = RoomType::Treasure;
        else              rooms[i].type = RoomType::Battle;
    }

    // ===== 每个房间 roll 形状 =====
    for (int i = 0; i < N; i++)
        rooms[i].shape = randomRoom();
}

const RoomNode& Level::getRoom(int id) const {
    return rooms[id];
}
