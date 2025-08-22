#pragma once
class Load : public IGameObject
{
	public:
	Load() {}
	~Load() {}
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;


	SpriteRender spriteRender;        // スプライトレンダラー
	SpriteRender m_LoadingSprite;     // ロード画面のスプライト
	SpriteRender m_unitySpriteRender; // Unityのロゴスプライト
	SpriteRender m_unity1SpriteRender;// Unityのロゴスプライト（1フレーム目）
	SoundSource* m_loadBGM = nullptr; // ロード画面のBGM
	bool m_showUnity = false;         // Unityのロゴを表示するかどうか
	float m_Loadtimer = 0.0f;         // ロード時間のタイマー
};

