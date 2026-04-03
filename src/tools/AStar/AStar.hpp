#ifndef ASTAR_HPP
#define ASTAR_HPP

#include "raymath.h"
#include <math.h>

namespace AStar
{
    struct Node
    {
        Vector2 position;
        Node* parent;

    };
    
    int HeuristicManhattan(Vector2 a, Vector2 b);
    int HeuristicEuler(Vector2 a, Vector2 b);

} // namespace AStar






#endif // ASTAR_HPP