#include"Game.h"
#include"Title.h"
#include"Enemy.h"
#include"Player.h"
#include"HpBar.h"
#include<cstdlib>
#include<ctime>
#include"Result.h"
#include "Ending.h"
//#include"GameClear.h"
//#include"GameOver.h"


eDifficulty g_difficulty = eNormal;

Game::Game() :Base(eType_Scene)
{
	//スコア初期化
	m_score = 0;

	// 鬼ヶ島背景
	m_islandImg.Load("Image/鬼ヶ島.png");
	m_islandImg.SetSize(1000, 653);
	m_islandImg.SetCenter(500, 280);
	m_islandImg.SetPos(CVector2D(960, 250));

	//盤面画像
	m_img.Load("Image/盤面.png");

	m_img.SetSize(1000, 1160);
	m_img.SetCenter(500, 600);
	m_img.SetPos(CVector2D(960, 540));

	//ツブ画像
	m_桃太郎.Load("Image/仮桃太郎.png");
	m_イヌ.Load("Image/仮イヌ.png");
	m_キジ.Load("Image/仮キジ.png");
	m_サル.Load("image/仮サル.png");
	
	//ランダム用の初期化
	static bool seeded = false;

	if (!seeded)
	{
		srand((unsigned int)time(nullptr));
		seeded = true;
	}
	// ツムの種類をランダム決定
	for (int y = 0; y < ROW; y++)
	{
		for (int x = 0; x < COL; x++)
		{
			//ツムの種類
			m_tsumType[y][x] = rand() % 4;

			//最初は１個分の大きさ
			m_tsumCount[y][x] = 1;

			m_tsumOffsetY[y][x] - 0.0f;
		}
	}
	for (int y = 0; y < ROW; y++) 
	{
		for (int x = 0; x < COL; x++)
		{
			m_isSelected[y][x] = false;
		}
	}

	m_enemy = new Enemy(CVector2D(960, 540));

	//new HpBar(false, 100);
	//new HpBar(true, 100);
}

void Game::Update()
{
	// カウントダウン処理
	if (m_isCountingDown)
	{
		m_countdownTimer -= 1.0f / DEFAULT_FPS;

		if (m_countdownTimer <= 0.0f)
		{
			m_countdownStep--;

			// START!の表示が終わったらゲーム開始
			if (m_countdownStep < 0)
			{
				m_isCountingDown = false;
				m_remainingTime = m_timeLimit;

				//ゲーム開始音声
				SOUND("Start")->Volume(30.0f);
				SOUND("Start")->Play();
			}
			else
			{
				m_countdownTimer = 1.0f;
			}
		}

		return;
	}
	//制限時間の処理
	if (!m_isTimeUp)
	{
		m_remainingTime -= 1.0f / DEFAULT_FPS;

		if (m_remainingTime <= 0.0f)
		{
			m_remainingTime = 0.0f;
			m_isTimeUp = true;

			// ドラッグを解除
			m_isDragging = false;

			//難易度ごとの目標スコア
			int targetScore = 0;

			//簡単
			if (g_difficulty == eEasy)
			{
				targetScore = 3000;
			}

			//普通
			else if (g_difficulty == eNormal)
			{
				targetScore = 5000;
			}

			//難しい
			else if (g_difficulty == eHard)
			{
				targetScore = 8000;
			}

			//スコア判定
			if (m_score >= targetScore)
			{
				m_isPlayerWin = true;
			}
			else
			{
				m_isPlayerWin = false;
			}
		}
	}

	//時間切れなら操作を停止
	if (m_isTimeUp)
	{
		Base::KillAll();
		//new Result(m_score, m_isPlayerWin);
		new Ending(m_score, m_isPlayerWin);
		return;
	}

	//プレイヤーが勝利条件を満たしたか
	//bool m_isPlayerWin = false;

	// コンボタイマー
	if (m_combo > 0)
	{
		m_comboTimer -= 1.0f / DEFAULT_FPS;

		// 時間切れでコンボリセット
		if (m_comboTimer <= 0.0f)
		{
			m_combo = 0;
			m_comboTimer = 0.0f;
		}
	}

	// 落下アニメーション
	if (m_isFalling)
	{
		bool stillFalling = false;

		for (int y = 0; y < ROW; y++)
		{
			for (int x = 0; x < COL; x++)
			{
				if (m_tsumOffsetY[y][x] < 0.0f)
				{
					m_tsumOffsetY[y][x] += 12.0f;

					if (m_tsumOffsetY[y][x] > 0.0f)
					{
						m_tsumOffsetY[y][x] = 0.0f;
					}

					if (m_tsumOffsetY[y][x] < 0.0f)
					{
						stillFalling = true;
					}
				}
			}
		}

		m_isFalling = stillFalling;

		return;
	}
	CVector2D mouse = CInput::GetMousePoint();

	int x, y;

	// マウスを押した瞬間
	if (PUSH(CInput::eMouseL))
	{
		CVector2D mouse = CInput::GetMousePoint();

		char str[128];

		sprintf_s(str, "Mouse X=%.1f,Y=%.1f\n", mouse.x, mouse.y);
		OutputDebugStringA(str);

		

		if (GetTsumPosition(mouse, x, y))
		{
			char str[128];

			sprintf_s(str, "ツム検知成功 X-%d Y=%d 種類=5d\n", x, y, m_tsumType[y][x]);

			OutputDebugStringA(str);
			m_isDragging = true;

			m_selectType = m_tsumType[y][x];

			m_isSelected[y][x] = true;

			m_selectCount = 1;

			m_startX = x;
			m_startY = y;

			m_lastX = x;
			m_lastY = y;
		}
	}

	// ドラッグ中
	if (HOLD(CInput::eMouseL) && m_isDragging)
	{
		if (GetTsumPosition(mouse, x, y))
		{
			int dx = abs(x - m_lastX);
			int dy = abs(y - m_lastY);

			if (!m_isSelected[y][x])
			{
				// 隣接しているか確認
				if (dx <= 1 && dy <= 1 &&
					(dx + dy > 0))
				{
					// 同じ種類か確認
					if (m_tsumType[y][x] == m_selectType)
					{
						m_isSelected[y][x] = true;

						m_selectCount++;

						m_lastX = x;
						m_lastY = y;
					}
				}
			}
		}
	}

	// マウスを離した瞬間
	if (PULL(CInput::eMouseL))
	{
		m_isDragging = false;


		// １個だけ選択
		if (m_selectCount == 1)
		{
			int erasedCount = m_tsumCount[m_startY][m_startX];
			
			//消去音再生
			SOUND("Erase")->Volume(30.0f);
			SOUND("Erase")->Play();

			// 基本スコア100点
			int score = 1;

			// 合体サイズボーナス（2個以上の場合）
			if (erasedCount >= 2)
			{
				score += erasedCount;
			}

			// ツムを消す
			m_tsumType[m_startY][m_startX] = -1;
			m_tsumCount[m_startY][m_startX] = 0;

			// サイズ2以上のツムを消した場合だけコンボ発生
			if (erasedCount >= 2)
			{
				m_combo++;

				// コンボ時間をリセット
				m_comboTimer = m_comboLimit;
			}

			// 敵への基本ダメージ
			int damage = erasedCount * 5;

			// コンボ倍率
			float multiplier = 1.0f;

			if (m_combo > 0)
			{
				multiplier += (m_combo - 1) * 0.1f;
			}

			// 最大1.5倍
			if (multiplier > 1.5f)
			{
				multiplier = 1.5f;
			}

			
			// スコア加算
			AddScore((int)(score * multiplier));
		}

		//２個以上つなげた
		else if (m_selectCount >= 2)
		{
			//接続音再生
			SOUND("Connect")->Volume(30.0f);
			SOUND("Connect")->Play();
			// 最後につないだ場所
			int targetX = m_lastX;
			int targetY = m_lastY;

			// 選択したツムの合体数を合計する
			int totalTsumCount = 0;

			for (int j = 0; j < ROW; j++)
			{
				for (int i = 0; i < COL; i++)
				{
					if (m_isSelected[j][i])
					{
						totalTsumCount += m_tsumCount[j][i];
					}
				}
			}

			// 最後につないだ場所に合体したツムを残す
			m_tsumType[targetY][targetX] = m_selectType;
			m_tsumCount[targetY][targetX] = totalTsumCount;

			//実際に消したツムの数
			int erasedCount = 0;

			// ほかの選択したツムを消す
			for (int j = 0; j < ROW; j++)
			{
				for (int i = 0; i < COL; i++)
				{
					if (m_isSelected[j][i])
					{
						if (i != targetX || j != targetY)
						{
							erasedCount += m_tsumCount[j][i];

							m_tsumType[j][i] = -1;
							m_tsumCount[j][i] = 0;
						}
					}
				}
			}
			char str[128];

			sprintf_s(str, "合体したツムの数=%d\n", totalTsumCount);
			OutputDebugStringA(str);

			
		}
		//ツムの落下・補充
		if (m_selectCount >= 1)
		{
			FallAndRefill();
		}
		//選択状態を解除
		for (int j = 0; j < ROW; j++)
		{
			for (int i = 0; i < COL; i++)
			{
				m_isSelected[j][i] = false;
			}
		}

		m_selectCount = 0;
	}

}

void Game::Draw()
{
	m_img.Draw();
	m_islandImg.Draw();

	//ツブの大きさ
	float size = 60.0f;

	//配置開始画面
	float startX = 610.0f;
	float startY = 660.0f;

	//ツブの間隔
	float gapX = 70.0f;
	float gapY = 78.0f;

	// コンボ表示
	FONT_T()->Draw(100, 150, 0, 0, 0,
		"COMBO: %d", m_combo);

	// スコア表示
	FONT_T()->Draw(100, 100, 0, 0, 0, "SCORE:%d", m_score);

	//残り時間表示(カウントダウン終了後）
	if (!m_isCountingDown)
	{
		int remaining = (int)m_remainingTime;
		FONT_T()->Draw(100, 200, 0, 0, 0, "TIME:%d", remaining);
	}
	//時間切れ表示
	if (m_isTimeUp)
	{
		FONT_T()->Draw(850, 600, 255, 0, 0, "TIME UP!");
	}

	for (int y = 0; y < ROW; y++)
	{
		for (int x = 0; x < COL; x++)
		{
			CVector2D pos(
				startX + x * gapX,
				startY + y * gapY+m_tsumOffsetY[y][x]
			);

			//消えている場所は描画しない
			if (m_tsumType[y][x] == -1)
			{
				continue;
			}

			// 合体数に応じて大きくする
			float tsumSize = 60.0f + (m_tsumCount[y][x] - 1) * 15.0f;

			// 大きくなりすぎないように制限
			if (tsumSize > 200.0f)
			{
				tsumSize = 200.0f;
			}

			switch (m_tsumType[y][x])
			{
			case 0:
				m_桃太郎.SetSize(tsumSize, tsumSize);
				m_桃太郎.SetCenter(tsumSize / 2, tsumSize / 2);
				m_桃太郎.SetPos(pos);
				m_桃太郎.Draw();
				break;

			case 1:
				m_イヌ.SetSize(tsumSize, tsumSize);
				m_イヌ.SetCenter(tsumSize / 2, tsumSize / 2);
				m_イヌ.SetPos(pos);
				m_イヌ.Draw();
				break;

			case 2:
				m_キジ.SetSize(tsumSize, tsumSize);
				m_キジ.SetCenter(tsumSize / 2, tsumSize / 2);
				m_キジ.SetPos(pos);
				m_キジ.Draw();
				break;

			case 3:
				m_サル.SetSize(tsumSize, tsumSize);
				m_サル.SetCenter(tsumSize / 2, tsumSize / 2);
				m_サル.SetPos(pos);
				m_サル.Draw();
				break;
			}

			if (m_isSelected[y][x])
			{
				Utility::DrawQuad(
					CVector2D(pos.x - tsumSize / 2, pos.y - tsumSize / 2),
					CVector2D(tsumSize, tsumSize),
					CVector4D(1, 1, 0, 0.4f));
			}
		}
		// カウントダウン表示
		if (m_isCountingDown)
		{
			//文字サイズを大きくする
			FONT_T()->SetFontSize(50);

			if (m_countdownStep >= 1)
			{
				FONT_T()->Draw(
					900, 450, 255, 255, 0,
					"%d", m_countdownStep);
			}
			else if (m_countdownStep == 0)
			{
				FONT_T()->Draw(
					850, 450, 255, 255, 0,
					"START!");
			}
		}
	}
}
bool Game::GetTsumPosition(CVector2D mouse, int& x, int& y)
{
	float size = 60.0f;

	float startX = 610.0f;
	float startY = 660.0f;

	float gapX = 70.0f;
	float gapY = 78.0f;

	for (int j = 0; j < ROW; j++)
	{
		for (int i = 0; i < COL; i++)
		{
			float cx = startX + i * gapX;
			float cy = startY + j * gapY;

			if (mouse.x >= cx - size / 2 &&
				mouse.x <= cx + size / 2 &&
				mouse.y >= cy - size / 2 &&
				mouse.y <= cy + size / 2)
			{
				x = i;
				y = j;
				return true;
			}
		}
	}

	return false;
}

void Game::FallAndRefill()
{
	// 列ごとに処理
	for (int x = 0; x < COL; x++)
	{
		int writeY = ROW - 1;

		// 下から順番にツムを詰める
		for (int y = ROW - 1; y >= 0; y--)
		{
			if (m_tsumType[y][x] != -1)
			{
				m_tsumType[writeY][x] = m_tsumType[y][x];
				m_tsumCount[writeY][x] = m_tsumCount[y][x];

				// 移動前の位置を記録
				m_tsumOffsetY[writeY][x] =
					(y - writeY) * 78.0f;

				if (writeY != y)
				{
					m_tsumType[y][x] = -1;
					m_tsumCount[y][x] = 0;
				}

				writeY--;
			}
		}

		// 上部に新しいツムを生成
		for (int y = writeY; y >= 0; y--)
		{
			m_tsumType[y][x] = rand() % 4;
			m_tsumCount[y][x] = 1;

			// 盤面の上から落ちてくる
			m_tsumOffsetY[y][x] =
				-(writeY - y + 1) * 78.0f;
		}
	}

	m_isFalling = true;
}
void Game::AddScore(int count)
{
	m_score += count * 100;
}