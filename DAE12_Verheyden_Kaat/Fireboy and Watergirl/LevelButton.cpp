#include "pch.h"
#include "LevelButton.h"
LevelButton::LevelButton(const Vector2f& position, const LevelIcon& icon)
	: GameObject{ "Button_Gems", 2, 2, Rectf(position.x - (61.f*0.6f)/ 2,position.y - (70.f * 0.6f) / 2, (61.f * 0.6f), (70.f * 0.6f)) }
{										//widthImg{61.f}, heightImg{70.f}

}

LevelButton::~LevelButton()
{
}

void LevelButton::Draw(float x, float y) const
{
	const int size{ 4 };
	m_pSprite->Draw(Rectf(x- m_Bounds.width*0.5f*size, y - m_Bounds.height*0.5f*size,m_Bounds.width*size, m_Bounds.height*size), m_Completed);
}

void LevelButton::Update(float elapsedSec)
{
	const float timerMax{ 0.5f };
	m_Timer+=elapsedSec;
	if (m_Timer >= timerMax)
	{
		SetLevelCompleted();
		m_Timer = 0;
	}
	
}

void LevelButton::Draw() const
{
	GameObject::Draw(m_Completed);
}


bool LevelButton::MouseInButton(const Vector2f& mousePosition) const
{
	if (utils::IsPointInRect(mousePosition, m_Bounds))
	{
		return true;
	}
	return false;
}
bool LevelButton::CheckClicked()const
{
	return m_Clicked;
}
void LevelButton::MouseClick(const Vector2f& mousePosition)
{
	if (utils::IsPointInRect(mousePosition, m_Bounds))
	{
		m_Clicked = true;
	}
}
void LevelButton::ResetButton()
{
	m_Clicked = false;
}

void LevelButton::SetLevelCompleted()
{
	m_Completed = true;
}


