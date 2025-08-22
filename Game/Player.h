#pragma once

class Player :public IGameObject
{
public:
	Player();
	~Player();
	bool Start();			       //初期化処理
	void Update()override;         //更新処理
	void Render(RenderContext& rc);//描画処理
	void Rotation();               //回転処理
	void Move();                   //移動処理
	void ManageState();            //ステート管理
	void PlayAnimation();          //アニメーションの再生

	ModelRender m_modelRender;     //ターゲットポイントレンダー
	Vector3 m_position;            //座標。
	enum EnAnimaationClip {
		enAnimationClip_Idle,      //待機アニメーション
		enAnimationClip_Walk,      //歩くアニメーション
		enAnimationClip_Run,       //走るアニメーション
		enAnimationClip_Jump,      //ジャンプアニメーション
		enAnimationClip_Num,       //アニメーションクリップの数
	};
	AnimationClip m_animationClips[enAnimationClip_Num];//アニメーションクリップ
	CharacterController m_characterController;          //キャラクターコントロール
	Quaternion m_rotation;                              //クォータニオン。
	Vector3 m_firstPosition;                            //初期座標
	int m_playerhp = 100;                               //プレイヤーのHP
	int playerState = 0;                                //プレイヤーのステート（状態）を表す変数
	int ItemCount = 0;                                  //集めたアイテムの数をカウントする。
	FontRender m_fontRender;                            //フォント
	Vector3 m_moveSpeed;                                // 移動速度
	int JumpCount = 0;                                  // ジャンプ回数
	const int MaxJumpCount = 2;                         // 最大ジャンプ回数（1段ジャンプの場合は1、2段ジャンプの場合は2に設定）
	float SpeedBaika = 2.0f;                            // 移動速度の倍率
};

