#pragma once

#include "Move.h"
#include <vector>
#include <random>

using namespace std;

class SmartBot {
private:
    //(строка — предыдущий ход, столбец — следующий ход)
    vector<vector<int>> transitionMatrix;
    mt19937 rng;
    Move lastPlayerMove;
    bool hasLastMove;
    Move getRandomMove();
    Move getCounterMove(Move predictedMove);

public:
    SmartBot();
    Move makeMove();

    void learn(Move playerMove);

    // Возвращает константную ссылку на матрицу переходов
    const vector<vector<int>>& getTransitionMatrix() const;
};
