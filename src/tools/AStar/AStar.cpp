#include "AStar.hpp"


// Manhattan Heuristic
int HeuristicManhattan(Vector2 a, Vector2 b){
    return abs(a.x - b.x) + abs(a.y - b.y);
}

int HeuristicEuler(Vector2 a, Vector2 b){
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}