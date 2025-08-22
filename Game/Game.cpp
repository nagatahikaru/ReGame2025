#include "stdafx.h"
#include "Game.h"
#include "Player.h"
#include "BackGround.h"
#include "GameCamera.h"
#include "Item.h"
#include "GameOver.h"
#include "GameClear.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"


Game::~Game()
{
	// ゲームオブジェクトの削除	
	DeleteGO(m_player);

	DeleteGO(m_backGround);

	DeleteGO(m_gamecamera);

	DeleteGO(m_gameBGM);

	DeleteGO(m_skyCube);

	auto items = FindGOs<Item>("item"); // "item"タグを持つアイテムオブジェクトを全て取得
	for (auto item : items) // アイテムのリストを削除
	{
		DeleteGO(item);
	}
}

bool Game::Start()
{  
	//背景(ステージ)を作る
	m_backGround = NewGO<BackGround>(0, "backGround");
	//プレイヤーを作る
	m_player = NewGO<Player>(0, "BattleCharacter");
	//アイテムオブジェクトを作る
	Item* item1 = NewGO<Item>(0, "item");       // アイテムオブジェクトを生成
	item1->m_position = { 0.0f,25.0f,1100.0f }; // アイテムの位置を設定
	item1->m_firstPosition = item1->m_position; // アイテムの初期位置を設定

	Item* item2 = NewGO<Item>(0, "item");       // アイテムオブジェクトを生成
	item2->m_position = { 0.0f,420.0f,2460.0f }; // アイテムの位置を設定
	item1->m_firstPosition = item1->m_position; // アイテムの初期位置を

	Item* item3 = NewGO<Item>(0, "item");       // アイテムオブジェクトを生成
	item3->m_position = { 0.0f,740.0f,3950.0f }; // アイテムの位置を設定
	item3->m_firstPosition = item1->m_position; // アイテムの初期位置を

	Item* item4 = NewGO<Item>(0, "item");       // アイテムオブジェクトを生成
	item4->m_position = { 0.0f,-870.0f,4100.0f }; // アイテムの位置を設定
	item4->m_firstPosition = item1->m_position; // アイテムの初期位置を

	Item* item5 = NewGO<Item>(0, "item");       // アイテムオブジェクトを生成
	item5->m_position = { 0.0f,-380.0f,6500.0f }; // アイテムの位置を設定
	item5->m_firstPosition = item1->m_position; // アイテムの初期位置を

	//ゲームカメラのオブジェクトを作る
	m_gamecamera = NewGO<GameCamera>(0, "gamecamera");
	//空のオブジェクトを作成する。
	m_skyCube = NewGO<SkyCube>(0, "skycube");
	m_skyCube->SetLuminance(0.2f);// スカイの輝度を設定
	m_skyCube->SetType(enSkyCubeType_Snow_2);// スカイのタイプを設定

	g_soundEngine->ResistWaveFileBank(1, "Assets/Sound/AS_178742_明るく飛び跳ねる愉快なポップBGM♪.wav"); // ゲームBGMを読み込む
	m_gameBGM = NewGO<SoundSource>(0, "GameBGM"); // ゲームBGMのサウンドソースを生成
	m_gameBGM->Init(1); // サウンドソースを初期化
	m_gameBGM->Play(true); // BGMをループ再生
	
	return true;// 成功したらtrueを返す
}

void Game::Update()
{
	if (m_player == nullptr)
	{
		return; // プレイヤーがいない場合は何もしない
	}
	int Count = m_player->ItemCount;
	Vector3 Pos = m_player->m_position;

	if (Count == 5)
	{
		if (m_gameBGM != nullptr)
		{
			m_gameBGM->Stop();
			DeleteGO(m_gameBGM);
			m_gameBGM = nullptr;
		}
		NewGO<GameClear>(0, "gameClear"); // アイテムを5つ集めたらゲームクリア画面に移行
		DeleteGO(this);
		return; // ゲームオブジェクトを削除して終了
	}

	if (Pos.y <=-2000.0f)
	{
		if (m_gameBGM != nullptr)
		{
			m_gameBGM->Stop();
			DeleteGO(m_gameBGM);
			m_gameBGM = nullptr;
		}
		// プレイヤーのY座標が-2000以下になったらゲームオーバー
		NewGO<GameOver>(1, "gameOver"); 
		// ゲームオーバー画面を表示
		DeleteGO(this);
		return;
	}
}

void Game::Render(RenderContext& rc)
{
	
}