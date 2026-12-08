#include "pch.h"
#include "Pickup.h"
#include "SoundEffect.h"
#include "Player.h"

//int Pickup::m_NumOfPickups{};
//SoundEffect* Pickup::m_pPickupSound{};

Pickup::Pickup(const Vector2f& position, const TypeObjects& color) //const std::string& path)
	: GameObject{ "Gameobject_Diamonds", 3,3, Rectf(position.x, position.y,0,0)}, 
	m_PickedUp{false},
	m_Color{ color }
{
	float multiplier{ 0.7f };
	m_Bounds.width = m_pSprite->GetFrameWidth()* multiplier;
	m_Bounds.height = m_pSprite->GetFrameHeight()* multiplier;

	/*m_NumOfPickups++;
	if (m_pPickupSound == nullptr)
	{
		m_pPickupSound = new SoundEffect{ "Sounds/SE_Diamond_Pickup.wav" };
		m_pPickupSound->SetVolume(20);
	}*/
	if (!m_pPickupSound)
	{
		m_pPickupSound = std::make_unique<SoundEffect>("Sounds/SE_Diamond_Pickup.wav");
	}
}
//Pickup::~Pickup()
//{
//	m_NumOfPickups--;
//	if (m_NumOfPickups == 0)
//	{
//		delete m_pPickupSound;
//	}
//	
//}

void Pickup::Draw() const
{
	if (!m_PickedUp) {
		GameObject::Draw(static_cast<int>(m_Color));
	}
	
}
bool Pickup::CheckPickedUp() const
{
	return m_PickedUp;
}
void Pickup::PickUp(const Player& player1, const Player& player2)
{
	if (!m_PickedUp) {
		if (utils::IsOverlapping(m_Bounds, player1.GetBounds()))
		{
			if (player1.GetType() == m_Color )
			{
				m_PickedUp = true;
				m_pPickupSound->Play(0);
			}
		}
		if (utils::IsOverlapping(m_Bounds, player2.GetBounds()))
		{
			if (player2.GetType() == m_Color )
			{
				m_PickedUp = true;
				m_pPickupSound->Play(0);
			}
		}
	}
}
void Pickup::Reset()
{
	m_PickedUp = false;
}
