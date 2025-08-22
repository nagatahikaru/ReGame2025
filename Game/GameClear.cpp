#include "stdafx.h"
#include "GameClear.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"
#include "Title.h"

GameClear::~GameClear()
{
	
}

bool GameClear::Start()
{
	// スプライトレンダラーの初期化
	spriteRender.Init("Assets/Sprite/GameClear.DDS", 1920.0f, 1080.0f);
	
	// ゲームクリアのBGMを読み込む
	g_soundEngine->ResistWaveFileBank(3, "Assets/Sound/AS_1418053_朝の目覚めを感じる洋楽風ギターポップス.wav");
	m_gameClearBGM = NewGO<SoundSource>(0, "GameClearBGM");
	m_gameClearBGM->Init(3);
	m_gameClearBGM->Play(true); // ループ再生
	
	return true;
}

void GameClear::Update()
{
	// ゲームクリアの更新処理
	if (g_pad[0]->IsTrigger(enButtonX)) // スタートボタンが押されたら
	{
		if (m_gameClearBGM != nullptr) {
			m_gameClearBGM->Stop();
			DeleteGO(m_gameClearBGM);
			m_gameClearBGM = nullptr;
		}
		NewGO<Title>(0, "Title"); // タイトル画面を生成
		// タイトル画面に戻る処理
		DeleteGO(this); // GameClearオブジェクトを削除
		
	}
}
void GameClear::Render(RenderContext& rc)
{
	// スプライトの描画
	spriteRender.Draw(rc);
}