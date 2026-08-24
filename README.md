# 仿以撒 Roguelike 游戏引擎（C++ & SDL2）

一个模仿《以撒的结合》的 2D Roguelike 游戏，使用 C++ 和 SDL2 从零开发。重点不在内容量，而在架构设计——场景状态机、程序化关卡生成、工厂模式资源管理、数据驱动的怪物系统。

## 项目结构

```
Game/
├── main.cpp            # 程序入口：唯一的主循环 + 60 帧锁帧 + 场景调度
├── Scene.h             # 场景抽象基类（init/handleEvent/update/render）
├── HomeScene.h/cpp     # 主菜单场景（开始游戏/继续游戏/退出）
├── GameScene.h/cpp     # 战斗场景（房间渲染、门管理、敌人/子弹、存档）
├── Player.h/cpp        # 玩家（WASD 移动 + 箭头键射击、帧动画、碰撞体）
├── Room.h/cpp          # 关卡生成（图扩张算法）、房间数据
├── RoomShape.h         # 房间形状定义、权重表、房间/门素材坐标
├── Enemy.h/cpp         # 敌人（追踪 AI / 炮台 AI）
├── EnemyFactory.h/cpp  # 敌人工厂（注册表 + 数据驱动配置）
├── Projectile.h/cpp    # 子弹工厂（BulletFactory）
├── ResMgr.h/cpp        # 资源管理器（纹理/字体/文字，load/get 去重）
├── SaveManager.h/cpp   # 存读档（二进制文件 I/O）
└── res/                # 资源（图片、字体）
```

## 构建

- **环境**：Windows + Visual Studio 2022（v143 工具集），x64
- **依赖**：SDL2、SDL2_image、SDL2_ttf（库文件位于 `SDL2/` 目录，已在 vcxproj 中配置）
- 打开 `Game.sln`，Release | x64 直接生成
- 运行需要 DLL 和 `res/` 文件夹与 exe 同目录（`x64/Release/` 已打包好）

## 操作

| 按键 | 功能 |
|------|------|
| ↑ ↓ | 菜单选择 |
| Enter / Space | 确认 |
| W A S D | 移动 |
| ↑ ↓ ← → | 射击方向（优先级高于移动朝向） |
| ESC | 游戏中返回主菜单 |

## 核心系统

### 1. 多态状态机架构
最外层 `main` 只有一个 `while` 循环，所有画面（主菜单、战斗场景）继承自 `Scene` 基类。切换场景只改一个 `Scene*` 指针，不嵌套循环，加新场景不改 main。

### 2. 程序化关卡生成
图扩张算法：从起点房间开始随机向空方向扩建，直到 8~12 间，互设邻居保证连通。起点为 Start，曼哈顿距离最远者为 Boss，其余为战斗房。基于固定随机种子，可完整复现。

### 3. 工厂模式 + 数据驱动
`EnemyFactory` / `BulletFactory` 维护注册表：HP、速度、射速、贴图路径、动画帧全在配置里。加新怪物只需一行 `reg()`，不改逻辑代码。

### 4. 敌人 AI
- **Chaser（追踪型）**：方向向量归一化，每帧朝玩家移动
- **Turret（炮台型）**：站桩，定期向玩家位置发射弹幕（Boss 房专用）

### 5. 门状态机
每个房间 `doorOpen[4]` 记录四向门状态。战斗房进房关门、清怪开门；关门时 DOOR_LEFT/DOOR_RIGHT 拼接渲染，开门恢复 DOOR_UNLOCK。碰撞检测仅在门开时生效。

### 6. 存读档
二进制保存关卡种子 + 房间状态 + 玩家位置。读档用种子重建一模一样的关卡。清完每间房自动存档，通关删除存档。

### 7. 碰撞检测
AABB 矩形相交（`SDL_HasIntersection`）。碰撞体比渲染贴图小（玩家只取脚部），提升操作手感。

## 技术要点

- 60 FPS 锁帧：`SDL_GetTicks` 计时 + `SDL_Delay` 补帧，只写在 main 一处
- 资源管理：`std::map<string, SDL_Texture*>` 按键去重，析构统一释放，无单例
- 纹理图集切分：`SDL_Rect src` 指定素材子区域，`SDL_RenderCopyEx` 实现镜像翻转与旋转
- 双通道输入：WASD 移动与箭头键射击分离，射击朝向优先级更高
- 动画：数组帧循环 `(animFrame / speed) % count`，同一套公式覆盖所有实体

## 已知不足（技术债）

- 碰撞检测为 O(n×m) 遍历，怪物量大需空间哈希/四叉树
- `rand()` 应替换为 `<random>` 库的 `mt19937`
- 部分裸指针可逐步替换为智能指针
- 房间形状（LongH/LongV/Large/LShape）已定义权重但渲染暂未区分

## 资源声明

游戏图片与字体素材来自《以撒的结合》公开解包资源（The Binding of Isaac: Rebirth unpacked assets），仅用于学习研究，版权归原版权方所有。
