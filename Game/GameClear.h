#pragma once
#include "sound/SoundSource.h"

class GameClear : public IGameObject
{
	public:
	GameClear() {}
	~GameClear();
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;

	SpriteRender spriteRender;
	SoundSource* m_gameClearBGM = nullptr; // ƒQ[ƒ€ƒNƒŠƒA‚ÌBGM

};

