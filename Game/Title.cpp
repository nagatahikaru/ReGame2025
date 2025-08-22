#include "stdafx.h"
#include "Title.h"
#include "Load.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"

Title::~Title()
{
	
}

bool Title::Start()
{
	// スプライトレンダラーの初期化
	spriteRender.Init("Assets/Sprite/Titer.DDS", 1920.0f, 1080.0f);
	// タイトル画面のBGMを読み込む
	g_soundEngine->ResistWaveFileBank(0, "Assets/Sound/AS_85409_透明感のある切ないアコースティック.wav");
	m_titleBGM = NewGO<SoundSource>(0, "TitleBGM");
	m_titleBGM->Init(0);
	m_titleBGM->Play(true); // ループ再生
	m_fontRender.SetText(L"ゲームスタート！\n""   (Enter)");
	m_fontRender.SetPosition({ -500.0f,-100.0f,0.0f });
	m_fontRender.SetScale(3.0f);
	m_fontRender.SetColor({ 0.0f, 0.0f, 1.0f, m_alpha });            // 初期透明度
	
	return true;
}

void Title::Update()
{
	// タイトル画面の更新処理
	if (g_pad[0]->IsTrigger(enButtonStart)) // スタートボタンが押されたら
	{
		if (m_titleBGM != nullptr)
		{
			m_titleBGM->Stop();
			DeleteGO(m_titleBGM);
			m_titleBGM = nullptr;
		}
		// ゲームを開始する処理
		DeleteGO(this); // Titleオブジェクトを削除
		NewGO<Load>(0, "load"); // ゲームオブジェクトを生成
	}
	Font();
}

void Title::Font()
{
	const float fadeSpeed = 0.01f;

	if (m_fadeIn)
	{
		// フェードイン → アルファ増加（表示へ）
		m_alpha += fadeSpeed; 
		if (m_alpha >= 1.0f)
		{
			m_alpha = 1.0f;
			m_fadeIn = false; // 次はフェードアウトへ
		}
	}
	else
	{
		// フェードアウト → アルファ減少（透明へ）
		m_alpha -= fadeSpeed; 
		if (m_alpha <= 0.0f)
		{
			m_alpha = 0.0f;
			m_fadeIn = true; // 次はフェードインへ
		}
	}

	m_fontRender.SetColor({ 0.0f, 0.0f, 1.0f, m_alpha }); // 青色で透明度を適用
}

void Title::Render(RenderContext& rc)
{
	// スプライトの描画
	spriteRender.Draw(rc);
	m_fontRender.Draw(rc);
}