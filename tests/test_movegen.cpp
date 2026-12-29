#include <algorithm>
#include <string>
#include <string_view>
#include <vector>

#include "check.hpp"
#include "chess/core/fen.hpp"
#include "chess/movegen/make_move.hpp"
#include "chess/movegen/movegen.hpp"

namespace {

using namespace chess;

Position load(std::string_view fen) {
    const auto result = parse_fen(fen);
    CHECK(result.position.has_value());
    return result.position.value();
}

std::vector<std::string> legal(std::string_view fen) {
    std::vector<std::string> moves;
    for (const Move move : generate_legal_moves(load(fen))) {
        moves.push_back(to_uci(move));
    }
    std::sort(moves.begin(), moves.end());
    return moves;
}

bool has(const std::vector<std::string>& moves, std::string_view move) {
    return std::find(moves.begin(), moves.end(), move) != moves.end();
}

int count_from(const std::vector<std::string>& moves, std::string_view square) {
    return static_cast<int>(std::count_if(
        moves.begin(), moves.end(), [&](const auto& move) { return move.starts_with(square); }));
}

void test_castling() {
    auto moves = legal("r3k2r/8/8/8/8/8/8/R3K2R w KQkq - 0 1");
    CHECK(has(moves, "e1g1") && has(moves, "e1c1"));
    moves = legal("r3k2r/8/8/8/8/8/8/R3K2R b KQkq - 0 1");
    CHECK(has(moves, "e8g8") && has(moves, "e8c8"));

    moves = legal("4k3/8/8/8/8/5r2/8/R3K2R w KQ - 0 1");  // f1 attacked
    CHECK(!has(moves, "e1g1") && has(moves, "e1c1"));
    moves = legal("4k3/8/8/8/8/6r1/8/R3K2R w KQ - 0 1");  // g1 attacked
    CHECK(!has(moves, "e1g1") && has(moves, "e1c1"));
    moves = legal("4k3/8/8/8/8/4r3/8/R3K2R w KQ - 0 1");  // in check
    CHECK(!has(moves, "e1g1") && !has(moves, "e1c1"));
    moves = legal("4k3/8/8/8/8/1r6/8/R3K2R w KQ - 0 1");  // only b1 attacked: allowed
    CHECK(has(moves, "e1g1") && has(moves, "e1c1"));
    moves = legal("4k3/8/8/8/8/8/8/RN2K2R w KQ - 0 1");  // b1 occupied
    CHECK(has(moves, "e1g1") && !has(moves, "e1c1"));
    moves = legal("r3k2r/8/8/8/8/8/8/R3K2R w - - 0 1");  // no rights
    CHECK(!has(moves, "e1g1") && !has(moves, "e1c1"));
}

void test_en_passant() {
    CHECK(has(legal("4k3/8/8/3pP3/8/8/8/4K3 w - d6 0 2"), "e5d6"));
    CHECK(!has(legal("4k3/8/8/3pP3/8/8/8/4K3 w - - 0 2"), "e5d6"));
    // Taking en passant would remove both pawns from the rank and expose the king.
    CHECK(!has(legal("8/8/8/K2pP2r/8/8/8/4k3 w - d6 0 1"), "e5d6"));
    // En passant is the only way to capture the pawn that gives check.
    CHECK(has(legal("8/8/8/2k5/3Pp3/8/8/4K3 b - d3 0 1"), "e4d3"));
}

void test_promotions() {
    const auto moves = legal("3rk3/2P5/8/8/8/8/8/4K3 w - - 0 1");
    CHECK(count_from(moves, "c7") == 8);
    for (const auto* move : {"c7c8q", "c7c8r", "c7c8b", "c7c8n", "c7d8q", "c7d8n"}) {
        CHECK(has(moves, move));
    }
}

void test_king_safety() {
    CHECK(count_from(legal("4k3/4r3/8/8/8/8/4B3/4K3 w - - 0 1"), "e2") == 0);  // pinned
    CHECK(count_from(legal("4k3/4r3/8/8/8/8/4R3/4K3 w - - 0 1"), "e2") == 5);  // along the pin

    const auto double_check = legal("4r1k1/8/8/8/8/3n4/8/R3K3 w - - 0 1");
    CHECK((double_check == std::vector<std::string>{"e1d1", "e1d2", "e1f1"}));
}

void test_game_state() {
    CHECK(game_state(starting_position()) == GameState::Ongoing);
    CHECK(game_state(load("rnb1kbnr/pppp1ppp/8/4p3/6Pq/5P2/PPPPP2P/RNBQKBNR w KQkq - 1 3")) ==
          GameState::Checkmate);
    CHECK(game_state(load("R5k1/5ppp/8/8/8/8/8/4K3 b - - 0 1")) == GameState::Checkmate);
    CHECK(game_state(load("7k/5Q2/6K1/8/8/8/8/8 b - - 0 1")) == GameState::Stalemate);
}

void test_uci_moves() {
    const auto start = starting_position();
    CHECK(legal("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq - 0 1").size() == 20);
    CHECK((parse_uci_move(start, "e2e4") == Move{12, 28, MoveFlag::DoublePush}));
    CHECK(!parse_uci_move(start, "e2e5"));
    CHECK(!parse_uci_move(start, ""));
}

// Every move in the tree must undo exactly, and every position reached must be one that
// survives a FEN round trip (which also rejects a king left in check).
void walk(Position& position, int depth) {
    if (depth == 0) {
        return;
    }
    for (const Move move : generate_legal_moves(position)) {
        const Position before = position;
        const auto undo = make_move(position, move);
        CHECK(load(to_fen(position)) == position);
        walk(position, depth - 1);
        unmake_move(position, move, undo);
        CHECK(position == before);
    }
}

}  // namespace

int main() {
    test_castling();
    test_en_passant();
    test_promotions();
    test_king_safety();
    test_game_state();
    test_uci_moves();

    for (const auto* fen : {
             "r3k2r/p1ppqpb1/bn2pnp1/3PN3/1p2P3/2N2Q1p/PPPBBPPP/R3K2R w KQkq - 0 1",
             "8/2p5/3p4/KP5r/1R3p1k/8/4P1P1/8 w - - 0 1",
             "r3k2r/Pppp1ppp/1b3nbN/nP6/BBP1P3/q4N2/Pp1P2PP/R2Q1RK1 w kq - 0 1",
         }) {
        Position position = load(fen);
        walk(position, 3);
    }
}
