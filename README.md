# C++ Pokemon DSL Engine

A C++ compiler-like game engine that implements a human-readable **Domain-Specific Language (DSL)** for game design. This project demonstrates C++ techniques, including **metaprogramming**, heavy **operator overloading**, and a robust **state-driven combat engine**.

## Overview

The core of this project is not just a game, but a **compiler-like engine** built entirely within C++. It allows game designers to define Pokemon entities and complex combat abilities using a custom syntax that hides the underlying C++ complexity.

### Key Features
*   **Custom DSL Syntax:** Define game logic using keywords like `CREATE POKEMON`, `ACTION: START`, and `FOR 5 ROUNDS DO`.
*   **Advanced Metaprogramming:** Utilizes the C++ preprocessor and operator overloading to create an embedded language.
*   **Dynamic Combat Engine:** Handles round-based state management, health tracking, and complex passive abilities.
*   **Modular Architecture:** A clear separation between the "Engine" (Headers) and the "Game Logic" (Demo source).

## Technical Deep Dive

### 1. Metaprogramming & DSL Implementation
The engine uses a combination of macros and operator overloading (specifically the comma `,` and addition `+` operators) to enable a declarative syntax. This allows for a "scripting" experience within a compiled language.

### 2. Command Pattern & State Machine
Combat abilities that last for multiple rounds are implemented using a command-based approach. The `Passive` class acts as a state tracker, ensuring that time-delayed or recurring actions are executed correctly by the game loop.

### 3. Registry Pattern
The `PokemonPool` acts as a central registry, utilizing mapping structures to link Pokemon to their dynamically defined ability sets, demonstrating efficient data structure management.

## Project Structure

```text
cpp-pokemon-dsl-engine/
├── include/
│   ├── Pokemon.h           # Base Entity definitions
│   ├── PokemonAbilities.h  # Combat logic and DSL keywords
│   └── PokemonLeague.h     # Game controller and state machine
├── src/
│   └── main.cpp            # Demo implementation showcasing the DSL
└── README.md
```

## Usage

### Prerequisites
*   A C++ compiler supporting C++11 or higher (e.g., `g++`, `clang++`).

### Compilation
You can compile the demo using a single command:

```bash
g++ -Iinclude src/main.cpp -o pokemon-demo
```

### Running the Demo
```bash
./pokemon-demo
```
