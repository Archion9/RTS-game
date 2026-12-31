#ifndef UNIT_HPP
#define UNIT_HPP

#include <string>
#include <raylib.h>

enum class UnitType{
    MELEE,
    RANGED,
    CAVALRY,
    SIEGE
};

enum class UnitState{
    IDLE,
    MOVING,
    ATTACKING,
    GATHERING,
    DEAD
};

class Unit
{
    protected:
        int unitId;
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
        
    private:
        inline static int id = 0;

    public:
        Unit(std::string name, int playerId)
        : name(name), ownerPlayerID(playerId), unitId(id++) {
            state = UnitState::IDLE;
            position = {0.0f, 0.0f};
            destination = {0.0f, 0.0f};
        }
        virtual ~Unit() = default;
        
        virtual void Update(float deltaTime) = 0;
        virtual void Draw() = 0;
        virtual void MoveTo(Vector2 target) = 0;
        virtual void Attack(Unit* target) = 0;
        
        virtual void TakeDamage(float amount){
            health -= amount;
            if (health < 0){
                state = UnitState::DEAD;
            }
        }

        /* Getter | Setter */ 
        int GetId() const { return unitId; }
        UnitState GetState() const { return state; }    
        int GetOwnerId() const { return ownerPlayerID; }
};


#endif