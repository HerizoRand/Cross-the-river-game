#include <iostream>
#include <string>
using namespace std;

void printBoard(char board[2][3]);
bool isBoatEmpty(char );
string crossRiver(string& );
void readItemFromShore(string , char board[2][3]);
void loadItem(char board[2][3], string , int , char& );
void unloadItem(char board[2][3], string , int , char& );
bool isWinning(char board[2][3]);
bool isLoosing(char board[2][3], string);
bool isItemExist(char);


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


	char board[2][3] = { {' ' , ' ', ' '},
						 {'W', 'G', 'C'} };
	char boat = ' ';
	string shore = "near";
	int col = 1; 

	while (true) {
		printBoard(board);
		cout << "Your are in the " << shore << " shore" << endl;

		/*
		* User input
		*/
		cout << "Choose the item you want to grab : ";
		cin >> col;

		if (col == 3) {
			shore = crossRiver(shore);
		}
		else {
			loadItem(board, shore, col, boat);
			if (!isItemExist(boat)) continue;
			shore = crossRiver(shore);
			unloadItem(board, shore, col, boat);
		}


		if (isWinning(board)) {
			printBoard(board);
			cout << "you have win";
			break;
		}
		if (isLoosing(board, shore)) {
			printBoard(board);
			cout << "Game over";
			break;
		}
	}
}

bool isBoatEmpty(char boat) {
	if (boat == ' ') return true;
}
bool isItemExist(char boat) { return boat != ' ' ? true : false; };

string crossRiver(string &shore) {
	cout << "inside cross river " << shore << endl;
	if (shore == "near") return "far";
	return "near";
}

int getShoreRow(string shore) {
	return shore == "near" ? 1 : 0;
}
int getShoreRowOpposite(string shore) {
	return shore == "near" ? 0 : 1;
}
void loadItem(char board[2][3], string shore, int col, char &boat) {
	// take one item from the shore into the boat 
	boat = board[getShoreRow(shore)][col];
	board[getShoreRow(shore)][col] = ' ';
}

void unloadItem(char board[2][3], string shore, int col, char &boat) {
	// take the item from the boat into the shore 
	board[getShoreRow(shore)][col] = boat;
	boat = ' ';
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

void printBoard(char board[2][3]) {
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

bool isWinning(char board[2][3]) {
	/*
	* Winning condition 
	*	all items need to be in far shore
	*/
	char winningState[3] = {'W', 'G', 'C'};

	for (int i = 0; i < 3; i++) {
		if (board[0][i] != winningState[i]) return false;
	}
	return true;
}
bool isLoosing(char board[2][3], string shore) {
	/*
	* Loosing condition
	*	The fox cannot be left with the goose
	*	The goose cannot be left with the corn
	*/
	char loosingState[2][3] = { {'W','G', ' '}, {' ','G', 'C'}};

	for (int i = 0; i < 2; i++) {
		bool match = true;
		for (int j = 0; j < 3; j++) {
			if (board[getShoreRowOpposite(shore)][j] != loosingState[i][j]) {
				match = false;
				break;
			}
		}
		if (match) return true;
	}
	
	return false;
}