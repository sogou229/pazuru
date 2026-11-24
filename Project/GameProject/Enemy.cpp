#include"Enemy.h"
#include "Game.h"

// コンストラクタ
Enemy::Enemy(const CVector2D&pos) : Base(eType_Enemy)
{
    // 画像設定
    m_img = COPY_RESOURCE("Enemy", CImage);

    m_img.SetCenter(150, 150);
    m_img.SetSize(75, 75);
    m_img.SetPos(CVector2D(960, 540));
    //m_img.ChangeAnimation(0);
    // 初期設定
    m_flip = false;
    m_is_ground = true;

    m_maxHp = 100;

    m_down_cnt = 0;
    m_attack_cnt = 0;
    m_wait_cnt = 0;

    m_state = eState_Idle;

    // 難易度によるHP変更
    if (g_difficulty == eEasy)
    {
        m_maxHp = 60;
    }
    else if (g_difficulty == eNormal)
    {
        m_maxHp = 100;
    }
    else if (g_difficulty == eHard)
    {
        m_maxHp = 180;
    }
    //現在HPを最大HPに設定
    m_hp = m_maxHp;
}

// 更新処理
void Enemy::Update()
{
    // 待機状態
    if (m_state == eState_Idle)
    {
        m_wait_cnt++;

        // 60フレーム待機したら攻撃
        if (m_wait_cnt >= 60)
        {
            m_state = eState_Attack;
            m_wait_cnt = 0;
            m_attack_cnt = 0;
        }
    }

    // 攻撃状態
    else if (m_state == eState_Attack)
    {
        m_attack_cnt++;

        // 18フレーム経過したら待機
        if (m_attack_cnt >= 18)
        {
            m_state = eState_Idle;
            m_attack_cnt = 0;
        }
    }

    // ダウン状態
    else if (m_state == eState_Down)
    {
        m_down_cnt++;

        // 60フレーム経過したら消す
        if (m_down_cnt >= 60)
        {
            SetKill();
        }
    }
}

// 描画処理
void Enemy::Draw()
{
    //敵の描画
    m_img.Draw();

    //HPバーの位置と大きさ
    CVector2D hpPos(635, 80);
    CVector2D hpSize(650, 30);

    //HPの割合
    float hpRate = (float)m_hp / m_maxHp;

    //0から1の範囲に制限
    if (hpRate < 0.0f)
    {
        hpRate = 0.0f;
    }
    if (hpRate > 1.0f)
    {
        hpRate = 1.0f;
    }
    // HPバーの背景
    Utility::DrawQuad(
        hpPos,
        hpSize,
        CVector4D(0.15f, 0.1f, 0.2f, 1.0f)
    );

    // 現在HPに応じた幅
    float currentWidth = hpSize.x * hpRate;

    // 紫色のHPバー
    Utility::DrawQuad(
        hpPos,
        CVector2D(currentWidth, hpSize.y),
        CVector4D(0.65f, 0.2f, 0.9f, 1.0f)
    );
}

// HP取得
int Enemy::GetHp()
{
    return m_hp;
}
int Enemy::GetMaxHp()
{
    return m_maxHp;
}
// ダメージ処理
void Enemy::Damage(int damage)
{
    if (m_state == eState_Down)
    {
        return;
    }

    m_hp -= damage;

    if (m_hp <= 0)
    {
        m_hp = 0;

        m_state = eState_Down;
        m_down_cnt = 0;
    }
}


