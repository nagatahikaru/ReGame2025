#pragma once

class Player;
class BackGround;
class GameCamera;
class Item;
class GameOver;
class GameClear;
class sound;


class Game : public IGameObject
{
public:
	Game() {}
	~Game();
	bool Start() override;
	void Update();
	void Render(RenderContext& rc);

	Player* m_player = nullptr;        // プレイヤーオブジェクト
	BackGround* m_backGround = nullptr;// 背景オブジェクト
	GameCamera* m_gamecamera = nullptr;// カメラオブジェクト
	Item* m_item = nullptr;            //アイテムオブジェクト
	GameOver* m_gameOver = nullptr;    // ゲームオーバーオブジェクト
	GameClear* m_gameClear = nullptr;  // ゲームクリアオブジェクト
	SoundSource* m_gameBGM = nullptr;  //ゲーム中のBGM
	std::vector<Item*> m_items;        // アイテムのリスト
	SkyCube* m_skyCube = nullptr;      // スカイクラスのインスタンス
};

