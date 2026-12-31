#ifndef INFANTRY_HPP
#define INFANTRY_HPP

#include "unit.hpp"

class Infantry : public Unit
{
private:
    /* data */
public:
    Infantry(const std::string& name, int playerId);
    void Update(float dt) override;
    void Draw() override;
    void MoveTo(Vector2 target) override;
    void Attack(Unit* target) override;
};

#endif