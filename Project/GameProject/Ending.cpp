#include "Ending.h"
#include "Result.h"

Ending::Ending(int score, bool isPlayerWin) :Base(eType_Scene)
{
    m_score = score;
    m_isPlayerWin = isPlayerWin;

   
    m_endingTimer = 0.0f;
    m_isResultImg = false;

    if (m_isPlayerWin)
    {
        // 桃太郎勝利：鬼が倒れている画像
        m_resultImg.Load("Image/仮桃太郎勝利2.png");
    }
    else
    {
        // 鬼勝利：桃太郎が倒れている画像
        m_resultImg.Load("Image/仮鬼勝利2.png");
    }

    m_resultImg.SetCenter(960, 540);
    m_resultImg.SetSize(1920, 1080);
    m_resultImg.SetPos(CVector2D(960, 540));
}

void Ending::Update()
{
    // 左クリックしたらリザルトへ移行
    if (PUSH(CInput::eMouseL))
    {
        Base::KillAll();
        new Result(m_score, m_isPlayerWin);
    }
   
}

void Ending::Draw()
{
    m_resultImg.Draw();
}