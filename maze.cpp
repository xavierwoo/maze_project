#include "maze.h"
#include <fstream>
#include <iostream>
#include <format>
#include <utility>

// 将所有迷宫图片读入显存
void Maze::load_textures(){
    Image end_image = LoadImage("../assets/end.png");
    textures[END] = LoadTextureFromImage(end_image);
    UnloadImage(end_image);

    Image start_image = LoadImage("../assets/start.png");
    textures[START] = LoadTextureFromImage(start_image);
    UnloadImage(start_image);

    Image floor_image = LoadImage("../assets/floor.png");
    textures[FLOOR] = LoadTextureFromImage(floor_image);
    UnloadImage(floor_image);

    Image wall_image = LoadImage("../assets/wall.png");
    textures[WALL] = LoadTextureFromImage(wall_image);
    UnloadImage(wall_image);

    Image grass_image = LoadImage("../assets/grass.png");
    textures[GRASS] = LoadTextureFromImage(grass_image);
    UnloadImage(grass_image);

    Image lava_image = LoadImage("../assets/lava.png");
    textures[LAVA] = LoadTextureFromImage(lava_image);
    UnloadImage(lava_image);
}

void Maze::load_maze(const std::string& maze_file){
    std::ifstream ifs(maze_file);
    if(!ifs.is_open()){
        std::cerr<<std::format("Failed to open {}", maze_file);
        exit(1);
    }

    int row, column;
    ifs>>row>>column;

    for(int r{0}; r<row; ++r){
        std::vector<Tile> tile_row;
        for(int c{0}; c<column; ++c){
            int value;
            ifs>>value;
            TileType type{static_cast<TileType>(value)};
            tile_row.push_back({
                .type = type,
                .coord = {c, r},
                .position = {c*TILE_WIDTH, r*TILE_HEIGHT}
            });
            if (type == START){
                start_coord = {c, r};
            }
            if (type == END){
                end_coord = {c, r};
            }
        }
        tiles.push_back(std::move(tile_row));
    }
}

Maze::Maze(const std::string& maze_file){
    load_textures();
    load_maze(maze_file);
}

Maze::~Maze(){

    //将所有迷宫图片从显存中删除
    for(auto [_, texture] : textures){
        UnloadTexture(texture);
    }
}

void Maze::draw() const {
    for(const auto& row : tiles){
        for(const auto& tile : row){
            auto texture_it {textures.find(tile.type)};
            DrawTextureV(texture_it->second, tile.position, WHITE);
        }
    }
}

auto Maze::get_start_coord() const -> Coordinate{
    return start_coord;
}

auto Maze::get_tile_type(const Coordinate coor) const -> TileType{
    return tiles[coor.y][coor.x].type;
}

auto Maze::get_tile_position(const Coordinate coor) const -> Vector2{
    return tiles[coor.y][coor.x].position;
}