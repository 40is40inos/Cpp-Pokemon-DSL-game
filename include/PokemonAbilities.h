#ifndef POKEMONABILITIES_HEADER
#define POKEMONABILITIES_HEADER

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include <functional>

#include "Pokemon.h"
#include "PokemonLeague.h"

using namespace std;

// a pokemon ability must have access to two pokemons
// attacker is self , while defender is the passing argument of a pokemon
// also it needs to know in which round we are

class Pokemon;
class PokemonPool;
class PokemonAbilitiesArray;
class PokemonAbilities;
class baseAbility;
class truePokeball;
class Passive;

// checks validity of a name
bool checkName(const string& str){
    if(str.empty())return false;
    
    for(auto letter : str){
        if(isspace(letter)){
            return false;
        }
    }

    return true;
}

// Lamda function, used when the ACTION of an Ability is declared by main
#define START [](Pokemon* attacker , Pokemon* defender , PokemonPool * _register){
    // Here will be the Code to be executed when the ability is called
#define END ;}  // close of the lamda function


// this is a single ability
class PokemonAbilities {
    private:
        string name;
        // this is the lamda function that will store temporary the lamda function until it is transferred to the abilityFunction which is declared below
        // allows the PokemonAbilities class to encapsulate an ability's behavior
        function <void(Pokemon*, Pokemon*, PokemonPool * )> abilityFunction;    // first pokemon is attacker , second is defender and the function is register passive
    public:
        PokemonAbilities(){}   
        PokemonAbilities(const string& _name, function <void(Pokemon*, Pokemon*, PokemonPool *)> _abilityFunction){
            if(!checkName(_name)) throw invalid_argument("Pokemon abilities cannot contain empty space in the name!");
            name = _name;
            abilityFunction = _abilityFunction; // here is where lamda function ends up
        }

        void print() {
            cout << name << endl;
        }

         // called when ability is used by a pokemon
        void execute(Pokemon* attacker , Pokemon* defender , PokemonPool * _register){
            abilityFunction(attacker, defender , _register);
        }

        string getName(){return name;}

        PokemonAbilitiesArray operator,(PokemonAbilities _ability);
};

// Ability Agrregator
class PokemonAbilitiesArray {
    private :
        vector<PokemonAbilities> Pool;
    public :
        PokemonAbilitiesArray(){}
        
        PokemonAbilitiesArray(PokemonAbilities a, PokemonAbilities b){
            Pool.push_back(a);
            Pool.push_back(b);
        }

         vector<PokemonAbilities> getPool(){return Pool;}

        PokemonAbilitiesArray operator,(PokemonAbilitiesArray _newArray){
            Pool.insert(Pool.end(), _newArray.getPool().begin(),  _newArray.getPool().end());
            return *this;
        }
        
        PokemonAbilitiesArray operator[](PokemonAbilitiesArray   _newArray){
            // same logic as PokemonArray's operator[]
            for(auto _ability : _newArray.getPool()){
                Pool.push_back(_ability);
            }
            return *this;
        }
};


// Merges two abilities together to produce abilities array
PokemonAbilitiesArray PokemonAbilities::operator,(PokemonAbilities _ability){
    return PokemonAbilitiesArray(PokemonAbilities(name,abilityFunction), _ability);
}


#define ABILITY PokemonAbilities
#define ABILITIES PokemonAbilitiesArray()

// syntax to work as arguments for functions
#define ATTACKER attacker,
#define DEFENDER defender, 

enum AbilityTypes {
    Damage,
    Heal,
    Pokeball,
};

class baseAbility{
    private:
        AbilityTypes type;
        Pokemon *poke;
    public:
        baseAbility(AbilityTypes _type): type(_type), poke(NULL) {};

        baseAbility operator+(Pokemon *_pokemon){
            poke = _pokemon;
            return *this;
        }

        void operator,(int num){
            switch(type){
                case Damage:
                    poke->dealDamage(num);
                    break;
                case Heal:
                    poke->heal(num);
                    break;
                default :
                    throw invalid_argument("You cant have an number after this type of ability");
                    break;
            }
        }

        void operator,(bool _bool){
            switch(type){
                case Pokeball:
                    poke->setIsInPokeball(_bool); 
                    break;
                default :
                    throw invalid_argument("You cant have an A_GREEK_A or _ after this type of ability");
                    break;
            }
        }

        void operator,(truePokeball dontCare);
};


#define DAMAGE ;baseAbility(Damage)+

#define HEAL ;baseAbility(Heal)+

#define POKEBALL ;baseAbility(Pokeball)+
#define _ true
#define A_GREEK_A truePokeball()

// this is to get the hp
class GetHpClass{
    public:
        GetHpClass(){}
};
int Pokemon::operator,(GetHpClass dontCare){
    return hp;
}
#define GET_HP(x) (*x GetHpClass())

// this is to get the type
class GetTypeClass{
    public:
        GetTypeClass(){}
};
string Pokemon::operator,(GetTypeClass dontCare){
    switch(type){
        case Fire:
            return "Fire";
        case Grass :
            return "Grass";
        case Water : 
            return "Water";
        case Electric:
            return "Electric";
        default:
            throw invalid_argument("This type doesnt exist");
    }
}
#define GET_TYPE(x) (*x GetTypeClass())

// this is to get the name
class GetNameClass{
    public:
        GetNameClass(){}
};
string Pokemon::operator,(GetNameClass dontCare){
    return name;
}
#define GET_NAME(x) (*x GetNameClass())

// this is to get the IS IN POKEBALL
class GetPokeballClass{
    public:
        GetPokeballClass(){}
};
int Pokemon::operator,(GetPokeballClass dontCare){
    return isInPokeball;
}
#define IS_IN_POKEBALL(x) (*x GetPokeballClass())


class truePokeball{
    public:
        truePokeball operator--(){
            return *this;
        }
        truePokeball operator-(){
            return *this;
        }

};

void baseAbility::operator,(truePokeball dontCare){
    switch(type){
        case Pokeball:
            poke->setIsInPokeball(false);
            break;
        default :
            throw invalid_argument("You cant have an A_GREEK_A or _ after this type of ability");
            break;
    }
}

#define NOT(x) (!(x)) 

template<class... Args>
bool checkAnd(const bool var, const Args&... args)
{
  return ((var == args) && ...);
}


template<class... Args>
bool checkOr(const bool var, const Args&... args)
{
  return ((var == args) || ...);
}

#define AND(...) checkAnd((__VA_ARGS__))
#define OR(...) checkOr((__VA_ARGS__))



#define IF if(
#define ELSE_IF ;}else if(
#define ELSE ;}else {

#define DO ){

#define SHOW cout << 

enum PassiveTypes{
    forRounds,
    afterRounds
};

class Passive{
    private:
        function <void()> passiveFunction;
        int rounds;
        PassiveTypes type;

    public:
        Passive(PassiveTypes type, int rounds): 
            type(type),rounds(rounds) {}


        Passive operator+(function<void()> _passiveFunction){
            passiveFunction = _passiveFunction;
            return *(this);
        }
        void tick(){
            // if for N rounds
            if(type == forRounds){ 
                if(rounds <= 0){
                    return ;
                }
                passiveFunction();
            }else if(rounds == 0){ // if after 5 rounds
                passiveFunction();
            }
            if(rounds < 0){
                return ;
            }
            rounds = rounds-1;
            
        }
};



#define FOR ;Pool,Passive(forRounds, 
#define AFTER ;Pool,Passive(afterRounds, 

#define ROUNDS )+[](


// α <-- this is to force vscode to make the file utf8

#endif