#include "AStar.hpp"
using namespace AStar;







unsigned int Heuristic::Manhattan(Vec2i a, Vec2i b){
    return abs(a.x - b.x) + abs(a.y - b.y);
}

unsigned int Heuristic::Euclidean(Vec2i a, Vec2i b){
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

unsigned int Heuristic::Chebyshev(Vec2i a, Vec2i b){
    int dx = abs(a.x - b.x);
    int dy = abs(a.y - b.y);

    return 10 * std::max(dx, dy);
}

unsigned int Heuristic::Octile(Vec2i a, Vec2i b)
{
    int dx = abs(a.x - b.x);
    int dy = abs(a.y - b.y);

    int minD = std::min(dx, dy);
    int maxD = std::max(dx, dy);

    return 14 * minD + 10 * (maxD - minD);
}