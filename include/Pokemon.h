#ifndef POKEMON_HEADER // if this header is not defined, define it
#define POKEMON_HEADER

#include <iostream>
#include <string>
#include <vector>

using namespace std;

// Forward declarations
class PokemonArray;
class Pokemon;

class GetHpClass;
class GetTypeClass;
class GetNameClass;
class GetPokeballClass;


// Enum for Pokemon types
enum PokemonType {
    Fire,
    Grass,
    Water,
    Electric
};



// Pokemon class definition
class Pokemon {
    private:
        string name;
        PokemonType type;
        int hp;
        bool isInPokeball = false;

    public:
        // Constructor
        Pokemon(){};
        Pokemon(const string& name, const string& _type, int hp) : name(name), hp(hp) { // constructor for the type to be string

            if(_type == "Fire"){
                type = Fire;
            }else if(_type == "Grass"){
                type = Grass;
            }else if(_type == "Water"){
                type = Water;
            }else if(_type == "Electric"){
                type = Electric;
            }else {
                throw invalid_argument("This type shouldnt exist");
            }
        }
        Pokemon(const string& name, PokemonType type, int hp) : name(name), hp(hp) , type(type) {}  // constructor for the type to be enum

        // Getter functions
        const string& getName() const {
            return name;
        }

        PokemonType getType() const {
            return type;
        }

        void dealDamage(int num){
            hp = hp - num;
        }

        void heal(int num){
            hp = hp + num;
        }

        int getHP() const {
            return hp;
        }

        void print() {
            cout << "Name: " << name << endl;
            cout << "HP: " << hp << endl;
        }

        bool getIsInPokeball(){
            return isInPokeball;
        }

        void setIsInPokeball (bool _isInPokeball){
            if(_isInPokeball){
                cout << name << " got out of the pokeball" << endl;
            }else{
                cout << name << " got into the pokeball" << endl;
            }
            isInPokeball = _isInPokeball;
        }

        // These are used in PokemonAbilities.h for the abilities to work
        int operator,(GetHpClass dontCare);
        string operator,(GetTypeClass dontCare);
        string operator,(GetNameClass dontCare);
        int operator,(GetPokeballClass dontCare);

        PokemonArray operator,(Pokemon _newPokemon);
};

// Pokemon Aggregator
class PokemonArray {
    private :
        vector<Pokemon> Pool;
    public :
        PokemonArray(){}
        PokemonArray(Pokemon a, Pokemon b){ 
            // add to pool
            Pool.push_back(a);
            Pool.push_back(b);
        }
   
        vector<Pokemon> getPool(){return Pool;}

        PokemonArray operator,(PokemonArray _newArray){
            Pool.insert(Pool.end(), _newArray.getPool().begin(),  _newArray.getPool().end());
            // insert's arguments: (where to put, from where to take, until where to take)
            return *this;
        }

        PokemonArray operator[](PokemonArray   _newArray){
            // Merges Pokemon to array
            // Is used for the empty PokemonArray that is created by "#define START ..." lamda function in PokemonAbilities.h, 
            // to aggregate the pokemon that main will give
            for(auto poke : _newArray.getPool()){
                Pool.push_back(poke);
            }
            return *this;
        }

};

// Merges two pokemon together to produce pokemon array
PokemonArray Pokemon::operator,(Pokemon _newPokemon){
    return PokemonArray(Pokemon(name, type, hp), _newPokemon);
}


#define POKEMON Pokemon

#define POKEMONS PokemonArray()

// α <-- this is to force vscode to make the file utf8

#endif


