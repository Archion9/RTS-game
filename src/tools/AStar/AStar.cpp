#include "AStar.hpp"
using namespace AStar;


PathFinder::PathFinder(){
    heuristic = Heuristic::Manhattan;
    directions = {
        {1,0}, {-1,0}, {0,1}, {0,-1},
        {1,1}, {-1,1}, {1,-1}, {-1,-1}
    };
}
void PathFinder::SetWorldSize(Vec2i worldSize){
    this->worldSize = worldSize;
}


CoordinateList PathFinder::FindPath(Vec2i source, Vec2i target){

    Node* currentNode = nullptr;
    NodeSet openSet, closedSet;
    openSet.reserve(100);
    closedSet.reserve(100);

    openSet.push_back(new Node(source));

    while (!openSet.empty())
    {
        auto currentPoint = openSet.begin();
        currentNode = *currentPoint;
        

        // Picking best node
        for (auto it = openSet.begin(); it != openSet.end(); ++it)
        {
            if ((*it)->fCost() < (*currentPoint)->fCost())
                currentPoint = it;
        }

        currentNode = *currentPoint;

        
        openSet.erase(currentPoint);
        closedSet.push_back(currentNode);
        debugClosedSet.push_back(currentNode->position);

        // Check if its ended
        if (currentNode->position == target)
        {
            break;
        }   

        // Looking at neighbours
        for (auto dir : directions)
        {
            Vec2i newPos = {
                currentNode->position.x + dir.x,
                currentNode->position.y + dir.y
            };
            if (detectCollision(newPos) || findNodeOnList(closedSet, newPos) != nullptr)
                continue;

            unsigned int newGCost = currentNode->gCost + 10;
            
            Node *successor = findNodeOnList(openSet, newPos);
            if (successor == nullptr) {
                successor = new Node(newPos, currentNode);
                successor->gCost = newGCost;
                successor->hCost = heuristic(successor->position, target);
                openSet.push_back(successor);
                debugOpenSet.push_back(successor->position);
            }
            else if (newGCost < successor->gCost) {
                successor->parent = currentNode;
                successor->gCost = newGCost;
            }
        }
    }
    CoordinateList path;

    while (currentNode != nullptr)
    {
        path.push_back(currentNode->position);
        currentNode = currentNode->parent;
    }
    
    //std::reverse(path.begin(), path.end());

    cleanNodes(openSet);
    cleanNodes(closedSet);

    return path;
}

CoordinateList PathFinder::GetWalls() const {
    return walls;
}

Node* PathFinder::findNodeOnList(NodeSet& nodes, Vec2i coordinates)
{
    for (auto node : nodes) {
        if (node->position == coordinates) {
            return node;
        }
    }
    return nullptr;
}

void PathFinder::cleanNodes(NodeSet& nodeSet){
    for (auto n : nodeSet)
    {
        delete n;
    }
    nodeSet.clear();
}

bool PathFinder::detectCollision(Vec2i position){
    if (position.x < 0 || position.x >= worldSize.x ||
        position.y < 0 || position.y >= worldSize.y ||
        std::find(walls.begin(), walls.end(), position) != walls.end()) {
        return true;
    }
    return false;
}

void PathFinder::SetHeuristicMode(HeuristicMode heuristic)
{
    this->heuristic = heuristic;
}

void PathFinder::AddCollision(Vec2i position)
{
    walls.push_back(position);
}


unsigned int Heuristic::Manhattan(Vec2i source, Vec2i target)
{
    return abs(source.x - target.x) + abs(source.y - target.y);
}

unsigned int Heuristic::Euclidean(Vec2i source, Vec2i target)
{
    return sqrt(pow(source.x - target.x, 2) + pow(source.y - target.y, 2));
}

unsigned int Heuristic::Chebyshev(Vec2i source, Vec2i target)
{
    int dx = abs(source.x - target.x);
    int dy = abs(source.y - target.y);

    return 10 * std::max(dx, dy);
}

unsigned int Heuristic::Octile(Vec2i source, Vec2i target)
{
    int dx = abs(source.x - target.x);
    int dy = abs(source.y - target.y);

    int minD = std::min(dx, dy);
    int maxD = std::max(dx, dy);

    return 14 * minD + 10 * (maxD - minD);
}