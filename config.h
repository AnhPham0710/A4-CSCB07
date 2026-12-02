#ifndef CONFIG_H
#define CONFIG_H

// fields for board/tile parameter
inline constexpr int tileWidth = 8; // should be higher than 7
inline constexpr int tileHeight = 5; // should be higher than 4
inline constexpr int verticalTiles = 11;
inline constexpr int horizontalTiles = 11;

// gameplay constants
inline constexpr int MAX_TIM_CUP_AMOUNT = 4; // default: 4
inline constexpr double TIMS_CUP_CHANCE = 0.01; // default: 0.01
inline constexpr double MORTGAGE_RATE = 0.5;
inline constexpr double IMPROVEMENT_SALE_RATE = 0.5;
inline constexpr double UNMORTGAGE_TAX = 0.1;
inline constexpr int PLAYER_STARTING_MONEY = 1500;

#endif