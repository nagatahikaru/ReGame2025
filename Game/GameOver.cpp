#include "stdafx.h"
#include "GameOver.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"
#include "Title.h"

GameOver::~GameOver()
{
	
}

bool GameOver::Start()
{
	// スプライトレンダラーの初期化
	spriteRender.Init("Assets/Sprite/GameOver.DDS", 1920.0f, 1080.0f);

	// ゲームクリアのBGMを読み込む
	g_soundEngine->ResistWaveFileBank(3, "Assets/Sound/AS_41165.wav");
	m_gameOverBGM = NewGO<SoundSource>(0, "m_gameOverBGM");	
	m_gameOverBGM->Init(3);
	m_gameOverBGM->Play(true); // ループ再生

	return true;
}

void GameOver::Update()
{
	// ゲームクリアの更新処理
	if (g_pad[0]->IsTrigger(enButtonX)) //Enterキーが押されたら
	{		
		if (m_gameOverBGM != nullptr)
		{
			m_gameOverBGM->Stop();
			DeleteGO(m_gameOverBGM);
			m_gameOverBGM = nullptr;
		}
		// タイトル画面に戻る処理
		NewGO<Title>(0, "Title"); // タイトル画面を生成
		DeleteGO(this); // GameClearオブジェクトを削除
		
	}
}
void GameOver::Render(RenderContext& rc)
{
	// スプライトの描画
	spriteRender.Draw(rc);
}