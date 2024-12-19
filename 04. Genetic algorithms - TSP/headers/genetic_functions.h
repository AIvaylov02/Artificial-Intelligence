#pragma once
#include "helper_functions.h"
#include <algorithm>
#include "../headers/crossover.h"
#include "../headers/selections/roulette_selection.h"
#include "../headers/selections/rank_selection.h"
#include "../headers/selections/truncation_selection.h"
#include "../headers/mutator.h"

void generateInitialSubPopulation(int pathLen, std::vector<std::pair<size_t, Path>>& costs, int initialStepFromPlacesArray, size_t maxElementsCapForThisPermutation);
void generateInitialPopulation(int pathLen, std::vector<std::pair<size_t, Path>>& costs);
void performEvolutionRound(std::vector<std::pair<size_t, Path>>& costs, Selection* selection, Mutator& mutator, int evolutionRound);
void mutatePopulation(Mutator& mutator, std::vector<std::pair<size_t, Path>>& costs, int pathLen, int currentTurn);
void truncatePopulation(std::vector<std::pair<size_t, Path>>& costs, int pathsToRemain);