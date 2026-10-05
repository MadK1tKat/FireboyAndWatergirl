#include "pch.h"
#include "Button.h"

Button::Button(const ColorsObjects& color, const Vector2f& pos) //, Vector2f posPlaform
	: GameObject{ "Gameobject_Buttons", 6,6, Rectf(pos.x, pos.y, 0,0)},
	m_Color{ color }
{
	float multiplier{ 0.55f };
	m_Bounds.width = m_pSprite->GetFrameWidth() * multiplier*1.18f;
	m_Bounds.height = m_pSprite->GetFrameHeight() * multiplier;
}

Button::~Button()
{
}

void Button::Draw()const
{
	if (!m_Pressed) {
		GameObject::Draw(int(m_Color));
	}
}
void Button::Update(const Rectf& m_Player1Bounds, const Rectf& m_Player2Bounds)
{
	if (!m_Pressed) {
		if (utils::IsOverlapping(m_Bounds, m_Player1Bounds) || utils::IsOverlapping(m_Bounds, m_Player2Bounds))	
		{
			m_Pressed = true;
		}
	}
	else if(m_Pressed) {
		if (!utils::IsOverlapping(m_Bounds, m_Player1Bounds) && !utils::IsOverlapping(m_Bounds, m_Player2Bounds))	
		{
			m_Pressed = false;
		}
	}
}
void Button::UpdateButton()
{
	m_Pressed = !m_Pressed;
}
bool Button::CheckButton() const
{
	return m_Pressed;
}
void Button::Reset()
{
	m_Pressed = false;
}

