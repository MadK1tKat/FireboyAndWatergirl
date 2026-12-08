#include "pch.h"
#include "Levers.h"

Levers::Levers(const ColorsObjects& color, const Vector2f& pos)
	: GameObject{ "Gameobject_Levers", 2, 12, Rectf(pos.x, pos.y, 0,0) },
	m_Pressed{ false }, m_Color{ color }, m_LeverAngle{0},
	m_CollisionLever{ m_Bounds.left, m_Bounds.bottom , 0, 0 },
	m_Collision{ m_Bounds.left + 6, m_Bounds.bottom ,0,0 }
{
	m_Bounds.width = m_pSprite->GetFrameWidth() * 0.7f;
	m_Bounds.height = m_pSprite->GetFrameHeight() * 0.7f;
	m_Collision.width = m_Bounds.width - 11;
	m_Collision.height = m_Bounds.height/2  -6;

	SetCollisionLever();
}

//Levers::~Levers()
//{
//}

void Levers::Draw() const
{
	GameObject::Draw(int(m_Color)*2 +1, m_LeverAngle);
	GameObject::Draw(int(m_Color)*2);
	
	//utils::SetColor(Color4f(0.f, 0.f, 1.f, 1.f));
	//utils::DrawRect(m_CollisionLever);
    
}
bool Levers::CheckLever() const
{
	return m_Pressed;
}
void Levers::Update(float elapsedSec, const Rectf& player1Bounds, const Rectf& player2Bounds, std::vector<std::vector<Vector2f>>& levelCollision)
{
	const float pushSpeed{ 80.f }; 
	const float maxAngle{ 90.f };
	const float pivotX{ m_Bounds.left + m_Bounds.width * 0.5f };
 
	const float dip{ sinf((m_LeverAngle / maxAngle) * 3.14159265f) };
	const float speedMul{ 1.f - 0.7f * dip };                

	const Rectf players[2]{ player1Bounds, player2Bounds };
	for (const Rectf& playerBounds : players)
	{
		if (utils::IsOverlapping(m_CollisionLever, playerBounds))
		{
			const float playerCenterX{ playerBounds.left + playerBounds.width * 0.5f };
			const float step{ pushSpeed * elapsedSec };

			if (playerCenterX < pivotX) 
			{ 
				m_LeverAngle -= step; 
				m_CollisionLever.left+=step* speedMul;
			}
			else { 
				m_LeverAngle += step; 
				m_CollisionLever.left-=step* speedMul;
			}
		}
	}

	if (m_LeverAngle > maxAngle) { m_LeverAngle = maxAngle; }
	else if (m_LeverAngle < 0.f) { m_LeverAngle = 0.f; }
	if (m_LeverAngle >= maxAngle) { m_Pressed = true; }
	else if (m_LeverAngle <= 0.f) { m_Pressed = false; }

	if (m_PlaceInVector >= 0 && m_PlaceInVector < int(levelCollision.size()))
	{
		levelCollision[m_PlaceInVector] = GetCollision();
	}

}

std::vector<Vector2f> Levers::GetCollisionBase() const
{
	return std::vector<Vector2f> {
			Vector2f(m_Collision.left, m_Collision.bottom),
			Vector2f(m_Collision.left + m_Collision.width, m_Collision.bottom),
			Vector2f(m_Collision.left + m_Collision.width, m_Collision.bottom + m_Collision.height),
			Vector2f(m_Collision.left, m_Collision.bottom + m_Collision.height)
	};
}
std::vector<Vector2f> Levers::GetCollision() const
{
	return std::vector<Vector2f> {
		Vector2f(m_CollisionLever.left, m_CollisionLever.bottom),
			Vector2f(m_CollisionLever.left + m_CollisionLever.width, m_CollisionLever.bottom),
			Vector2f(m_CollisionLever.left + m_CollisionLever.width, m_CollisionLever.bottom + m_CollisionLever.height),
			Vector2f(m_CollisionLever.left, m_CollisionLever.bottom + m_CollisionLever.height)
	};
}

void Levers::Reset()
{
	m_LeverAngle = 0.f;
	m_Pressed = false;
	SetCollisionLever();
}

void Levers::SetCollisionLever()
{
	m_CollisionLever.left = m_Bounds.left + m_Bounds.width * 0.7f;
	m_CollisionLever.bottom = m_Bounds.bottom + m_Bounds.height * 0.65f;
	m_CollisionLever.width = m_Bounds.width * 0.25f;
	m_CollisionLever.height = m_Bounds.height * 0.35f;
}
