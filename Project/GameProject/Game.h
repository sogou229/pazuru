#pragma once
#include "Base/Base.h"
#include"Enemy.h"

class Game :public Base 
{
	int m_cnt=0;

	//スコア
	int m_score = 0;

	//制限時間
	float m_timeLimit = 30.0f;

	//残り時間
	float m_remainingTime = 30.0f;

	//ゲーム終了判定
	bool m_isTimeUp = false;

	//カウントダウン
	int m_countdownStep = 3;
	float m_countdownTimer = 1.0f;
	bool m_isCountingDown = true;

	//プレイヤー勝利判定
	bool m_isPlayerWin = false;

	CImage m_桃太郎;
	CImage m_イヌ;
	CImage m_キジ;
	CImage m_サル;

	CImage m_img;

	//鬼ヶ島の背景画像
	CImage m_islandImg;
	
	//敵
	Enemy* m_enemy = nullptr;

	//盤面の配置情報
	static const int ROW = 6;
	static const int COL = 11;

	int m_tsumType[ROW][COL];
	int m_tsumCount[ROW][COL];

	//ドラッグ中か
	bool m_isDragging=false;

	//選択したツブの種類
	int m_selectType=-1;

	//選択したツブの数
	int m_selectCount=0;

	//選択済みのツブ
	bool m_isSelected[ROW][COL];

	//最初に選択した位置
	int m_startX;
	int m_startY;

	//最後に選択した位置
	int m_lastX=0;
	int m_lastY=0;

	//ツムのアニメーション
	float m_tsumOffsetY[ROW][COL];

public:
	Game();
	void Update();
	void Draw();

	bool GetTsumPosition(CVector2D mouse, int& x, int& y);

	bool m_isFalling = false;
	void FallAndRefill();

	//スコア加算
	void AddScore(int count);

	int GetScore()const { return m_score; }

	// コンボ
	int m_combo = 0;

	// コンボ継続時間
	float m_comboTimer = 0.0f;

	// コンボが続く時間（秒）
	float m_comboLimit = 5.0f;
};
enum eDifficulty
{
	eEasy,
	eNormal,
	eHard
};
extern eDifficulty g_difficulty;