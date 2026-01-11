#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BOARD_SIZE 10
#define WATER 'W'
#define SHIP 'S'
#define HIT 'H'
#define MISS 'M'

// Prototipler
void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]);
void displayBoard(char board[BOARD_SIZE][BOARD_SIZE], int hideShips);
int placeShip(char board[BOARD_SIZE][BOARD_SIZE], int shipSize, int row, int col, char orientation);
void placeComputerShips(char board[BOARD_SIZE][BOARD_SIZE]);
void playerMove(char board[BOARD_SIZE][BOARD_SIZE]);
void computerMove(char board[BOARD_SIZE][BOARD_SIZE]);
int isGameOver(char board[BOARD_SIZE][BOARD_SIZE]);

int main() {
    char playerBoard[BOARD_SIZE][BOARD_SIZE];
    char computerBoard[BOARD_SIZE][BOARD_SIZE];

    srand(time(NULL));

    // Oyun tahtalarını başlat
    initializeBoard(playerBoard);
    initializeBoard(computerBoard);

    // Oyuncudan gemileri yerleştirmesini iste
    printf("Gemilerinizi yerleştirin:\n");
    displayBoard(playerBoard, 0);
    placeShip(playerBoard, 5, 0, 0, 'H'); // Örnek gemi yerleştirme
    displayBoard(playerBoard, 0);

    // Bilgisayar gemilerini yerleştir
    placeComputerShips(computerBoard);

    // Oyun döngüsü
    while (1) {
        printf("\nOyuncunun hamlesi:\n");
        playerMove(computerBoard);
        displayBoard(computerBoard, 1);

        if (isGameOver(computerBoard)) {
            printf("Tebrikler, kazandınız!\n");
            break;
        }

        printf("\nBilgisayarın hamlesi:\n");
        computerMove(playerBoard);
        displayBoard(playerBoard, 0);

        if (isGameOver(playerBoard)) {
            printf("Bilgisayar kazandı. Daha iyi şanslar!\n");
            break;
        }
    }

    return 0;
}

void initializeBoard(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            board[i][j] = WATER;
        }
    }
}

void displayBoard(char board[BOARD_SIZE][BOARD_SIZE], int hideShips) {
    printf("  ");
    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
    }
    printf("\n");

    for (int i = 0; i < BOARD_SIZE; i++) {
        printf("%d ", i + 1);
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (hideShips && board[i][j] == SHIP) {
                printf("%c ", WATER);
            } else {
                printf("%c ", board[i][j]);
            }
        }
        printf("\n");
    }
}

int placeShip(char board[BOARD_SIZE][BOARD_SIZE], int shipSize, int row, int col, char orientation) {
    if (orientation == 'H') {
        if (col + shipSize > BOARD_SIZE) return 0;
        for (int i = 0; i < shipSize; i++) {
            if (board[row][col + i] != WATER) return 0;
        }
        for (int i = 0; i < shipSize; i++) {
            board[row][col + i] = SHIP;
        }
    } else if (orientation == 'V') {
        if (row + shipSize > BOARD_SIZE) return 0;
        for (int i = 0; i < shipSize; i++) {
            if (board[row + i][col] != WATER) return 0;
        }
        for (int i = 0; i < shipSize; i++) {
            board[row + i][col] = SHIP;
        }
    }
    return 1;
}

void placeComputerShips(char board[BOARD_SIZE][BOARD_SIZE]) {
    int shipSizes[] = {5, 4, 3, 3, 2};
    for (int i = 0; i < 5; i++) {
        int placed = 0;
        while (!placed) {
            int row = rand() % BOARD_SIZE;
            int col = rand() % BOARD_SIZE;
            char orientation = rand() % 2 == 0 ? 'H' : 'V';
            placed = placeShip(board, shipSizes[i], row, col, orientation);
        }
    }
}

void playerMove(char board[BOARD_SIZE][BOARD_SIZE]) {
    int row, col;
    printf("Koordinat girin (satır ve sütun): ");
    scanf("%d %d", &row, &col);
    row--;
    col--;

    if (board[row][col] == SHIP) {
        board[row][col] = HIT;
        printf("Vurdunuz!\n");
    } else if (board[row][col] == WATER) {
        board[row][col] = MISS;
        printf("Iskalandı.\n");
    } else {
        printf("Bu koordinat zaten seçildi.\n");
    }
}

void computerMove(char board[BOARD_SIZE][BOARD_SIZE]) {
    int row, col;
    do {
        row = rand() % BOARD_SIZE;
        col = rand() % BOARD_SIZE;
    } while (board[row][col] == HIT || board[row][col] == MISS);

    if (board[row][col] == SHIP) {
        board[row][col] = HIT;
        printf("Bilgisayar vurdu!\n");
    } else {
        board[row][col] = MISS;
        printf("Bilgisayar ıskaladı.\n");
    }
}

int isGameOver(char board[BOARD_SIZE][BOARD_SIZE]) {
    for (int i = 0; i < BOARD_SIZE; i++) {
        for (int j = 0; j < BOARD_SIZE; j++) {
            if (board[i][j] == SHIP) return 0;
        }
    }
    return 1;
}

