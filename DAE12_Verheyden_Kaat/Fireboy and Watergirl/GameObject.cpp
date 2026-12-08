#include "pch.h"
#include "GameObject.h"



GameObject::GameObject(std::string texturePath, int numCols, int numFrames, Rectf objectBounds, float numSecVisible, int startFrame )
	: m_pSprite { std::make_unique<Sprite>(texturePath, numCols, numFrames, numSecVisible, startFrame)} ,m_Bounds{ objectBounds }
	//: m_pSprite { new Sprite{ texturePath, numCols, numFrames, numSecVisible, startFrame }} ,m_Bounds{ objectBounds }
{
}

void GameObject::Draw() const
{
	m_pSprite->Draw(m_Bounds);
}
void GameObject::Draw(int numFrame) const 
{
	m_pSprite->Draw(m_Bounds, numFrame);
}
void GameObject::Draw(int numFrame, float angle) const
{
	m_pSprite->Draw(m_Bounds, numFrame, angle);
}

void GameObject::Update(float elapsedSec)
{
	m_pSprite->Update(elapsedSec);
}

/*GameObject::~GameObject()
{
	delete m_pSprite;
	m_pSprite = nullptr;
}*/
void GameObject::SetPosition(float newPositionX, float newPositionY)
{
	m_Bounds = Rectf(newPositionX, newPositionY, m_Bounds.width, m_Bounds.height);
}
void GameObject::SetPosition(const Vector2f& newPosition)
{
	SetPosition(newPosition.x, newPosition.y);
}