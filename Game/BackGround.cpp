#include "stdafx.h"
#include "BackGround.h"



bool BackGround::Start()
{
	m_modelRender.Init("Assets/modelData/stage/stage.tkm");
	m_modelRender.SetPosition(Vector3(0.0f, 0.0f, 0.0f));
	m_physicsStaticObject.CreateFromModel(m_modelRender.GetModel(), m_modelRender.GetModel().GetWorldMatrix());//モデルから静的な物理オブジェクトを生成

	
	return true;
}
void BackGround::Update()
{
	m_modelRender.Update();
}
void BackGround::Render(RenderContext& rc)
{
	m_modelRender.Draw(rc);
}