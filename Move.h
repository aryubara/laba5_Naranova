#pragma once

#include <string>

using namespace std;

constexpr int MOVE_COUNT = 5;

enum class Move {
    Rock = 0,      // Камень
    Paper = 1,     // Бумага
    Scissors = 2,  // Ножницы
    Lizard = 3,    // Ящерица
    Spock = 4      // Спок
};

struct Score {
    int playerWins = 0;  // Количество побед игрока в раундах
    int bot1Wins = 0;    // Количество побед Бота 1 в раундах
    int bot2Wins = 0;    // Количество побед Бота 2 в раундах
    int draws = 0;       // Количество ничьих в раундах

    // Возвращает общее количество сыгранных раундов
    int totalRounds() const {
        return playerWins + bot1Wins + bot2Wins + draws;
    }

    
    void reset() {
        playerWins = 0;
        bot1Wins = 0;
        bot2Wins = 0;
        draws = 0;
    }
};

inline string moveToString(Move move) {
    switch (move) {
        case Move::Rock:     return "Камень";
        case Move::Paper:    return "Бумага";
        case Move::Scissors: return "Ножницы";
        case Move::Lizard:   return "Ящерица";
        case Move::Spock:    return "Спок";
        default:             return "Неизвестно";
    }
}