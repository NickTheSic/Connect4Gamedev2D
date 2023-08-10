#include "Token.h"

GameDev2D::Token::Token(int xPos, bool isGreen, int lowestY)
{
    m_IsGreen = isGreen;
    m_PosX = xPos;
    m_PosY = ROWS - 1;
    m_MinPosY = lowestY;
    m_IsPlaced = false;

    m_Sprite = new SpriteAtlas("ConnectFour");
    m_Sprite->SetAnchor(0.5f, 0.5f);
    if (m_IsGreen)
        m_Sprite->UseFrame("Green");
    else
        m_Sprite->UseFrame("Red");
    m_Sprite->SetPositionX(POSITIONS[m_PosX]);
    m_Sprite->SetPositionY(POSITIONS[m_PosY]);

    m_Timer = new Timer (TOKEN_SPEED);
    m_Timer->Start();
}

GameDev2D::Token::~Token()
{
    SafeDelete(m_Sprite);
    SafeDelete(m_Timer);
}

void GameDev2D::Token::Update(double delta)
{
    m_Timer->Update(delta);
    if (m_Timer->IsDone() && m_PosY > m_MinPosY)
    {
        m_PosY--;
        m_Timer->Restart();
    }

    m_Sprite->SetPositionY(POSITIONS[m_PosY]);

    if (m_PosY == m_MinPosY)
    {
        m_IsPlaced = true;
        //Log::Message("Token Placed %f", POSITIONS[m_PosY]);
        //CheckWin(this);
    }
}

void GameDev2D::Token::Draw()
{
    m_Sprite->Draw();
}

bool GameDev2D::Token::GetIsGreen()
{
    return m_IsGreen;
}

int GameDev2D::Token::GetPosY()
{
    return m_MinPosY; //I return this because this is the will be Y position
}

int GameDev2D::Token::GetPosX()
{
    return m_PosX;
}

bool GameDev2D::Token::GetIsPlaced()
{
    return m_IsPlaced;
}
