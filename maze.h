#ifndef MAZE_H
#define MAZE_H

#include "raylib.h"
#include <vector>
#include <unordered_map>
#include <string>

constexpr float TILE_WIDTH{48.0F};
constexpr float TILE_HEIGHT{48.0F};

enum TileType{
    END=-2, START, FLOOR, WALL, GRASS, LAVA  
};

struct Coordinate{
    int x,y;
};

struct Tile{
    TileType type;
    Coordinate coord;
    Vector2 position;
};

struct Maze{
private:
    std::unordered_map<TileType, Texture2D> textures;
    std::vector<std::vector<Tile>> tiles;

    Coordinate start_coord{-1, -1};
    Coordinate end_coord{-1, -1};

    void load_textures();
    void load_maze(const std::string&);

public:
    Maze(const std::string&);
    ~Maze();

    void draw() const;

    auto get_start_coord() const -> Coordinate;

    auto get_tile_type(Coordinate) const -> TileType;
    auto get_tile_position(Coordinate) const -> Vector2;
};

#endif