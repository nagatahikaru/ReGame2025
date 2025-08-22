#pragma once

class Player;

class Item :public IGameObject
{
	public:
	Item() {}
	~Item() {}
	bool Start() override;
	void Update() override;
	void Rotation(); // アイテムの回転処理
	void Render(RenderContext& rc) override;
	Vector3 GetPostion() const
	{
		return m_position; // アイテムの位置を取得
	}


	Player* m_player = nullptr;// プレイヤーオブジェクトへのポインタ
	ModelRender m_modelRender; // アイテムのモデルレンダラー
	Vector3 m_position;        // アイテムの位置
	Quaternion m_rotation;     // アイテムの回転
	Vector3 m_firstPosition; // アイテムの初期位置
};

