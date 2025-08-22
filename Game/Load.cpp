#include "stdafx.h"
#include "Load.h"
#include "Game.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"
#include "Title.h"

bool Load::Start()
{
	// スプライトレンダラーの初期化
	spriteRender.Init("Assets/Sprite/LordTst.DDS", 1920.0f, 1080.0f);
	
	m_LoadingSprite.Init("Assets/Sprite/Enemy.DDS", 500.0f, 500.0f);
	m_unitySpriteRender.Init("Assets/Sprite/Sign_Okay.DDS", 500.0f, 500.0f);
	m_unity1SpriteRender.Init("Assets/Sprite/Sign_No.DDS", 500.0f,500.0f);

	// タイトル画面のBGMを読み込む
	g_soundEngine->ResistWaveFileBank(0, "Assets/Sound/AS_85409_透明感のある切ないアコースティック.wav");

	return true;
}
void Load::Update()
{
	 m_Loadtimer += g_gameTime->GetFrameDeltaTime(); // Load時間の更新

	if (m_Loadtimer > 10)
	{
		NewGO<Game>(0, "Game"); // ゲームオブジェクトを生成
		DeleteGO(this); // Loadオブジェクトを削除
		return;
	}
	
	
	float scale = 1.0f + m_Loadtimer * 1.85;

	if (scale > 1950.0f)
	{
		scale = 1950.0f; // スケールの上限を設定
	}

	m_LoadingSprite.SetScale(Vector3(scale, 1.0f, 1.0f)); // スケールを設定

	float wide = 100.0f * scale; // 幅を計算

	m_LoadingSprite.SetPosition(Vector3(-960.0f + wide / 2.0f, -492.0f, 0.0f));
	// 0または1を交互に切り替える
	int unityFrame = (int)(m_Loadtimer * 3) % 2;
	if (unityFrame == 0)
	{
		m_showUnity = true; // 1フレーム目は表示
	}
	else
	{
		m_showUnity = false; // 2フレーム目は非表示
	}

}
void Load::Render(RenderContext& rc)
{
	// スプライトの描画
	spriteRender.Draw(rc);//画面
	m_LoadingSprite.Draw(rc);//ロードバー
	
	if(m_showUnity == true)
	{
		m_unitySpriteRender.Draw(rc); // Unityちゃんの1フレを描画
	}
	else
	{
		m_unity1SpriteRender.Draw(rc); //Unityちゃんの2フレを描画
	}
}
