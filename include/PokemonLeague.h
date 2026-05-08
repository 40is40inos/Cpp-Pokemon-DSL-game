#ifndef POKEMONLEAGUE_HEADER
#define POKEMONLEAGUE_HEADER

#include <iostream>
#include <string>
#include <vector>
#include <functional>
#include <map>
#include "Pokemon.h"
#include "PokemonAbilities.h"


using namespace std;


// forward declaration 
class Pokemon;      // a single pokemon
class PokemonArray; // a pokemon aggregator


#define INTRO  cout << "=================================POKEMON THE GAME=================================" << endl;
#define BAR cout << "-------------------------" << endl;
#define NEWLINE cout << endl;
#define PRINT_ROUND(x) cout << "Round: " << *x << endl;
#define ROUND_SPLIT cout << "~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~" <<endl;
#define EXECUTE_ABILITY cout << "############################" << endl;
#define PASSIVES cout << "^^^^^^^^^^^^^ PASSIVES ^^^^^^^^^^^^^" << endl;
class PokemonAbilities;         // a single ability
class PokemonAbilitiesArray;    // an array of abilities
class Passive;                  // used for abilities that last rounds

class AbilityNameAggregator;
class PokemonTeacher;
class Pokemon;
class PokemonPool ; 


class PokemonPool {
    // PokemonPool has only one instance that is created in the very start of the program
    // it stores everything, pokemons, abilities and passives
    private :
        bool gameEnded = false;
        vector<Pokemon> Pokemons;
        vector<PokemonAbilities> Abilities;
        vector<Passive> Passives;
        // this holds pokemonName -> ["abilityname","abilityname2"]
        map<string, vector<string>> registeredAbilities;

    public :
        PokemonPool(){}
    
    void operator,(Passive _passive);

    // register a pokemon
    void operator+(Pokemon _newPokemon){
        Pokemons.push_back(_newPokemon);
    }

    // register a pokemon array
    void operator+(PokemonArray _listPokemon){
        for(auto poke : _listPokemon.getPool()){
                Pokemons.push_back(poke);
        }
    }

    // register an ability
    void operator+(PokemonAbilities _ability){
        Abilities.push_back(_ability);
    }

    // register an ability array
    void operator+(PokemonAbilitiesArray _listAbilities){
        for(auto poke : _listAbilities.getPool()){
            Abilities.push_back(poke);
        }
    }

    // register PokemonTeachers
    void operator,(PokemonTeacher teacher);

    void printRegisteredAbilities(){
        for(const auto& elem : registeredAbilities)
        {
            cout << "Pokemon " << elem.first  << " has abilities:" << endl;
            for(const auto& ability : elem.second){
                cout << ability << endl;
            }
        }
    }

    void printAll() {
        // for(auto poke : Pokemons){
        //     poke.print();
        // }
        // this is tmp
        // (*Abilities.begin()).execute(&(*Pokemons.begin()),&(* Pokemons.begin()), this);
        // (*Abilities.begin()).execute(&(*Pokemons.begin()),&(* Pokemons.begin()), this);
        // (*Abilities.begin()).execute(&(*Pokemons.begin()),&(* Pokemons.begin()), this);
        // (*Abilities.begin()).execute(&(*Pokemons.begin()),&(* Pokemons.begin()), this);
        
        
        // printRegisteredAbilities();
        // (*Abilities.begin()).execute(&(*Pokemons.begin()),&(* Pokemons.begin()), this);

        // cout << Passives.size() << endl;

        // for (auto passive = Passives.begin(); passive != Passives.end(); ++passive){
        //     (*passive).tick();
        // }
        // for(auto poke : Pokemons){
        //     poke.print();
        // }
        // for(auto ability : Abilities){
        //     ability.print();
        // }
    }

    void printPokemonNames(){
        for(auto pokemon : Pokemons){
            cout << pokemon.getName() << endl;
        }
    }

    bool doesPokemonExist(const string& str){
        for(auto pokemon : Pokemons){
            if(str == pokemon.getName()){
                return true;
            }
        }
        return false;
    }

    // prints for the given pokemon the registered abilities
    void printPokemonAbilities(const string name, const string player){
        NEWLINE
        cout << name <<"("<<player<<")"<< " select ability:" << endl;
        for(auto ability : registeredAbilities.at(name)){
            cout << ability << endl;
        }
    }

    // makes the player choose an ability
    string choosePokemon(){
        string str;
        printPokemonNames();
        NEWLINE
        cin >> str;
        while(!doesPokemonExist(str)){
            printPokemonNames();
            NEWLINE
            cin >> str;
        }

        return str;
    }

    // checks if for the given pokemon the ability exists
    bool doesPokemonWithAbilityExists(const string pokemonName , const string abilityName){
        for(auto ability : registeredAbilities.at(pokemonName)){
            if(ability == abilityName){
                return true;
            }
        }
        return false;
    }

    // makes the player choose an ability
    string chooseAbility(string pokemonName, string player){
        
        string ability;
        printPokemonAbilities(pokemonName, player);

        NEWLINE
        cin >> ability;
        while(!doesPokemonWithAbilityExists(pokemonName,ability)){
            printPokemonAbilities(pokemonName, player);
            NEWLINE
            cin >> ability;
        }

        return ability;
    }
    

    // executes the ability
    void executeAbility(Pokemon * attacker , Pokemon * defender, string abilityName){
        EXECUTE_ABILITY
        PokemonAbilities ability;
        for(auto ability : Abilities ){
            if(ability.getName() == abilityName){
                ability.execute(attacker, defender, this); // AUTOO
            }
        }
        EXECUTE_ABILITY
    }

    // represents each round
    void round(Pokemon * player1 , Pokemon * player2, int * rounds){
        NEWLINE

        string abilityPlayer1, abilityPlayer2;


        NEWLINE

        ROUND_SPLIT
        cout << "Round " << *rounds << endl;
        ROUND_SPLIT
        
        if(player1->getIsInPokeball()){
            cout << player1->getName() << "(Player1) has not a pokemon out of pokeball so he can't cast an ability"<<endl;
        }else{
            abilityPlayer1 = chooseAbility(player1->getName(), "Player1");
            player1->print();
            player2->print();
            executeAbility(player1 , player2 , abilityPlayer1);
        }

        // check to see if player2 died
        if(player2->getHP() <= 0){

            gameEnded = true;
            return;
        }

        if(player2->getIsInPokeball()){
            cout << player2->getName() << "(Player2) has not a pokemon out of pokeball so he can't cast an ability"<<endl;
        }else{
            abilityPlayer2 = chooseAbility(player2->getName(), "Player2");
            player2->print();
            player1->print();

            executeAbility(player2 , player1 , abilityPlayer2);
        }


        // execute passives
        PASSIVES
        for (auto passive = Passives.begin(); passive != Passives.end(); ++passive){
            (*passive).tick();
        }

        if(player1->getHP() <= 0 || player1->getHP() <= 1){
            gameEnded = true;
        }

        (*rounds) += 1;
    }

    void duel(){
        
        string player1, player2;
        
        INTRO
        cout << "Player 1 select pokemon :" << endl;
        
        player1 = choosePokemon();
        NEWLINE
        BAR
        cout << "Player 2 select pokemon :" << endl;
        player2 = choosePokemon();
        NEWLINE
        BAR
        cout << "Player 1 choose: " << player1 << "\nPlayer 2 choose: " << player2 << endl;
        BAR
        int rounds = 1;

        Pokemon  player1pokemon ,  player2pokemon ;
        for(auto pokemon : Pokemons){
            if(pokemon.getName() == player1){
                player1pokemon = pokemon;
            }
            if(pokemon.getName() == player2){
                player2pokemon = pokemon;
            }
        }

        while(!gameEnded){
            round(&player1pokemon, &player2pokemon , &rounds);
        }

        if(player1pokemon.getHP() <= 0 && player2pokemon.getHP()){
            cout << "Both pokemons died good job" << endl;
        }else if(player1pokemon.getHP() <= 0){
            cout << "Player 2 won with" <<  endl; 
            player2pokemon.print(); 
        }else {
            cout << "Player 1 won with" <<  endl; 
            player1pokemon.print(); 
        }

        return ;
    }
};
void PokemonPool::operator,(Passive _passive){
    Passives.push_back(_passive);
}

#define BEGIN_GAME PokemonPool Pool; int main() { 

#define END_GAME ;Pool.duel();return 0;};

// CREATE is used to create a pokemon or ability, 
// The ";" is used to cover the previous command's end
// The "Pool +" is used to add the created pokemon or ability to the pool 
// with the operator+ which is overloaded above in PokemonPool class
#define CREATE ;Pool +


#define DEAR ;Pool , PokemonTeacher(
#define LEARN  )
// this will collect the pokemon name and the ability names this pokemon will have
class PokemonTeacher{
    private:
        vector<string> AbilityNames;
        string PokemonName;
    public:
        PokemonTeacher(){}
        PokemonTeacher(const string& name) : PokemonName(name){}

        PokemonTeacher operator[](AbilityNameAggregator abilities);

        void printNames(){
            cout << PokemonName << endl;
            for(auto abilityName : AbilityNames){
                cout << abilityName << endl;
            }
        }

        string getName(){return PokemonName;}
        vector<string> getAbilities(){return AbilityNames;}
};

// this is to teach the pokemons the abilities
void PokemonPool::operator,(PokemonTeacher teacher){
    bool flag = false;

    // check if the pokemon exists
    const string _name = teacher.getName();
    for(auto pokemon : Pokemons){
        if(pokemon.getName() == _name){
            flag = true;
        }
    }
    if(!flag){
        throw invalid_argument("This pokemon doesn't exist");
    }

    // check if the abilities exist
    const vector<string> _abilities = teacher.getAbilities();

    for(auto abilityNameToCheck : _abilities){
        flag = false;
        for(auto abilityWeHave : Abilities){
            if(abilityWeHave.getName() == abilityNameToCheck){
                flag = true;
            }
        }
        if(!flag){
            throw invalid_argument("This ability doesn't exist");
        }
    }
    registeredAbilities.insert(pair<string, vector<string>>(_name,_abilities));
}


#define ABILITY_NAME(x) - AbilityNameAggregator(x)
// this will collect all ABILITY_NAME(x)
class AbilityNameAggregator{
    private:
        vector<string> Pool;
    public:
        AbilityNameAggregator(const string& name) {
            Pool.push_back(name);
        }

        vector<string> getPool () {
            return Pool;
        }

        AbilityNameAggregator operator-(){
            return (*this);
        }
        AbilityNameAggregator operator-(AbilityNameAggregator _abilityNameAggregator){
            for(auto abilityName : _abilityNameAggregator.getPool()){
                Pool.push_back(abilityName);
            }
            return (*this);
        }

        void printNames(){
            for(auto abilityName : Pool){
                cout << abilityName << endl;
            }
        }
};

PokemonTeacher PokemonTeacher::operator[](AbilityNameAggregator abilities){
    AbilityNames = abilities.getPool();
    return (*this);
}






// α <-- this is to force vscode to make the file utf8
#endif