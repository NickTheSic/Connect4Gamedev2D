#pragma once

#include <GameDev2D.h>
#include "Constants.h"
#include "Arrow.h"
#include "Token.h"

namespace GameDev2D
{
	//Class definition
	class Game
	{
	public:
		Game();  //Constructor
		~Game(); //Destructor

		//Write game logic in the Update method
		void Update(double delta);

		//Render game objects in the Draw method
		void Draw();

		//Input methods
		void HandleLeftMouseClick(float mouseX, float mouseY);
		void HandleRightMouseClick(float mouseX, float mouseY);
		void HandleMouseMove(float mouseX, float mouseY, float previousX, float previousY);
		void HandleKeyPress(Keyboard::Key key);
		void HandleKeyReleased(Keyboard::Key key);

        
	private:
		//Member variables GO HERE 
        Arrow* m_Arrow; //the arrow object
        SpriteAtlas * m_BG; //the bg sprite

		std::string fontName; //the name of the font 
		SpriteFont* m_Label; //My game win label

        std::vector<Token*> m_Tokens; //a vector of token objects
        enum Directional //The directions that can be checked for a winner
        {
            All = -1,
            Horizontal ,
            Verticle  ,
            RightDiag  ,
            LeftDiag  ,
        };

        //int m_ContinuosCount;

		Token* emptyToken; //I needed an empty token pointer for a thing I do

        int m_Counts[ENUM_NUMBER]; //Counts the various angles to see if which player won

        bool m_GameWon; //A bool to check if the game has been won

        int GetLowestToken(); //Find the lowest Y position a token can fall to
        void CheckWin(Token* &reference, Token* &previous, Directional direct = All, int currentCount = 0); //  A stupid logic function that checks the winner by passing ina reference token
        void ResetBoard(); //Resets the board
        bool ActiveTokenCheck(); //Checks if there is an active token
	};
}
