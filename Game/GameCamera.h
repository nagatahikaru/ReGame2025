#pragma once

class Player;

class GameCamera : public IGameObject
{
public:
	GameCamera(){}
	~GameCamera() {}
	bool Start();
	void Update();

	
	Player* BattleCharacter;//プレイヤー
	Vector3 m_toCameraPos;//注視点から支店に向かうベクトル


};

