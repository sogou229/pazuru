#include "Title.h"
#include "Game.h"
#include "DifficultySelect.h"

Title::Title():Base(eType_Scene)
{
	pushMouse = true;

	//画面切り替え直後の誤操作を防ぐ
	m_cnt = 5;
    
	m_img=COPY_RESOURCE("Title",CImage);

	m_img.SetSize(1920,1080);
	m_img.SetCenter(960, 540);
	m_img.SetPos(CVector2D(960, 540));

}
void Title::Update()
{
	//画面切り替え直後はクリックを受け付けない
	if (m_cnt > 0)
	{
		m_cnt--;
		return;
	}

	if (PUSH(CInput::eMouseL)) 
	{
		//タップ音
		SOUND("Tap")->Volume(30.0f);
		SOUND("Tap")->Play();

		Base::KillAll();
		new DifficultySelect();
	}
}
void Title::Draw()
{
	/*if (m_start)
	{
		return;
	}
	m_img.SetPos(CVector2D(960, 540));

	m_img.SetPos(m_pos);
	*/
	m_img.Draw();
}