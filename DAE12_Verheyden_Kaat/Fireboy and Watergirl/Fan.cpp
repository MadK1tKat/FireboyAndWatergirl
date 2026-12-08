#include "pch.h"
#include "Fan.h"
#include "Player.h"

//Texture* Fan::m_pImg;
//int Fan::m_NumOfFans;

Fan::Fan(Vector2f position)
	: GameObject("Fan_White", 1, 1, Rectf(position.x, position.y, 166*0.7f, 60 * 0.7f))
	, m_WindBounds{Rectf(position.x, position.y+40.f, 166 * 0.7f, 321)}
{
	/*m_NumOfFans++;
	if (m_pImg == nullptr)
	{
		m_pImg = new Texture{ "Fan_Wind.png" };
	}*/
	m_pImg = s_pSharedImg.lock();
	if (!m_pImg) {
		m_pImg = std::make_shared<Texture>("Fan_Wind.png");
		s_pSharedImg = m_pImg;
	}
}

//Fan::~Fan()
//{
//	m_NumOfFans--;
//	if (m_NumOfFans == 0)
//	{
//		delete m_pImg;
//	}
//}

void Fan::Draw() const
{
	GameObject::Draw();
	m_pImg->Draw(m_WindBounds);

	/*utils::DrawRect(m_Bounds);
	utils::DrawRect(m_WindBounds);*/
}

void Fan::Update(float elapsedSec, Player& player1, Player& player2)
{
	const float addWindVelocity{ 5.f };
	if (utils::IsOverlapping(m_WindBounds, player1.GetBounds()))
	{
		player1.AddWind(elapsedSec, addWindVelocity);
	}
	if (utils::IsOverlapping(m_WindBounds, player2.GetBounds()))
	{
		player2.AddWind(elapsedSec, addWindVelocity);
	}
}
