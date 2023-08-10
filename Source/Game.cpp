#include "Game.h"


namespace GameDev2D
{
	Game::Game()
	{
		//Load my sprite atlas
        LoadTexture("ConnectFour");

		//Set up my BG sprite
		m_BG = new SpriteAtlas("ConnectFour");
        m_BG->UseFrame("Board");
        m_BG->SetAnchor(0.5f, 0.5f);

		//Set up my font
		fontName = "SF_Wonder_Comic_180"; //Easily change the font
		LoadTexture(fontName);

		//Set up my label pointer
		m_Label = new SpriteFont(fontName);
		m_Label->SetAnchor(0.5f, 0.5f);
		m_Label->SetPosition(GetScreenWidth() * 0.5f, GetScreenHeight() *0.5f);

		//Make my arrow
        m_Arrow = new Arrow();
       // m_ContinuosCount = 0;
        m_GameWon = false;

		emptyToken = nullptr;

		//Initialize my array to 0
        for (int i = 0; i < ENUM_NUMBER; i++)
        {
            m_Counts[i] = 0;
        }
	}

    Game::~Game()
    {
		//Safe delete my pointers
        SafeDelete(m_BG);
        SafeDelete(m_Arrow);
		SafeDelete(m_Label);
		SafeDelete(emptyToken); //Don't need to delete but here it is anyway
        for (int i = 0; i < m_Tokens.size(); i++)
        {
            SafeDelete(m_Tokens.at(i));
        }
        m_Tokens.clear(); //Clear my vector

		//Unload resources
        UnloadTexture("ConnectFour");
		UnloadTexture(fontName);
	}

	void Game::Update(double delta)
	{

		//Update my active token
       /* if (m_Tokens.size() != 0 )
        { 
            if (!m_Tokens.at(m_Tokens.size() - 1)->GetIsPlaced())
                m_Tokens.at(m_Tokens.size()-1)->Update(delta);

        }*/

		for (int i = 0; i < m_Tokens.size(); i++)
		{
			m_Tokens.at(i)->Update(delta);
		}

	}

	void Game::Draw()
	{

		//Draw my tokens behind the board
        for (int i = 0; i < m_Tokens.size(); i++)
        {
            m_Tokens.at(i)->Draw();
        }

		//Loop through and draw my board everywhere
        for (int i = 0; i < SPACES_ON_BOARD; i++)
        {
            m_BG->SetPositionX((i % COLUMNS * BOARD_SIZE) + HALF_BOARD_SIZE);
            m_BG->SetPositionY((i / COLUMNS * BOARD_SIZE) + HALF_BOARD_SIZE);
            m_BG->Draw();
        }

		//If the game has been won draw my label
        if (m_GameWon)
        {
			m_Label->Draw();
        }

		//Draw my arrow on top
        m_Arrow->Draw();
    }

	void Game::HandleLeftMouseClick(float aMouseX, float aMouseY)
	{

    }

	void Game::HandleRightMouseClick(float aMouseX, float aMouseY)
	{

	}

	void Game::HandleMouseMove(float aMouseX, float aMouseY, float aPreviousX, float aPreviousY)
	{
		
	}

	void Game::HandleKeyPress(Keyboard::Key aKey)
	{
        if (aKey == Keyboard::Spacebar && !m_GameWon)
        {
            //Reset my counts array to 0
            for (int i = 0; i < ENUM_NUMBER; i++)
            {
                m_Counts[i] = 0;
            }
            //if (ActiveTokenCheck())
            {
                int lowest = GetLowestToken();
                if (lowest != ROWS) 
                {
                    Token* temp = new Token(m_Arrow->GetColumn(), m_Arrow->GetColour(), lowest); //Creates a token and passes it into the vector
                    //Token* empty = nullptr; //Creates a nullptr... IS THIS BAD AND WRONG??
                    m_Tokens.push_back(temp);
                    m_Arrow->ChangeColour();
                    CheckWin(m_Tokens.at(m_Tokens.size() - 1), emptyToken);
					//SafeDelete(empty); //Delete it to be safe I guess
                }
            }
        }

		// call the function to Reset the game state
        if (aKey == Keyboard::R)
        {
            m_GameWon = false;
            for (int i = 0; i < ENUM_NUMBER; i++)
            {
                m_Counts[i] = 0;
            }
            ResetBoard();
        }
		if (!m_GameWon)
		{
			if (aKey == Keyboard::Left)
			{
				m_Arrow->MoveLeft();
			}
			else if (aKey == Keyboard::Right)
			{
				m_Arrow->MoveRight();
			}
		}
	}

	void Game::HandleKeyReleased(Keyboard::Key key)
	{

	}

    int Game::GetLowestToken()
    {
        int count = 0;
		//Loops through the tokens and increments if the token is in the same column
        for (int i = 0; i < m_Tokens.size(); i++)
        {
            if (m_Tokens.at(i)->GetPosX() == m_Arrow->GetColumn())
            {
                count++;
            }
        }
        return count;
    }


    void Game::ResetBoard()
    {
        if (!m_Arrow->GetColour()) //Resets the arrow to green if it isn't
             m_Arrow->ChangeColour();
        for (int i = 0; i < m_Tokens.size(); i++)
        {
            SafeDelete(m_Tokens.at(i));
        }
        m_Tokens.clear();
    }


	//This funciton checks all the directions that another token could be in and if it finds one in that position
	//it will recall the function with new parameters. Everytime incrementing the specific value in the direction
	//There is a lot of logic here that will take a while to comment through
	//m_Counts is an array because I have my Directional enum a number in the array so it increments the specific direction value to get to 3, the winning value
	//I pass in so many parameters so it doesn't count the previous pointer
    void Game::CheckWin(Token*& reference, Token* &previous, Directional direct, int currentCount)
    {
        //Log::Message("Token In: %i, ContinuosCount %i, Direction %i, Current count %i", reference->GetIsGreen(), m_ContinuosCount, direct, currentCount);

        /*for (int i = 0; i < ENUM_NUMBER; i++)
        {
            Log::Message("%i: %i,",i, m_Counts[i]); //Useful for debugging
        }*/

        //int count = 0;
        for (int i = 0; i < m_Tokens.size(); i++)
        {
            if (m_Tokens.at(i)->GetIsGreen() == reference->GetIsGreen() )
            {
				//Checks for a token at the right and calls the CheckWin funciton with the horizontal parameter
                if (m_Tokens.at(i)->GetPosX() == reference->GetPosX() + 1 && m_Tokens.at(i)->GetPosY() == reference->GetPosY() && (direct == All || direct == Horizontal) && m_Tokens.at(i) != previous)
                {
                    //Log::Message("Token right");
                   // m_ContinuosCount++;
                    currentCount++;
                    m_Counts[Horizontal]++;
                    CheckWin(m_Tokens.at(i), reference, Horizontal, currentCount);
                }
				//Checks for the same token to the left 
                if (m_Tokens.at(i)->GetPosX() == reference->GetPosX() - 1 && m_Tokens.at(i)->GetPosY() == reference->GetPosY() && (direct == All || direct == Horizontal) && m_Tokens.at(i) != previous)
                {
                    //Log::Message("Token left");
                    //m_ContinuosCount++;
                    currentCount++;
                    m_Counts[Horizontal]++;
                    CheckWin(m_Tokens.at(i), reference, Horizontal, currentCount);
                }

                if (m_Tokens.at(i)->GetPosX() == reference->GetPosX() && m_Tokens.at(i)->GetPosY() == reference->GetPosY() + 1 && (direct == All || direct == Verticle) && m_Tokens.at(i) != previous)
                {
                    //Log::Message("Token Up");
                   // m_ContinuosCount++;
                    currentCount++;
                    m_Counts[Verticle]++;
                    CheckWin(m_Tokens.at(i), reference, Verticle, currentCount);
                }
                if (m_Tokens.at(i)->GetPosX() == reference->GetPosX() && m_Tokens.at(i)->GetPosY() == reference->GetPosY() - 1 && (direct == All || direct == Verticle) && m_Tokens.at(i) != previous)
                {
                    //Log::Message("Token down");
                    //m_ContinuosCount++;
                    currentCount++;
                    m_Counts[Verticle]++;
                    CheckWin(m_Tokens.at(i), reference, Verticle, currentCount);
                }
                if (m_Tokens.at(i)->GetPosX() == reference->GetPosX() + 1 && m_Tokens.at(i)->GetPosY() == reference->GetPosY()+1 && (direct == All || direct == RightDiag) && m_Tokens.at(i) != previous)
                {
                    //Log::Message("Token top right");
                   // m_ContinuosCount++;
                    currentCount++;
                    m_Counts[RightDiag]++;
                    CheckWin(m_Tokens.at(i), reference, RightDiag, currentCount);
                }
                if (m_Tokens.at(i)->GetPosX() == reference->GetPosX() + 1 && m_Tokens.at(i)->GetPosY() == reference->GetPosY()-1 && (direct == All || direct == LeftDiag) && m_Tokens.at(i) != previous)
                {
                    //Log::Message("Token bottom right");
                    //m_ContinuosCount++;
                    currentCount++;
                    m_Counts[LeftDiag]++;
                    CheckWin(m_Tokens.at(i), reference, LeftDiag, currentCount);
                }

                if (m_Tokens.at(i)->GetPosX() == reference->GetPosX() - 1 && m_Tokens.at(i)->GetPosY() == reference->GetPosY() + 1 && (direct == All || direct == LeftDiag) && m_Tokens.at(i) != previous)
                {
                    //Log::Message("Token top left");
                   // m_ContinuosCount++;
                    currentCount++;
                    m_Counts[LeftDiag]++;
                    CheckWin(m_Tokens.at(i), reference, LeftDiag, currentCount);
                }
                if (m_Tokens.at(i)->GetPosX() == reference->GetPosX() - 1 && m_Tokens.at(i)->GetPosY() == reference->GetPosY() - 1 && (direct == All || direct == RightDiag) && m_Tokens.at(i) != previous)
                {
                   // Log::Message("Token bottom left");
                   // m_ContinuosCount++;
                    currentCount++;
                    m_Counts[RightDiag]++;
                    CheckWin(m_Tokens.at(i), reference, RightDiag, currentCount);
                }
           }
        }

        for (int i = 0; i < ENUM_NUMBER; i++)
        {
            if (m_Counts[i] >= WINNING_VALUE && direct == -1) //3 is the winning number because I start at 0, Direct is -1 because I only want 1 winner instead of 4, I am unsure why this happens as it does
            {
				if (reference->GetIsGreen())
				{
					m_Label->SetColor(Color::GreenColor());
					m_Label->SetText("Green Wins");
				}
				else
				{
					m_Label->SetColor(Color::RedColor());
					m_Label->SetText("Red Wins");
				}
				m_Arrow->ChangeColour(); //Keeps the arrow the colour of the winner
				m_GameWon = true;
                //Log::Message("Winner: %i Direction: %i", reference->GetIsGreen(), direct);
                break;
            }
        }

    }

    bool Game::ActiveTokenCheck()
    {
        if (m_Tokens.size() == 0)
            return true;

        if (m_Tokens.at(m_Tokens.size() - 1)->GetIsPlaced())
            return true;

        return false;
    }

}