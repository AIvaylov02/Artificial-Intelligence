cmake_minimum_required (VERSION 3.24)

project ("AI_HW_05_Games_Tic_Tac_Toe")

# Use cmake with --preset <name_of_preset_in_CMakePresets.json> to overwrite the cache variables

# TODO - refactor the setting into the main CML when CMake orchestrator is present on project level

set(CMAKE_CXX_STANDARD 14 CACHE STRING "Default C++ standard used for the project")
set(CMAKE_CXX_STANDARD_REQUIRED ON CACHE BOOL "Require a strict C++ standard to be defined for the project")

# Makes it easier to display some useful info
include(CMakePrintHelpers)

# ################################################################################
#
# Public library (for use by others): Stricmp
#

add_library(TicTacToeBoard)


# TODO - once the architecture gets updated (no cyclic dependencies), redo the below configuration into 3-4 independent libraries!
target_sources(TicTacToeBoard
    PUBLIC
        headers/board.h
    PRIVATE
        headers/move.h
        headers/game_state.h
        headers/bot.h
        src/board.cpp
        src/bot.cpp
        src/move.cpp
)

# # ################################################################################
# #
# # Executable
# #

add_executable(HW5-TicTacToe-Game)

target_sources(HW5-TicTacToe-Game
    PRIVATE
        src/main.cpp
)

target_link_libraries(HW5-TicTacToe-Game
    PRIVATE
        TicTacToeBoard
)