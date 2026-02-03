chess: ChessMain.o ChessGame.o Pieces.o
	g++ ChessMain.o ChessGame.o Pieces.o -o chess 

test: test.o ChessGame.o Pieces.o
	g++ test.o ChessGame.o Pieces.o -o test

ChessMain.o: ChessMain.cpp ChessGame.h Pieces.h
	g++ -c ChessMain.cpp

test.o: test.cpp ChessGame.h Pieces.h
	g++ -c test.cpp

ChessGame.o: ChessGame.cpp ChessGame.h Pieces.h
	g++ -c ChessGame.cpp

Pieces.o: Pieces.cpp Pieces.h ChessGame.h
	g++ -c Pieces.cpp

clean:
	rm *.o chess test
