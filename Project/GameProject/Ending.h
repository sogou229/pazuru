#pragma once
#include "Base/Base.h"


class Ending : public Base
{
private:
	int m_score;
	bool m_isPlayerWin;
	

	//‰‰oŠÔ
	float m_endingTimer;

	CImage m_resultImg;

	// ‰æ‘œØ‚è‘Ö‚¦ŠÇ—
	bool m_isResultImg;
public:
	Ending(int score, bool isPlayerWin);

	void Update();
	void Draw();
};