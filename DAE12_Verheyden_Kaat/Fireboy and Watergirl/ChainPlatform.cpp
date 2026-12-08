#include "pch.h"
#include "ChainPlatform.h"
#include "Player.h"
#include "Texture.h"
#include <iostream>

//Texture* ChainPlatform::m_pImg;
//int ChainPlatform::m_NumOfPlatform;
const float ChainPlatform::m_Size{0.6f};
const float ChainPlatform::m_HeightPlatform{193};
const float ChainPlatform::m_WidthPlatform{25};

ChainPlatform::ChainPlatform(const Vector2f& position)
	: m_Position{ position }
	, m_BoundsChain{ Rectf{position.x , position.y , 0, 0} }
{
	/*m_NumOfPlatform++;
	if (m_pImg == nullptr)
	{
		m_pImg = new Texture{"GameObject_ChainPlatform.png"};
	}*/
	m_pImg = s_pSharedImg.lock();
	if (!m_pImg) {
		m_pImg = std::make_shared<Texture>("GameObject_Doors.png");
		s_pSharedImg = m_pImg;
	}
	m_BoundsChain.width = (m_pImg->GetWidth() - m_WidthPlatform)* m_Size;
	m_BoundsChain.left += (m_HeightPlatform *0.5f) * m_Size;
	m_BoundsChain.left -= (m_pImg->GetWidth() - m_WidthPlatform) * m_Size * 0.5f;
	m_BoundsChain.height = m_pImg->GetHeight()* m_Size;


	m_BoundsPlatform = Rectf{ position.x, position.y, m_WidthPlatform *m_Size, m_HeightPlatform * m_Size };
	m_Collision.push_back(Vector2f{ position.x, position.y});
	m_Collision.push_back(Vector2f{ position.x + m_BoundsPlatform.height, position.y});
	m_Collision.push_back(Vector2f{ position.x + m_BoundsPlatform.height, position.y + m_BoundsPlatform.width });
	m_Collision.push_back(Vector2f{ position.x, position.y + m_BoundsPlatform.width });
}
//ChainPlatform::~ChainPlatform()
//{
//	m_NumOfPlatform--;
//	if (m_NumOfPlatform == 0)
//	{
//		delete m_pImg;
//	}
//}
void ChainPlatform::Reset()
{
	m_RotationDegrees = 0;
	m_Collision[0] = (Vector2f{ m_Position.x, m_Position.y });
	m_Collision[1] = (Vector2f{ m_Position.x + m_BoundsPlatform.height, m_Position.y });
	m_Collision[2] = (Vector2f{ m_Position.x + m_BoundsPlatform.height, m_Position.y + m_BoundsPlatform.width });
	m_Collision[3] = (Vector2f{ m_Position.x, m_Position.y + m_BoundsPlatform.width });
}

void ChainPlatform::Draw()const
{
	Rectf srcRectChain{ 0,0, m_pImg->GetWidth() - m_WidthPlatform - 1, m_pImg->GetHeight() };
	Rectf srcRectPlatform{ m_pImg->GetWidth()- m_WidthPlatform , 0 , m_WidthPlatform, m_HeightPlatform };//195

	const float width{ m_BoundsPlatform.width };   
	const float height{ m_BoundsPlatform.height }; 
	glPushMatrix();
	{
		glTranslatef(m_BoundsPlatform.left + height * 0.5f, m_BoundsPlatform.bottom + width * 0.5f, 0.f);

		glRotatef(90.f + m_RotationDegrees, 0.f, 0.f, 1.f);

		glTranslatef(-width * 0.5f, -height * 0.5f, 0.f);

		m_pImg->Draw(Rectf(0, 0, width, height), srcRectPlatform);
	}
	glPopMatrix();

	m_pImg->Draw(m_BoundsChain, srcRectChain);

	if (m_Debug) {
		utils::SetColor(Color4f{ 1.f,0.f,0.f,1.f });
		utils::DrawRect(m_BoundsPlatform);
		utils::DrawLine(GetTopCollision1(), GetTopCollision2(), 5.f);
		const float widthTopPlatform{  GetTopCollision2().x - GetTopCollision1().x };
		const float middlePointPlatform{  GetTopCollision1().x + widthTopPlatform *0.5f};
		utils::DrawPoint(middlePointPlatform, GetTopCollision1().y, 10.f);
	}
}
void ChainPlatform::Update(float elapsedSec, const Player& player1, const Player& player2, std::vector<std::vector<Vector2f>>& levelCollision)
{
	const Player* players[2]{ &player1, &player2 };
	for (const Player* player : players)
	{
		const Rectf playerBounds{ player->GetBounds() };
		const float playerMiddle{ playerBounds.left+ playerBounds.width*0.5f};
		const float platformWidthTop{ GetTopCollision2().x - GetTopCollision1().x };
		const float platformMiddle{ GetTopCollision1().x + platformWidthTop * 0.5f };
		
		const Vector2f endPointTopPlatform{ GetTopCollision2().x,  GetTopCollision2().y + 1}; 
		const Vector2f startPointTopPlatform{ GetTopCollision1().x,  GetTopCollision1().y + 1};

		if (utils::IsOverlapping(startPointTopPlatform, endPointTopPlatform, playerBounds))
		{
			const float multiplier{ 0.9f };
			const float playerVelocity{ player->GetDownVelocity()*.5f *elapsedSec};
			if (playerMiddle > platformMiddle + 10)
			{
				m_RotationDegrees -= (playerMiddle - platformMiddle)* multiplier * elapsedSec + playerVelocity;
				//std::cout << "on platform: right side" << m_RotationDegrees<<"\n";
			} 
			else if ((platformMiddle - 10) > playerMiddle)
			{
				m_RotationDegrees += (platformMiddle - playerMiddle)* multiplier * elapsedSec + playerVelocity;
				//std::cout << "on platform: left side" << m_RotationDegrees << "\n";
			}
		}
	}
	
	const float width{ m_BoundsPlatform.width };
	const float height{ m_BoundsPlatform.height };

	const float centreX{ m_BoundsPlatform.left + height * 0.5f };
	const float centreY{ m_BoundsPlatform.bottom + width * 0.5f };

	const Vector2f baseCornersFromCentre[4]{
		Vector2f{ -height * 0.5f, -width * 0.5f }, 
		Vector2f{  height * 0.5f, -width * 0.5f },
		Vector2f{  height * 0.5f,  width * 0.5f }, 
		Vector2f{ -height * 0.5f,  width * 0.5f }
	};

	const float pi{ 3.14159265f };
	const float angleRad{ m_RotationDegrees * pi / 180.f }; 
	const float cosA{ cosf(angleRad) };
	const float sinA{ sinf(angleRad) };

	//COMPLICATED MATH:
	for (int i{ 0 }; i < 4; ++i)
	{
		const float relativeXfromCenter{ baseCornersFromCentre[i].x };
		const float relativeYfromCenter{ baseCornersFromCentre[i].y };
		m_Collision[i] = Vector2f{
			centreX + relativeXfromCenter * cosA - relativeYfromCenter * sinA,
			centreY + relativeXfromCenter * sinA + relativeYfromCenter * cosA
		};
	}

	if (m_PlaceInVector >= 0 && m_PlaceInVector < int(levelCollision.size()))
	{
		levelCollision[m_PlaceInVector] = GetCollision();
	}
}

std::vector<Vector2f> ChainPlatform::GetCollision() const
{
	return m_Collision;
}

Vector2f ChainPlatform::GetTopCollision1() const
{
	return m_Collision[3];
}

Vector2f ChainPlatform::GetTopCollision2() const
{
	return m_Collision[2];
}
