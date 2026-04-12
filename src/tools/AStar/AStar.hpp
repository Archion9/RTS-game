#ifndef ASTAR_HPP
#define ASTAR_HPP

#include <raymath.h>
#include <math.h>

namespace AStar
{

    struct Vec2i{
        int x;
        int y;
    };

    struct Node
    {
        Vector2 position;
        Node* parent = nullptr;
        unsigned int gCost; // Cost from the start and current node
        unsigned int hCost; // Cost from the current node the the end

        unsigned int fCost() const { return gCost + hCost; };
    };

    class PathFinder
    {
        private:
            /* data */
        public:
            PathFinder(/* args */);
            ~PathFinder();
    };
    
    // PathFinder::PathFinder(/* args */)
    // {
    // }
    
    // PathFinder::~PathFinder()
    // {
    // }

    



    namespace Heuristic
    {
        unsigned int Manhattan(Vec2i a, Vec2i b);
        unsigned int Euclidean(Vec2i a, Vec2i b);
        unsigned int Chebyshev(Vec2i a, Vec2i b);
        unsigned int Octile(Vec2i a, Vec2i b);
    }

} // namespace AStar






#endif // ASTAR_HPP