#pragma once

class Load;

class Title : public IGameObject
{
	public:
	Title() {}
	~Title();
	bool Start() override;
	void Update() override;
	void Font();
	void Render(RenderContext& rc) override;

	Load* lora;
	SpriteRender spriteRender;
	SoundSource* m_titleBGM = nullptr; // タイトル画面のBGM
	FontRender m_fontRender;//フォントレンダー
	float m_alpha = 1.0f;// 現在の透明度
	bool m_fadeIn = false;//
	
};

