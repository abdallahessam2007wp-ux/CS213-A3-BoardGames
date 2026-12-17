#pragma once
#include "BoardGame_Framework.h"
#include <algorithm>
#include <memory>
#include <optional>
#include <string>
#include <vector>
using namespace std;

template <typename T>
class SmartAIPlayer : public bgf::Player<T> {
T opp_symbol;
int max_depth;

int minimax(bgf::Board<T>& b, int depth, bool is_max, int alpha, int beta) const {
  bgf::Player<T> me(this->name, this->symbol, bgf::PlayerType::AI);
  bgf::Player<T> opp("Opp", opp_symbol, bgf::PlayerType::HUMAN);

  if (b.is_win(me) || b.is_lose(opp)) return 100 - depth;
  if (b.is_win(opp)||b.is_lose(me)) return depth-100;
  if (b.is_draw(me)||depth >= max_depth) return 0;

  T turn_sym=is_max ? this->symbol : opp_symbol;
  vector<bgf::Move<T>> moves=b.get_valid_moves(turn_sym);
  if (moves.empty()) return 0;

  if (is_max) {
    int best = -1000;
    for (const auto& m : moves) {
      auto copy = b.clone();
      if (!copy || !copy->update_board(m)) continue;
      int val=minimax(*copy, depth + 1, false, alpha, beta);
      best=max(best, val);
      alpha = max(alpha, best);
      if (beta <= alpha) break;
    }
    return best;
  } else {
    int best=1000;
    for (const auto& m : moves) {
      auto copy=b.clone();
      if (!copy || !copy->update_board(m)) continue;
      int val=minimax(*copy, depth + 1, true, alpha, beta);
      best = min(best, val);
      beta = min(beta, best);
      if (beta <= alpha) break;
    }
    return best;
  }
}

public:
SmartAIPlayer(string name, T symbol, T opponent_symbol, int depth = 4)
  : bgf::Player<T>(name, symbol, bgf::PlayerType::AI),
    opp_symbol(opponent_symbol), max_depth(depth) {}

optional<bgf::Move<T>> choose_move() override {
  const bgf::Board<T>* b=this->get_board_ptr();
  if (!b) return nullopt;
  auto sim=b->clone();
  if (!sim) return nullopt;

  vector<bgf::Move<T>> moves=sim->get_valid_moves(this->symbol);
  if (moves.empty()) return nullopt;

  int best_score=-1000;
  optional<bgf::Move<T>> best_move = moves[0];

  for (const auto& m : moves) {
    auto copy=sim->clone();
    if (!copy||!copy->update_board(m)) continue;
    int score = minimax(*copy, 1, false, -1000, 1000);
    if (score > best_score) {
      best_score=score;
      best_move = m;
    }
  }
  return best_move;
}
};

