#include "Ending.h"
#include "Result.h"

Ending::Ending(int score, bool isPlayerWin) :Base(eType_Scene)
{
	m_score = score;
	m_isPlayerWin = isPlayerWin;

	//演出時間を初期化
	m_endingTimer = 0.0f;
}

void Ending::Update()
{
	//演出時間を加算
	m_endingTimer += 1.0f / DEFAULT_FPS;

	// 5秒経過したらリザルトへ
	if (m_endingTimer >= 2.0f)
	{
		Base::KillAll();
		new Result(m_score, m_isPlayerWin);
		return;
	}
}

void Ending::Draw()
{
    FONT_T()->SetFontSize(70);

    if (m_isPlayerWin)
    {
        // 桃太郎の勝利演出
        FONT_T()->Draw(
            600, 400,
            1.0f, 0.85f, 0.2f,
            "MOMOTARO ATTACK!"
        );
    }
    else
    {
        // 鬼の勝利演出
        FONT_T()->Draw(
            650, 400,
            1.0f, 0.2f, 0.2f,
            "ONI ATTACK!"
        );
    }

    FONT_T()->SetFontSize(24);
}