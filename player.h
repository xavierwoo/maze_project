#ifndef PLAYER_H
#define PLAYER_H

#include "raylib.h"
#include "maze.h"

enum PlayerState{
    STANDING = -1, DOWN, LEFT, RIGHT, UP 
};

struct Player{
private:
    Texture2D texture;
    Vector2 position;

    PlayerState state{STANDING};
    Rectangle curr_frame_rectangle{0,0, 48.0F, 48.0F};
    int curr_frame{0};
    float timer{0.0F};

    Coordinate curr_coor;
    Vector2 target_position{96.0F, 48.0F};

    float speed{50};

    const Maze& maze;

    void determine_frame_rectangle();

    void turn(PlayerState);

    void walk_update();
    void control_update();
public:
    Player(const Maze&);
    ~Player();

    void update();

    void draw() const;
};

#endif