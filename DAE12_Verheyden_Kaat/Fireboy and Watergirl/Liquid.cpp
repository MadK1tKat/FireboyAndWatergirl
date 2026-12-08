#include "pch.h"
#include "Liquid.h"

Liquid::Liquid(const TypeObjects& type, const Vector2f& pos, const Size& size)
	: GameObject{ "Gameobject_Liquid", 7,21, Rectf(pos.x, pos.y, 0,0), 0.5f, static_cast<int>(type)*7 }
	, m_Type{ type } , m_Size{ size }
{
	const float sizeImg{ 0.8f };
	float scale{1.05f};
	if (m_Size == Size::small) { scale = 1.2f; }
	m_Bounds.width = m_pSprite->GetFrameWidth() * sizeImg*scale;
	m_Bounds.height = m_pSprite->GetFrameHeight() * sizeImg;
}

//Liquid::~Liquid()
//{
//}

void Liquid::Draw() const
{
	const int repeat{ int(m_Size) * 2 };
	for (size_t i{ 0 }; i < repeat; i++)
	{
		const Rectf newBounds{ Rectf(m_Bounds.left + m_Bounds.width * i, m_Bounds.bottom, m_Bounds.width, m_Bounds.height) };
		m_pSprite->Draw(newBounds);
	}
}
void Liquid::Update(float elapsedSec, Player& player1, Player& player2)
{
	const int repeat{ int(m_Size) * 2 };
	const int smaller{8};
	const Rectf bounds{ m_Bounds.left+ smaller, m_Bounds.bottom+ smaller, m_Bounds.width* repeat - smaller*2, m_Bounds.height - smaller*2 };

	if (utils::IsOverlapping(bounds, player1.GetBounds()))
	{
		if (player1.GetType() != m_Type)
		{
			player1.Dies();
		}
	}
	if (utils::IsOverlapping(bounds, player2.GetBounds()))
	{
		if(player2.GetType() != m_Type)
		{
			player2.Dies();
		}
	}

	m_pSprite->Update(elapsedSec, m_AmountOfFrames);
}

