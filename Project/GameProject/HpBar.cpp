#include "HpBar.h"
#include "GLLibrary/Utility.h"

HpBar::HpBar(bool isEnemy, int maxHp):Base(eType_HpBar)
{
    m_isEnemy = isEnemy;

    m_maxHp = maxHp;
    m_hp = maxHp/2;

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

        m_img.SetSize(400, 150);
        m_img.SetCenter(256, 84);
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
    // 敵HPバーには何もしない
    if (m_isEnemy)
    {
        return;
    }

    // HPバー画像を描画
    m_img.Draw();

    // HPの割合を計算
    float hpRate = (float)m_hp / m_maxHp;

    // 減ったHPの幅を計算
    float darkWidth = 400.0f * (1.0f - hpRate);

    // 暗くする部分のサイズ
    CVector2D darkSize(darkWidth, 150);

    // 暗くする部分の位置
    CVector2D darkPos(
        760 + (400-darkWidth),
        465
    );

    // 暗い色を重ねる
    Utility::DrawQuad(
        darkPos,
        darkSize,
        CVector4D(0, 0, 0, 0.8f)
    );
}