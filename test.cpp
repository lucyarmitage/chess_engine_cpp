#include"ChessGame.h"
#include<iostream>

using namespace std;

int main() {

    ChessGame game;

	game.loadState("rnbqkbnr/pppppppp/8/8/8/8/PPPPPPPP/RNBQKBNR w KQkq");
	cout << '\n';

	game.submitMove("D7", "D7");
    cout << "Expected: Invalid move: same destination square as source square.\n\n";

    game.submitMove("I1", "D7");
    cout << "Expected: Invalid move: square out of bounds.\n\n";

    game.submitMove("B1", "D2");
    cout << "Expected: Cannot move to a square occupied by your own piece!\n\n";

    game.submitMove("A2", "B3");
    cout << "Expected: White's Pawn cannot move to B3!\n\n";

    game.submitMove("A2", "A4");
    cout << "Expected: White's Pawn moves from A2 to A4\n\n";

    game.submitMove("H7", "H5");
    cout << "Expected: Black's Pawn moves from H7 to H5\n\n";

    game.submitMove("A4", "A6");
    cout << "Expected: White's Pawn cannot move to A6!\n\n";

    game.submitMove("A1", "B3");
    cout << "Expected: White's Rook cannot move to B3!\n\n";

    game.submitMove("G1", "E3");
    cout << "Expected: White's Knight cannot move to E3!\n\n";

    game.loadState("8/8/8/8/8/B7/8/8 w - -");
    game.submitMove("A3", "A4");
    cout << "Expected: White's Bishop cannot move to A4!\n\n";

    game.loadState("8/8/8/8/8/8/8/3Q4 w - -");
    game.submitMove("D1", "E5");
    cout << "Expected: White's Queen cannot move to E5!\n\n";

    game.loadState("8/8/8/8/8/8/8/3K4 w - -");
    game.submitMove("D1", "F1");
    cout << "Expected: White's King cannot move to F1!\n\n";

    game.loadState("rnbqkbnr/pp1ppppp/2p5/7Q/4P3/8/PPPP1PPP/RNB1KBNR b KQkq");
    game.submitMove("F7", "F6");
    cout << "Expected: Black cannot put own king in check!\n\n";

    game.loadState("6k1/6pp/8/8/8/5Q2/5PPP/6K1 w -");
    game.submitMove("F3", "F8");
    cout << "Expected: Black is in check\n\n";

    game.loadState("4k3/1R6/8/8/8/8/8/R3K3 w -");
    game.submitMove("A1", "A8");
    cout << "Expected: Black is in checkmate\n\n";

    game.loadState("3Q4/8/R7/4k3/7R/8/8/2K5 w -");
    game.submitMove("D8", "D7");
    cout << "Expected: Stalemate\n\n";

    game.loadState("r3k2r/pppppppp/8/8/8/8/PPPPPPPP/R3K2R w KQkq");
    game.submitMove("E1", "C1");
    cout << "Expected: White's King moves from E1 to C1\n\n";

    return 0;
}
