// Minimax.hpp
#pragma once
#include "SimpleVector.hpp"
#include "Board.hpp"
#include "MoveGenerator.hpp"
#include "Types.hpp"
#include "Evaluator.hpp"

class Minimax {
public:
    // Поиск оптимального хода с заданной глубиной полуходов.
    // Возвращает false, если доступных ходов нет.
    static bool find_best_move(const Board& board, int depth, Move& out_move);

private:
    static int search(const Board& board, int depth, int alpha, int beta, bool is_maximizing);
};