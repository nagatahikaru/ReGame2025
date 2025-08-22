#pragma once
class BackGround : public IGameObject
{
public:
	BackGround() {}
	~BackGround() {}
	bool Start() override;
	void Update() override;
	void Render(RenderContext& rc) override;
private:
	ModelRender m_modelRender; // モデルレンダラー
	PhysicsStaticObject m_physicsStaticObject;// 物理オブジェクト

};

