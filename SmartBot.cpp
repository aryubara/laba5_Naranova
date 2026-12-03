#include "SmartBot.h"
#include <algorithm>

using namespace std;

SmartBot::SmartBot()
    : transitionMatrix(MOVE_COUNT, vector<int>(MOVE_COUNT, 0)),
      rng(random_device{}()),
      lastPlayerMove(Move::Rock),
      hasLastMove(false) {
    
}

Move SmartBot::getRandomMove() {
    uniform_int_distribution<int> dist(0, MOVE_COUNT - 1);
    return static_cast<Move>(dist(rng));
}

Move SmartBot::getCounterMove(Move predictedMove) {
    vector<Move> counters;

    switch (predictedMove) {
        case Move::Rock:
            counters = {Move::Paper, Move::Spock};
            break;
        case Move::Paper:
            counters = {Move::Scissors, Move::Lizard};
            break;
        case Move::Scissors:
            counters = {Move::Rock, Move::Spock};
            break;
        case Move::Lizard:
            counters = {Move::Rock, Move::Scissors};
            break;
        case Move::Spock:
            counters = {Move::Paper, Move::Lizard};
            break;
    }

    // Случайный выбор одной из двух контр-фигур делает поведение бота менее предсказуемым
    uniform_int_distribution<size_t> dist(0, counters.size() - 1);
    return counters[dist(rng)];
}

Move SmartBot::makeMove() {
    if (!hasLastMove) {
        return getRandomMove();
    }

    int prevIndex = static_cast<int>(lastPlayerMove);
    const vector<int>& row = transitionMatrix[prevIndex];

    auto maxIt = max_element(row.begin(), row.end());
    int maxFreq = *maxIt;

    // Если после данного хода ещё ни разу не делался следующий ход (все нули),
    // данных для прогноза нет — делаем случайный ход
    if (maxFreq == 0) {
        return getRandomMove();
    }

    // список для самых вероятных след ходов соперника
    vector<Move> mostLikelyMoves;
    for (int i = 0; i < MOVE_COUNT; ++i) {
        if (row[i] == maxFreq) {
            mostLikelyMoves.push_back(static_cast<Move>(i));
        }
    }

    // Если несколько ходов встречались одинаково часто, выбираем прогноз случайно среди них
    uniform_int_distribution<size_t> dist(0, mostLikelyMoves.size() - 1);
    Move predictedMove = mostLikelyMoves[dist(rng)];

    // Возвращаем контр-фигуру, которая побеждает предсказанный ход
    return getCounterMove(predictedMove);
}

void SmartBot::learn(Move playerMove) {

    if (hasLastMove) {
        int prevIndex = static_cast<int>(lastPlayerMove);
        int currIndex = static_cast<int>(playerMove);
        transitionMatrix[prevIndex][currIndex]++;
    }

    // Сохраняем текущий ход как предыдущий для следующего раунда
    lastPlayerMove = playerMove;
    hasLastMove = true;
}

const vector<vector<int>>& SmartBot::getTransitionMatrix() const {
    return transitionMatrix;
}
