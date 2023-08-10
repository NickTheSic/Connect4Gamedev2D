#pragma once

#include "Constants.h"
#include "Timer.h"
#include <GameDev2D.h>

namespace GameDev2D
{
    class Token
    {
    public:
        Token(int xPos, bool isGreen, int lowestY = 0);
        ~Token();

        void Update(double delta);
        void Draw();

        bool GetIsGreen();
        int GetPosY();
        int GetPosX();

        bool GetIsPlaced();

    private:
        SpriteAtlas * m_Sprite;
        bool m_IsGreen;
        bool m_IsPlaced;
        int m_PosX;
        int m_PosY;
        int m_MinPosY;
        Timer* m_Timer;
    };
}