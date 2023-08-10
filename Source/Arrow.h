#pragma once

#include "Constants.h"
#include <GameDev2D.h>

namespace GameDev2D
{
    class Arrow
    {
    public:
        Arrow();
        ~Arrow();

        void Draw();

        void ChangeColour();
        bool GetColour(); //Returns is Green, true is green flase is red
        int GetColumn();

        void MoveLeft();
        void MoveRight();

    private:
        SpriteAtlas* m_Sprite;
        int m_Column;
        bool m_IsGreen;
    };
}