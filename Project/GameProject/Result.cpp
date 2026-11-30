#include"Result.h"
#include"Title.h"
#include"Game.h"
#include"DifficultySelect.h"

Result::Result(int score, bool isPlayerWin) :Base(eType_Scene)
{
	m_score = score;
	m_isPlayerWin = isPlayerWin;
}

void Result::Update()
{
    CVector2D mouse = CInput::GetMousePoint();

    if (PUSH(CInput::eMouseL))
    {
        // プレイヤー勝利：タイトル画面へ
        if (m_isPlayerWin)
        {
            Base::KillAll();
            new Title();
        }
        else
        {
            // 鬼の勝利：はい
            if (mouse.x >= 620 &&
                mouse.x <= 800 &&
                mouse.y >= 650 &&
                mouse.y <= 750)
            {
                Base::KillAll();
                new Game();
            }

            // いいえ
            else if (mouse.x >= 850 &&
                mouse.x <= 1030 &&
                mouse.y >= 650 &&
                mouse.y <= 750)
            {
                Base::KillAll();
                new Title();
            }

            // 難易度選択
            else if (mouse.x >= 1080 &&
                mouse.x <= 1380 &&
                mouse.y >= 650 &&
                mouse.y <= 750)
            {
                Base::KillAll();
                new DifficultySelect();
            }
        }
    }
}

void Result::Draw()
{
    if (m_isPlayerWin)
    {
        FONT_T()->Draw(800, 400, 0, 0, 0, "GAME CLEAR!");

        FONT_T()->Draw(800, 500, 0, 0, 0,
            "SCORE:%d", m_score);

        FONT_T()->Draw(800, 650, 0, 0, 0,
            "CLICK TO TITLE");
    }
    else
    {
        FONT_T()->Draw(800, 350, 0, 0, 0, "GAME OVER");

        FONT_T()->Draw(800, 450, 0, 0, 0,
            "SCORE:%d", m_score);

        FONT_T()->Draw(700, 550, 0, 0, 0,
            "もう一度遊びますか？");

        // 選択肢
        FONT_T()->Draw(650, 680, 0, 0, 0, "はい");
        FONT_T()->Draw(880, 680, 0, 0, 0, "いいえ");
        FONT_T()->Draw(1100, 680, 0, 0, 0, "難易度選択");
    }
}