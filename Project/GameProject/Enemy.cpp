#include"Enemy.h"
#include "Game.h"

// コンストラクタ
Enemy::Enemy(const CVector2D& pos) : Base(eType_Enemy)
{
    // 鬼の画像設定
    m_img = COPY_RESOURCE("Enemy", CImage);

    m_img.SetCenter(150, 150);
    m_img.SetSize(75, 75);
    m_img.SetPos(CVector2D(960, 540));
}

// 更新処理
void Enemy::Update()
{
    // 通常時は何もしない
}

// 描画処理
void Enemy::Draw()
{
    // 鬼を表示
    m_img.Draw();
}

