#include "stdafx.h"
#include "Player.h"
#include "Item.h"

Player::Player()
{
}
Player::~Player()
{
	
}
	
bool Player::Start()
{
	//アニメーションクリップをロードする。
	m_animationClips[enAnimationClip_Idle].Load("Assets/animData/idle.tka");
	m_animationClips[enAnimationClip_Idle].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Walk].Load("Assets/animData/walk.tka");
	m_animationClips[enAnimationClip_Walk].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Run].Load("Assets/animData/run.tka");
	m_animationClips[enAnimationClip_Run].SetLoopFlag(true);
	m_animationClips[enAnimationClip_Jump].Load("Assets/animData/jump.tka");
	m_animationClips[enAnimationClip_Jump].SetLoopFlag(false);

	//ユニティちゃんのモデルを読み込む。
	m_modelRender.Init("Assets/modelData/unityChan.tkm", m_animationClips, enAnimationClip_Num, enModelUpAxisY);
	m_position = Vector3(0.0f, 0.0f, 0.0f);
	//キャラコンを初期化する
	m_characterController.Init(25.0f, 75.0f, m_position);
	//m_playerhp = 100; //プレイヤーのHPを初期化
	return true;
}

void Player::Update()
{
	//移動処理
	Move();

	//回転処理
	Rotation();

	//ステート管理
	ManageState();

	//アニメーションの再生
	PlayAnimation();

	//絵描きさんの更新処理
	m_modelRender.Update();
}

void Player::Move()
{
	//xzの移動速度を0.0fにする
	m_moveSpeed.x = 0.0f;
	m_moveSpeed.z = 0.0f;

	//左スティックの入力量を取得
	Vector3 stickL;
	stickL.x = g_pad[0]->GetLStickXF();
	stickL.y = g_pad[0]->GetLStickYF();

	//カメラの前方向と右方向のベクトルを持って来る。
	Vector3 forward = g_camera3D->GetForward();
	Vector3 right = g_camera3D->GetRight();
	//ｙ方向には移動させない
	forward.y = 0.0f;
	right.y = 0.0;

	//左スティックの入力量と200.0fを乗算
	right *= stickL.x * 200.0f;
	forward *= stickL.y * 200.0f;	

	//移動速度にスティックの入力量を加算する。
	m_moveSpeed += right + forward;

	//Bボタンが押されている間は移動速度を2倍にする
	if (g_pad[0]->IsPress(enButtonB))
	{
		m_moveSpeed.x *= SpeedBaika; // Bボタンが押されている間は右方向の速度を2倍にする
		m_moveSpeed.z *= SpeedBaika; // Bボタンが押されている間は前方向の速度を2倍にする
	}
	
	//地面についていたら
	if (m_characterController.IsOnGround())
	{
		//重力をなくす
		m_moveSpeed.y = 0.0f;
		//ジャンプ回数をリセットする
		JumpCount = 0; // ジャンプ回数をリセット
		playerState = 0;
	}
	else//地面についていなかったら
	{
		//重力を発生させる
		const float gravety = 5.5f;//重力の定数
		m_moveSpeed.y -= gravety;		
	}

	//ジャンプの処理
	if (g_pad[0]->IsTrigger(enButtonA) && JumpCount < MaxJumpCount) // Aボタンが押されたら
	{
		m_moveSpeed.y = 250.0f; // ジャンプの速度を設定
		JumpCount++; // ジャンプ回数を増やす
	}

	// 初期位置を設定
	if (m_position.y < -2000.0f) // Plyaerが落下した場合の処理
	{

		//m_characterController.SetPosition(m_firstPosition); // 初期位置に戻す
		//m_position = m_firstPosition;//位置の更新を忘れずに
		//m_modelRender.SetPosition(m_position); // モデルの位置を更新
		 m_playerhp = m_playerhp - 100;// プレイヤーのHPを50減らす

	}

	//キャラクターコントローラーを使って座標を移動させる
	m_position = m_characterController.Execute(m_moveSpeed, g_gameTime->GetFrameDeltaTime());

	//絵描きさんに座標を教える
	m_modelRender.SetPosition(m_position);
}

void Player::Rotation()
{
	//xかzの移動速度があったら（スティックの入力があったら）
	const float moveThreshold = 0.01f;//方向入力量の定数
	if (fabsf(m_moveSpeed.x) >= moveThreshold || fabsf(m_moveSpeed.z) >= moveThreshold)
	{
		//キャラクターの方向を変える
		m_rotation.SetRotationYFromDirectionXZ(m_moveSpeed);
		//絵描きさんに回転を教える
		m_modelRender.SetRotation(m_rotation);
	}
}

//ステート管理
void Player::ManageState()
{

	//ジャンプの処理
	if (g_pad[0]->IsTrigger(enButtonA) && JumpCount < MaxJumpCount) // Aボタンが押されたら
	{		
		playerState = 3; // プレイヤーステートを3（ジャンプ）にする		
	}
	//地面についていなかったら
	if (!m_characterController.IsOnGround())
	{
		playerState = 3; // プレイヤーステートを3（ジャンプ）にする
	}

	if (playerState != 3) { // ジャンプ中は無視
		//ｘかｚの移動速度があったら（スティックの入力があったら）
		if (fabsf(m_moveSpeed.x) >= 0.001f || fabsf(m_moveSpeed.z) >= 0.001f)
		{
			//ステートを1（歩き）にする
			playerState = 1;
			//走るアニメーションを再生する
			if (g_pad[0]->IsPress(enButtonB))
			{
				playerState = 2; // プレイヤーステートを2（走る）にする
			}
		}
		//ｘとｚの移動速度が無かったら（スティックの入力が無かったら）
		else
		{
			//ステートを0（待機）にする
			playerState = 0;
		}
	}
}

//アニメーションの再生
void Player::PlayAnimation()
{
	//switch文
	switch (playerState) {
		//プレイヤーステートが0（待機）だったら
	case 0:
		//待機アニメーションを再生する
		m_modelRender.PlayAnimation(enAnimationClip_Idle);
		break;
		//プレイヤーステートが1（歩き）だったら
	case 1:
		//歩きアニメーションを再生する
		m_modelRender.PlayAnimation(enAnimationClip_Walk);
		break;
		//プレイヤーステートが2（走る）だったら
	case 2:
		//走るアニメーションを再生する
		m_modelRender.PlayAnimation(enAnimationClip_Run);
		break;
		//プレイヤーステートが3（ジャンプ）だったら
	case 3:
		//ジャンプアニメーションを再生する
		m_modelRender.PlayAnimation(enAnimationClip_Jump);
		break;
	default:
		//それ以外のステートだったら
		//待機アニメーションを再生する
		m_modelRender.PlayAnimation(enAnimationClip_Idle);
		break;
	}
}
//描画処理
void Player::Render(RenderContext& rc)
{
	//モデルを表示する(一人称にするときはコメントアウト推奨)
	m_modelRender.Draw(rc); // モデルを描画	

	//表示する座標を設定する。	
	wchar_t bu[129];
	m_fontRender.SetPosition({ -600.0f,100.0f,0.0f });
	//表示する色を設定する。
	m_fontRender.SetColor(g_vec4White);
	// プレイヤーの座標を取得
	Vector3 pos = m_position;
	// 座標を文字列に変換   
	swprintf(bu,129,L"PlayerPos:X=%.1f,Y=%.1f,Z=%.1f",pos.x,pos.y,pos.z);// 座標を文字列に変換してbuに格納
	// テキストをセット
	m_fontRender.SetText(bu);
	// フォント描画
	m_fontRender.Draw(rc);
}