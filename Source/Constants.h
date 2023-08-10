#pragma once

const double TOKEN_SPEED = 0.08; //A consistent speed for the timer to move the token at

const int ARROW_START = 3; //The starting position of the arrow

const int WINNING_VALUE = 3; //My number starts at 0 and increments. if it gets to 3 then we have 4 in a row

const int ENUM_NUMBER = 4; // A const for my win condition array

const int SPACES_ON_BOARD = 42; //the number of spaces on the board

const int BOARD_SIZE = 128; //The size of one of the piecces
const int HALF_BOARD_SIZE = 64; //Half size of one of the pieces

const int ROWS = 6; //The number of rows
const int COLUMNS = 7; //The number of columns

const float POSITIONS[COLUMNS] = { 64, 192, 320, 448, 576, 704, 832 }; //An array of positions. I use both X and Y in the same array since they use the same variables
																	   //Probably bad practicce but I will never access the final index for the y positions