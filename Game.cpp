#include "Game.h"
#include <iostream>
#include <vector>
#include <algorithm>
#include <iomanip>
#include <cctype>

using namespace std;

Game::Game() : bot1(), bot2(), score() {
}

void Game::printWelcome() const {
    cout << "==========================================================\n";
    cout << "     КАМЕНЬ, НОЖНИЦЫ, БУМАГА, ЯЩЕРИЦА, СПОК (C++)\n";
    cout << "    Режим: 1 игрок и 2 бота (выбывание и дуэль 1 на 1)\n";
    cout << "==========================================================\n";
}

void Game::printRules() const {
    cout << "\n--- ПРАВИЛА ИГРЫ ---\n";
    cout << "1. Ножницы режут бумагу\n";
    cout << "2. Бумага накрывает камень\n";
    cout << "3. Камень давит ящерицу\n";
    cout << "4. Ящерица отравляет Спока\n";
    cout << "5. Спок ломает ножницы\n";
    cout << "6. Ножницы обезглавливают ящерицу\n";
    cout << "7. Ящерица съедает бумагу\n";
    cout << "8. Бумага подставляет Спока\n";
    cout << "9. Спок испаряет камень\n";
    cout << "10. Камень разбивает ножницы\n";
    cout << "\n--- ПРАВИЛА РАУНДА НА ТРОИХ ---\n";
    cout << "1. Если все 3 фигуры одинаковые или все 3 разные — ничья.\n";
    cout << "2. Если один участник побил обоих соперников — он сразу побеждает.\n";
    cout << "3. Если двое побили третьего (например, Камень, Камень, Ножницы),\n";
    cout << "   проигравший выбывает, а двое оставшихся играют дуэль до победы!\n";
    cout << "-------------------------------\n";
}

void Game::printMenu() const {
    cout << "\nВыберите ваш ход:\n";
    cout << "  [1] Камень    [2] Бумага    [3] Ножницы\n";
    cout << "  [4] Ящерица   [5] Спок\n";
    cout << "Дополнительно: [r] Правила | [m] Матрицы ботов | [0] Выход\n";
    cout << "Ваш выбор: ";
}

void Game::printScore() const {
    cout << "Общий счёт -> Игрок: " << score.playerWins
         << " | Бот 1: " << score.bot1Wins
         << " | Бот 2: " << score.bot2Wins
         << " | Ничьи: " << score.draws
         << " (Раундов: " << score.totalRounds() << ")\n";
}

void Game::printSingleMatrix(const string& title, const vector<vector<int>>& matrix) const {
    const vector<string> labels = {"Кам", "Бум", "Нож", "Яще", "Спо"};

    cout << "\n--- " << title << " ---\n";
    cout << "Строка = прошлый ход, столбец = следующий ход\n\n";

    // Выравниваем столбцы вручную, так как символы кириллицы в UTF-8 занимают
    // по 2 байта и стандартный setw считает байты, а не видимые символы.
    cout << "     ";
    for (const string& label : labels) {
        cout << "   " << label;
    }
    cout << "\n";

    for (int i = 0; i < MOVE_COUNT; ++i) {
        cout << labels[i] << "  ";
        for (int j = 0; j < MOVE_COUNT; ++j) {
            cout << setw(6) << matrix[i][j];
        }
        cout << "\n";
    }
    cout << "--------------------------------------------------\n";
}

void Game::printBotMatrices() const {
    printSingleMatrix("МАТРИЦА БОТА 1 (анализ ходов Игрока)", bot1.getTransitionMatrix());
    printSingleMatrix("МАТРИЦА БОТА 2 (анализ ходов Бота 1)", bot2.getTransitionMatrix());
}

int Game::determineWinner(Move first, Move second) const {
    if (first == second) {
        return 0;  // Ничья
    }

    // Проверяем все выигрышные комбинации для первого участника
    bool firstWins =
        (first == Move::Rock     && (second == Move::Scissors || second == Move::Lizard)) ||
        (first == Move::Paper    && (second == Move::Rock     || second == Move::Spock))  ||
        (first == Move::Scissors && (second == Move::Paper    || second == Move::Lizard)) ||
        (first == Move::Lizard   && (second == Move::Paper    || second == Move::Spock))  ||
        (first == Move::Spock    && (second == Move::Rock     || second == Move::Scissors));

    return firstWins ? 1 : -1;
}

string Game::getActionDescription(Move winner, Move loser) const {
    if (winner == Move::Scissors && loser == Move::Paper)    return "Ножницы режут бумагу";
    if (winner == Move::Paper    && loser == Move::Rock)     return "Бумага накрывает камень";
    if (winner == Move::Rock     && loser == Move::Lizard)   return "Камень давит ящерицу";
    if (winner == Move::Lizard   && loser == Move::Spock)    return "Ящерица отравляет Спока";
    if (winner == Move::Spock    && loser == Move::Scissors) return "Спок ломает ножницы";
    if (winner == Move::Scissors && loser == Move::Lizard)   return "Ножницы обезглавливают ящерицу";
    if (winner == Move::Lizard   && loser == Move::Paper)    return "Ящерица съедает бумагу";
    if (winner == Move::Paper    && loser == Move::Spock)    return "Бумага подставляет Спока";
    if (winner == Move::Spock    && loser == Move::Rock)     return "Спок испаряет камень";
    if (winner == Move::Rock     && loser == Move::Scissors) return "Камень разбивает ножницы";
    return "";
}

bool Game::readDuelPlayerMove(Move& outMove) const {
    while (true) {
        cout << "Ваш ход в дуэли ([1] Камень, [2] Бумага, [3] Ножницы, [4] Ящерица, [5] Спок): ";
        string input;
        if (!(cin >> input)) {
            return false;
        }
        if (input == "1") { outMove = Move::Rock;     return true; }
        if (input == "2") { outMove = Move::Paper;    return true; }
        if (input == "3") { outMove = Move::Scissors; return true; }
        if (input == "4") { outMove = Move::Lizard;   return true; }
        if (input == "5") { outMove = Move::Spock;    return true; }

        cout << "В дуэли нужно доиграть раунд! Введите число от 1 до 5.\n";
    }
}

int Game::playDuel(int finalistA, int finalistB) {
    const vector<string> names = {"Игрок", "Бот 1", "Бот 2"};
    cout << "\n>>> ДУЭЛЬ ДО ПОБЕДЫ: " << names[finalistA] << " vs " << names[finalistB] << " <<<\n";

    int attempt = 1;
    while (true) {
        // Оба бота выбирают ходы честно — строго ДО ввода игрока
        Move b1Move = bot1.makeMove();
        Move b2Move = bot2.makeMove();
        Move pMove = Move::Rock;

        // Если в дуэли участвует Игрок (индекс 0), запрашиваем его ход
        if (finalistA == 0 || finalistB == 0) {
            if (!readDuelPlayerMove(pMove)) {
                return -1;
            }
        }

        Move moves[3] = {pMove, b1Move, b2Move};
        Move moveA = moves[finalistA];
        Move moveB = moves[finalistB];

        cout << "Дуэль (попытка " << attempt << ") -> "
             << names[finalistA] << ": " << moveToString(moveA)
             << " | " << names[finalistB] << ": " << moveToString(moveB) << "\n";

        // Обучаем ботов только после того, как ходы в этой попытке дуэли сделаны
        if (finalistA == 0 || finalistB == 0) {
            bot1.learn(pMove);
        }
        if (finalistA == 1 || finalistB == 1) {
            bot2.learn(b1Move);
        }

        int res = determineWinner(moveA, moveB);
        if (res == 1) {
            cout << "В дуэли побеждает " << names[finalistA]
                 << "! (" << getActionDescription(moveA, moveB) << ")\n";
            return finalistA;
        }
        if (res == -1) {
            cout << "В дуэли побеждает " << names[finalistB]
                 << "! (" << getActionDescription(moveB, moveA) << ")\n";
            return finalistB;
        }

        cout << "В дуэли снова ничья — переигрываем!\n";
        attempt++;
    }
}

void Game::resolveRound(Move playerMove, Move bot1Move, Move bot2Move) {
    const vector<string> names = {"Игрок", "Бот 1", "Бот 2"};
    const Move moves[3] = {playerMove, bot1Move, bot2Move};

    cout << "\nХоды -> Игрок: " << moveToString(playerMove)
         << " | Бот 1: " << moveToString(bot1Move)
         << " | Бот 2: " << moveToString(bot2Move) << "\n";

    // Случай 1: все 3 фигуры одинаковые или все 3 фигуры разные -> ничья
    bool allSame = (moves[0] == moves[1]) && (moves[1] == moves[2]);
    bool allDifferent = (moves[0] != moves[1]) &&
                        (moves[1] != moves[2]) &&
                        (moves[0] != moves[2]);

    if (allSame || allDifferent) {
        score.draws++;
        cout << "Результат раунда: Ничья! ("
             << (allSame ? "все выбрали одинаковую фигуру" : "все три фигуры разные")
             << ")\n";
        printScore();
        return;
    }

    // Подсчитываем для каждого участника, сколько соперников он побил (0, 1 или 2)
    int winsCount[3] = {0, 0, 0};
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            if (i != j && determineWinner(moves[i], moves[j]) == 1) {
                winsCount[i]++;
            }
        }
    }

    int roundWinner = -1;

    // Случай 2: один участник побил сразу обоих соперников (2 победы из 2)
    for (int i = 0; i < 3; ++i) {
        if (winsCount[i] == 2) {
            roundWinner = i;
            break;
        }
    }

    if (roundWinner != -1) {
        cout << "Победитель раунда: " << names[roundWinner]
             << " (фигура «" << moveToString(moves[roundWinner]) << "» побила всех)!\n";
    } else {
        // Случай 3: двое показали одинаковую фигуру и побили третьего
        // (например, Камень, Камень, Ножницы — Ножницы выбывают, двое оставшихся идут в дуэль)
        vector<int> finalists;
        int eliminated = -1;
        for (int i = 0; i < 3; ++i) {
            if (winsCount[i] == 1) {
                finalists.push_back(i);
            } else {
                eliminated = i;
            }
        }

        cout << "Выбывает: " << names[eliminated]
             << " (фигура «" << moveToString(moves[eliminated]) << "» проиграла обоим)!\n";

        roundWinner = playDuel(finalists[0], finalists[1]);
        if (roundWinner == -1) {
            return;
        }
        cout << "Итоговый победитель раунда: " << names[roundWinner] << "!\n";
    }

    // Начисляем победу в структуру Score
    if (roundWinner == 0) {
        score.playerWins++;
    } else if (roundWinner == 1) {
        score.bot1Wins++;
    } else if (roundWinner == 2) {
        score.bot2Wins++;
    }

    printScore();
}

void Game::printFinalSummary() const {
    cout << "\n====================== ИТОГИ ИГРЫ ======================\n";
    printScore();

    // Находим максимальное количество побед среди трёх участников с помощью <algorithm>
    int maxWins = max({score.playerWins, score.bot1Wins, score.bot2Wins});

    if (maxWins == 0) {
        cout << "Ни один из участников не одержал побед — общая ничья!\n";
        cout << "========================================================\n";
        return;
    }

    // Собираем всех лидеров (на случай равенства побед на первом месте)
    vector<string> leaders;
    if (score.playerWins == maxWins) leaders.push_back("Игрок");
    if (score.bot1Wins == maxWins)   leaders.push_back("Бот 1");
    if (score.bot2Wins == maxWins)   leaders.push_back("Бот 2");

    if (leaders.size() == 1) {
        cout << "Победитель сессии: " << leaders[0] << " (" << maxWins << " побед)!\n";
    } else {
        cout << "Ничья на первом месте (" << maxWins << " побед): ";
        for (size_t i = 0; i < leaders.size(); ++i) {
            if (i > 0) cout << ", ";
            cout << leaders[i];
        }
        cout << "!\n";
    }
    cout << "========================================================\n";
}

void Game::run() {
    printWelcome();
    printRules();

    while (true) {
        // ГАРАНТИЯ ЧЕСТНОСТИ ОБОИХ БОТОВ:
        // Оба бота выбирают свои фигуры СТРОГО ДО того, как игрок введёт свой ход
        // и до обновления их матриц переходов методом learn().
        Move bot1Move = bot1.makeMove();
        Move bot2Move = bot2.makeMove();

        printMenu();

        string input;
        if (!(cin >> input)) {
            cout << "\nВвод завершён.\n";
            break;
        }

        // Приводим ввод к нижнему регистру для удобства пользователя (с помощью <algorithm>)
        transform(input.begin(), input.end(), input.begin(),
                  [](unsigned char c) { return static_cast<char>(tolower(c)); });

        if (input == "0" || input == "q" || input == "exit") {
            break;
        }

        if (input == "r") {
            printRules();
            continue;
        }

        if (input == "m") {
            printBotMatrices();
            continue;
        }

        Move playerMove;
        if (input == "1") {
            playerMove = Move::Rock;
        } else if (input == "2") {
            playerMove = Move::Paper;
        } else if (input == "3") {
            playerMove = Move::Scissors;
        } else if (input == "4") {
            playerMove = Move::Lizard;
        } else if (input == "5") {
            playerMove = Move::Spock;
        } else {
            cout << "Ошибка ввода! Введите число от 1 до 5, 'r', 'm' или '0'.\n";
            continue;
        }

        // Обновляем матрицы переходов по основному броску (после того как все ходы сделаны),
        // чтобы в случае перехода к дуэли боты уже учитывали этот ход.
        bot1.learn(playerMove);
        bot2.learn(bot1Move);

        // Определяем исход раунда (ничья, мгновенная победа или дуэль до победного конца)
        resolveRound(playerMove, bot1Move, bot2Move);
    }

    printFinalSummary();
}