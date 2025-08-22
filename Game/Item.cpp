#include "stdafx.h"
#include "Item.h"
#include "Player.h"
#include "sound/SoundEngine.h"
#include "sound/SoundSource.h"


bool Item::Start()
{
	
	m_modelRender.Init("Assets/modelData/stage/Ietm.tkm");
	m_player = FindGO<Player>("BattleCharacter");
	g_soundEngine->ResistWaveFileBank(2, "Assets/Sound/AS_24075.wav");
	
	m_modelRender.SetPosition(m_position);
	
	// アイテムの初期化処理
	return true;
}
void Item::Update()
{
	// アイテムの更新処理
	if (m_player == nullptr) {
		// プレイヤーが見つからない場合は何もしない
		return;
	}
	
	// プレイヤーとの距離を計算して、アイテムの位置を更新するなどの処理
	Vector3 playerPos = m_player->m_position;
	Vector3 diff = playerPos - m_position;
	
	
	if (diff.Length() <= 120.0f)
	{
		// アイテムがプレイヤーに近づいた場合の処理
		SoundSource* se = NewGO<SoundSource>(0,"ItemSound");
		se->Init(2);
		se->SetVolume(3.5);
		se->Play(false); // アイテム取得音を再生
	
		m_player->ItemCount++;
		// プレイヤーのアイテムカウントを増やす
		

		DeleteGO(this); // アイテムを削除
		return; // 更新処理を終了
	}
	
	// アイテムの回転処理
	Rotation();
	
	m_modelRender.Update();
}

void Item::Rotation()
{
	// アイテムの回転処理
	// ここでは、アイテムを回転させる処理を行う
	m_rotation.AddRotationDegY(2.0f); // Y軸を中心に2度回転
	m_modelRender.SetRotation(m_rotation); // モデルの回転を設定
}
void Item::Render(RenderContext& rc)
{
	// アイテムの描画処理
	// ここでは、アイテムのモデルを描画するなどの処理を行う
	m_modelRender.Draw(rc);	
}