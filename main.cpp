#include <iostream>
#include <string>
using namespace std;

void printboard(char board[2][3]);
bool isBoatEmpty(char );
string crossRiver(string );
void readItemFromShore(string , char board[2][3]);
void loadItem(char board[2][3], int , int , char& );
void unloadItem(char board[2][3], int , int , char );

int main() {
	/* 
	*   |   |  
	*  - - - - - 
	* - - - - -
	*  - - - - -
	* x | y | z
	*/
	/*
	* Constraints key
	*	The farmer can only take one item at a time in the boat
	*	The fox and goose cannot be left on the same shore
	*	The goose and corn cannot be left alone on the same shore
	*/
	/*
	* Actions
	*	Row the boat from one shore to the other ( can access in row i turn afer turn)
	*	If the boat is empty, load an item from the shore
	*	If the boat is not empty , unload  the item to the shore
	*/


	char board[2][3] = { {' ' , ' ', ' '},{'W', 'C', 'C'} };
	char boat = ' ';
	string shore = "near";
	int row, col; 


	printboard(board);
		
	cin >> col;
	loadItem(board, 1, col, boat);
	printboard(board);
	unloadItem(board, 0, col, boat);
	printboard(board);
}

bool isBoatEmpty(char boat) {
	if (boat == ' ') return true;
}
string crossRiver(string shore) {
	return shore == "near" ? "far" : "near";
}
int shoreRow(string shore) {
	return shore == "near" ? 1 : 0;
}

void readItemFromShore(string shore, char board[2][3]) {
	if (shore == "near") {
		cout << "Les item sur near sont ";
		for (int i = 0; i < 3; i++) {
			cout << " " << board[1][i] << " ";
		}
	}
	else {
		cout << "Les item sur far sont ";
		for (int i = 0; i < 3; i++) {
			cout << " " << board[0][i] << " ";
		}
	}
}

void loadItem(char board[2][3], int row, int column, char &boat) {
	// take one item from the shore into the boat 
	boat = board[row][column];
	board[row][column] = ' ';
}
void unloadItem(char board[2][3], int row, int column, char boat) {
	// take the item from the boat into the shore 
	board[row][column] = boat;
	boat = ' ';
}

void printboard(char board[2][3]) {
	for (int i = 0; i < 2; i++) {
		for (int j = 0; j < 3; j++) {
			cout << " " << board[i][j] << " ";
			if (j < 2) cout << "|";
		};
		cout << endl;
		if (i < 1) {
			cout << " - - - - - - " << endl;
			cout << "  - - - - - - " << endl;
			cout << " - - - - - - " << endl;
		}
	}
}