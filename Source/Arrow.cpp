#include "Arrow.h"

namespace GameDev2D
{
    Arrow::Arrow()
    {
        m_IsGreen = true; //Starts green
        m_Column = ARROW_START; //sets starting position

        m_Sprite = new SpriteAtlas("ConnectFour");
        m_Sprite->UseFrame("GreenArrow");
        m_Sprite->SetAnchor(0.5f, 1.0f);
        m_Sprite->SetPositionX(POSITIONS[m_Column]);
        m_Sprite->SetPositionY(GetScreenHeight());
    }

    Arrow::~Arrow()
    {
        SafeDelete(m_Sprite);
    }

    void Arrow::Draw()
    {
        m_Sprite->Draw();
    }

    void Arrow::ChangeColour()
    {
        m_IsGreen = !m_IsGreen;

        if (m_IsGreen)
            m_Sprite->UseFrame("GreenArrow");
        else
            m_Sprite->UseFrame("RedArrow");
    }

    bool Arrow::GetColour()
    {
        return m_IsGreen;
    }

    int Arrow::GetColumn()
    {
        return m_Column;
    }

    void Arrow::MoveLeft()
    {
        if (m_Column > 0)
            m_Column--;
        else
            m_Column = COLUMNS - 1;

        m_Sprite->SetPositionX(POSITIONS[m_Column]);

    }

    void Arrow::MoveRight()
    {
        if (m_Column < COLUMNS - 1)
            m_Column++;
        else
            m_Column = 0;

        m_Sprite->SetPositionX(POSITIONS[m_Column]);

    }

}