#include "infantry.hpp"

Infantry::Infantry(const std::string& name, int playerId): Unit(name, playerId) {
    this->type = UnitType::MELEE;
}

void Infantry::Update(float dt) {
    Infantry::Draw();
}

void Infantry::Draw() {
    DrawCircleV(position, 10, RED);
}

void Infantry::MoveTo(Vector2 target) {

}

void Infantry::Attack(Unit* target) {

}