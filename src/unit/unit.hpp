#ifndef UNIT_HPP
#define UNIT_HPP

#include <string>
#include <raylib.h>

class Unit
{
    protected:
        int id;
        std::string name;
        UnitType type;
        UnitState state;

        int health;
        int maxHealth;
        float attackDamage;
        float attackRange;
        float speed;
        float armor;
        
        Vector2 position, destination;

        int ownerPlayerID;

    public:
        Unit(int id, std::string name, UnitType type, int hp, float dmg, float speed, int playerId)
        : id(id), name(name), type(type), maxHealth(hp), health(hp), attackDamage(dmg), speed(speed), ownerPlayerID(playerId) {
            state = UnitState::IDLE;
            position = {0.0f, 0.0f};
            destination = {0.0f, 0.0f};
        }
        virtual ~Unit();
        
        virtual void Update(float deltaTime) = 0;
        virtual void MoveTo(Vector2 target) = 0;
        virtual void Attack(Unit* target) = 0;
        
        virtual void TakeDamage(float amount){
            health -= amount;
            if (health < 0){
                state = UnitState::DEAD;
            }
        }

        // Getter | Setter \\ 
        int GetId() const { return id; }
        UnitState GetState() const { return state; }    
        int GetOwnerId() const { return ownerPlayerID; }
};

enum class UnitType{
    MELEE,
    RANGED,
    CAVALRY,
    WORKER,
    SIEGE
};

enum class UnitState{
    IDLE,
    MOVING,
    ATTACKING,
    GATHERING,
    DEAD
};


#endif