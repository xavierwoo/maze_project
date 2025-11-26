#ifndef MAZE_H
#define MAZE_H

#include "raylib.h"
#include <vector>
#include <unordered_map>
#include <string>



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

    void load_textures();
    void load_maze(const std::string&);

public:
    Maze(const std::string&);
    ~Maze();

    void draw() const;
};

#endif