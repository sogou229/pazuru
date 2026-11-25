#include "HpBar.h"

HpBar::HpBar(bool isEnemy, int maxHp):Base(eType_HpBar)
{
    m_isEnemy = isEnemy;

    m_maxHp = maxHp;
    m_hp = maxHp;

    // HPバーのサイズ
    m_size = CVector2D(500, 30);

    if (m_isEnemy)
    {
        // 敵HPバーはEnemyクラスで管理する
        return;
    }
    else
    {
        // プレイヤーHPバー
        m_img.Load("Image/PlayerHP.png");

        m_img.SetSize(500, 250);
        m_img.SetCenter(300, 300);
        m_img.SetPos(CVector2D(960, 540));
    }
}

// ダメージ処理
void HpBar::Damage(int damage)
{
    m_hp -= damage;

    if (m_hp < 0)
    {
        m_hp = 0;
    }
}

// HP設定
void HpBar::SetHp(int hp)
{
    m_hp = hp;

    if (m_hp < 0)
    {
        m_hp = 0;
    }

    if (m_hp > m_maxHp)
    {
        m_hp = m_maxHp;
    }
}

// 現在のHP取得
int HpBar::GetHp()
{
    return m_hp;
}

// 描画処理
void HpBar::Draw()
{
    if (m_isEnemy)
    {
        return;
    }

    m_img.Draw();
}