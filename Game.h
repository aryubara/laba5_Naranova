#pragma once

#include "Move.h"
#include "SmartBot.h"
#include <string>

using namespace std;

class Game {
private:
    SmartBot bot1;  
    SmartBot bot2;  
    Score score;    // счет побед и ничьих

    
    void printWelcome() const;

    
    void printRules() const;

    
    void printMenu() const;

    
    void printScore() const;

    
    void printSingleMatrix(const string& title, const vector<vector<int>>& matrix) const;

    void printBotMatrices() const;

    // Определяет победителя в паре:
    // возвращает 1 (победил первый), -1 (победил второй) или 0 (ничья)
    int determineWinner(Move first, Move second) const;

    // Возвращает текстовое описание исхода 
    string getActionDescription(Move winner, Move loser) const;

    // Считывает ход игрока в дуэли 
       bool readDuelPlayerMove(Move& outMove) const;

    // Проводит дуэль между двумя оставшимися участниками до победного конца.
    // Индексы участников: 0 — Игрок, 1 — Бот 1, 2 — Бот 2.
    // Возвращает индекс победителя дуэли (или -1, если игрок прервал ввод).
    int playDuel(int finalistA, int finalistB);

    // Обрабатывает раунд: определяет, есть ли сразу победитель, ничья или дуэль двоих
    void resolveRound(Move playerMove, Move bot1Move, Move bot2Move);

    // Выводит итоговый рейтинг участников при завершении игры
    void printFinalSummary() const;

public:
    
    Game();

    
    void run();
};