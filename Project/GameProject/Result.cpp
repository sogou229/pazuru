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
    // すでに画面遷移を開始していたら何もしない
    if (m_isChangingScene)
        return;

    CVector2D mouse = CInput::GetMousePoint();

    if (PUSH(CInput::eMouseL))
    {
        // プレイヤー勝利：タイトル画面へ
        if (m_isPlayerWin)
        {
            m_isChangingScene = true;
            Base::KillAll();
            new Title();
        }
        else
        {
            // はい
            if (mouse.x >= 620 &&
                mouse.x <= 800 &&
                mouse.y >= 650 &&
                mouse.y <= 750)
            {
                m_isChangingScene = true;
                Base::KillAll();
                new Game();
            }

            // いいえ
            else if (mouse.x >= 850 &&
                mouse.x <= 1030 &&
                mouse.y >= 650 &&
                mouse.y <= 750)
            {
                m_isChangingScene = true;
                Base::KillAll();
                new Title();
            }

            // 難易度選択
            else if (mouse.x >= 1080 &&
                mouse.x <= 1380 &&
                mouse.y >= 650 &&
                mouse.y <= 750)
            {
                m_isChangingScene = true;
                Base::KillAll();
                new DifficultySelect();
            }
        }
    }
}

void Result::Draw()
{
    // 文字の影を描くための関数
    // 黒い文字を少し右下にずらして描画する

    if (m_isPlayerWin)
    {
        // GAME CLEAR（黄色・大きめ）
        FONT_T()->SetFontSize(80);
        FONT_T()->Draw(804, 404, 0, 0, 0, "GAME CLEAR!");
        FONT_T()->Draw(800, 400, 1.0f, 0.85f, 0.2f, "GAME CLEAR!");

        // SCORE
        FONT_T()->SetFontSize(50);
        FONT_T()->Draw(804, 504, 0, 0, 0, "SCORE:%d", m_score);
        FONT_T()->Draw(800, 500, 0.0f, 0.0f, 0.0f, "SCORE:%d", m_score);

        // タイトルへ
        FONT_T()->SetFontSize(35);
        FONT_T()->Draw(804, 654, 0, 0, 0, "CLICK TO TITLE");
        FONT_T()->Draw(800, 650, 0.7f, 0.9f, 1.0f, "CLICK TO TITLE");
    }
    else
    {
        // GAME OVER（赤色・大きめ）
        FONT_T()->SetFontSize(80);
        FONT_T()->Draw(804, 354, 0, 0, 0, "GAME OVER");
        FONT_T()->Draw(800, 350, 1.0f, 0.2f, 0.2f, "GAME OVER");

        // SCORE
        FONT_T()->SetFontSize(50);
        FONT_T()->Draw(804, 454, 0, 0, 0, "SCORE:%d", m_score);
        FONT_T()->Draw(800, 450, 0.0f, 0.0f, 0.0f, "SCORE:%d", m_score);

        // メッセージ
        FONT_T()->SetFontSize(42);
        FONT_T()->Draw(704, 554, 0, 0, 0, "もう一度遊びますか？");
        FONT_T()->Draw(700, 550, 0.0f, 0.0f, 0.0f, "もう一度遊びますか？");

        // 選択肢
        FONT_T()->SetFontSize(36);

        FONT_T()->Draw(654, 684, 0, 0, 0, "はい");
        FONT_T()->Draw(650, 680, 0.3f, 1.0f, 0.4f, "はい");

        FONT_T()->Draw(884, 684, 0, 0, 0, "いいえ");
        FONT_T()->Draw(880, 680, 0.0f, 0.0f, 0.0f, "いいえ");

        FONT_T()->Draw(1104, 684, 0, 0, 0, "難易度選択");
        FONT_T()->Draw(1100, 680, 0.3f, 0.7f, 1.0f, "難易度選択");
    }

    // フォントサイズを元に戻す
    FONT_T()->SetFontSize(24);
}