#pragma once
#include"Base/Base.h"

class Result :public Base
{
private:
	int m_score;
	bool m_isPlayerWin;
	bool m_isChangingScene = false;

public:
	Result(int score, bool isPlayerWin);

	void Update();
	void Draw();
};