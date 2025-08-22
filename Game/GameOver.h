#pragma once
#include "sound/SoundSource.h"

class GameOver : public IGameObject
{
public:
	GameOver() {}
	~GameOver();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	SpriteRender spriteRender;
	SoundSource* m_gameOverBGM = nullptr; // ƒQ[ƒ€ƒNƒŠƒA‚ÌBGM

};
