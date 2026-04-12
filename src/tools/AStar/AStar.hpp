#ifndef ASTAR_HPP
#define ASTAR_HPP

#include <raymath.h>
#include <vector>
#include <algorithm>

namespace AStar
{
    
    struct Vec2i{
        int x;
        int y;
        bool operator==(const Vec2i& position) const {
            return this->x == position.x && this->y == position.y;
        }
        void operator=(const Vec2i& position) {
            this->x = position.x;
            this->y = position.y;
        }
    };

    using HeuristicMode = unsigned int (*)(Vec2i source, Vec2i target);
    
    struct Node
    {
        Vec2i position;
        Node* parent = nullptr;
        unsigned int gCost; // Cost from the start and current node
        unsigned int hCost; // Cost from the current node the the end
        
        unsigned int fCost() const { return gCost + hCost; };
        
        Node(Vec2i position, Node* parent = nullptr){
            this->position = position;
            this->parent = parent;
            gCost = 0;
            hCost = 0;
        }
    };
    
    using NodeSet = std::vector<Node*>;
    
    using CoordinateList = std::vector<Vec2i>;
    
    class PathFinder
    {
        Vec2i worldSize;
        CoordinateList directions, walls;
        // Giving default mode so it won't cause accidents
        HeuristicMode heuristic;

        private:
            bool detectCollision(Vec2i);
            void cleanNodes(NodeSet& nodeSet);
            Node* findNodeOnList(NodeSet& set, Vec2i position);

        public:
            PathFinder();
            void AddCollision(Vec2i position);
            void SetHeuristicMode(HeuristicMode heuristic);
            void SetWorldSize(Vec2i worldSize);
            CoordinateList GetWalls() const;
            CoordinateList FindPath(Vec2i source, Vec2i target);
    };
    
    
    
    namespace Heuristic
    {
        unsigned int Manhattan(Vec2i source, Vec2i target);
        unsigned int Euclidean(Vec2i source, Vec2i target);
        unsigned int Chebyshev(Vec2i source, Vec2i target);
        unsigned int Octile(Vec2i source, Vec2i target);
    }

} // namespace AStar

#endif // ASTAR_HPP