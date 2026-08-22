#pragma once
#include <SDL.h>
#include <cstdlib>

// 房间形状
enum class RoomShape {
    Normal,
    LongH,
    LongV,
    Large,
    LShape,
};

// 权重表
struct RoomEntry {
    RoomShape shape;
    int weight;
};

const RoomEntry ROOM_TABLE[] = {
    { RoomShape::Normal, 60 },
    { RoomShape::LongH,  15 },
    { RoomShape::LongV,  15 },
    { RoomShape::Large,   8 },
    { RoomShape::LShape,   2 },
};
const int ROOM_COUNT = sizeof(ROOM_TABLE) / sizeof(ROOM_TABLE[0]);

inline RoomShape randomRoom() {
    int total = 0;
    for (int i = 0; i < ROOM_COUNT; i++)
        total += ROOM_TABLE[i].weight;

    int dice = rand() % total;

    int acc = 0;
    for (int i = 0; i < ROOM_COUNT; i++) {
        acc += ROOM_TABLE[i].weight;
        if (dice < acc) return ROOM_TABLE[i].shape;
    }
    return RoomShape::Normal;
}

// 房间尺寸（中间地板的格数）
struct RoomSize {
    int innerW, innerH;     // 宽高格数（不含四角和墙）
    int tilePx = 32;        // 每格像素
};

inline RoomSize getRoomSize(RoomShape shape) {
    switch (shape) {
    case RoomShape::Normal: return { 13, 7, 32 };
    case RoomShape::LongH:  return { 19, 7, 32 };
    case RoomShape::LongV:  return { 13, 11, 32 };
    case RoomShape::Large:  return { 27, 15, 32 };
    case RoomShape::LShape: return { 13, 7, 32 };  // TODO: 特殊处理
    default:                return { 13, 7, 32 };
    }
}

// 素材图上的 tile 坐标
// 左上角预制件（含角墙 + 一小块地板）
const SDL_Rect CORNER = { 0, 0, 224, 146 };

// 横墙/竖墙
const SDL_Rect TILE_WALL_H = { 166, 0 , 51, 51 };
const SDL_Rect TILE_WALL_V = { 0, 104, 51, 51 };

// 地板单格
const SDL_Rect FLOOR = { 52, 364, 181, 103 };

//门
const SDL_Rect DOOR = { 8, 9, 48, 33 };
const SDL_Rect DOOR_LEFT = { 19, 64, 12, 22 };
const SDL_Rect DOOR_RIGHT = { 96, 64, 12, 22 };
const SDL_Rect DOOR_UNLOCK = { 84, 16, 24, 22 };   // 按你素材改坐标
