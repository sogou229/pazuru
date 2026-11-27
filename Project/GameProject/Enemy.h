#pragma once
#include"Base/Base.h"

class Enemy :public Base 
{
private:

    // ‹S‚Ì‰æ‘œ
    CImage m_img;

public:

    Enemy(const CVector2D& pos);

    void Update();
    void Draw();

	//static TexAnimData _anim_data[];
};