#include "PokemonLeague.h"

BEGIN_GAME


    CREATE POKEMON{
        NAME: "Charmander",
        TYPE: Fire, 
        HP: 50
    }

    CREATE POKEMONS [
        POKEMON {
            NAME: "Charmander2",
            TYPE: "Fire", 
            HP: 50
        },
        POKEMON {
            NAME: "Charmander3",
            TYPE: Fire, 
            HP: 50
        }
    ]

    CREATE ABILITY{
        NAME : "PAPAPEGKAS",
        ACTION: START
            DAMAGE DEFENDER 20
            POKEBALL ATTACKER _
            POKEBALL ATTACKER ---A_GREEK_A;
            FOR 5 ROUNDS DO
                SHOW "mom" << endl;
            END
            AFTER 1 ROUNDS DO
                SHOW "LOLAS" << endl;
            END
        END
    }

    CREATE ABILITIES[
        ABILITY{
            NAME : "PAPAPEGKAS2",
            ACTION: START
                DAMAGE DEFENDER 20
                POKEBALL ATTACKER _
                POKEBALL ATTACKER ---A_GREEK_A;
                FOR 5 ROUNDS DO
                    SHOW "mom" << endl;
                END
                AFTER 1 ROUNDS DO
                    SHOW "LOLAS" << endl;
                END
            END
        },
        ABILITY{
            NAME : "PAPAPEGKAS3",
            ACTION: START
                DAMAGE DEFENDER 20
                POKEBALL ATTACKER _
                POKEBALL ATTACKER ---A_GREEK_A;
                FOR 5 ROUNDS DO
                    SHOW "mom" << endl;
                END
                AFTER 1 ROUNDS DO
                    SHOW "LOLAS" << endl;
                END
            END
        }
    ]


END_GAME

