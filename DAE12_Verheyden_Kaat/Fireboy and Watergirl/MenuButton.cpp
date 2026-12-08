#include "pch.h"
#include "MenuButton.h"
#include <utils.h>
//Texture* MenuButton::m_pTexture{};
//int MenuButton::m_NumberOfButtons{};

MenuButton::MenuButton(const Vector2f& position, float width, float height, int numFrame)
	: m_Bounds {position.x - width/2, position.y - height/2, width, height}
{
	/*m_NumberOfButtons++;
	if (m_pTexture == nullptr)
	{
		m_pTexture = new Texture{ "Menu_Buttons_Text.png" };
	}*/
	if (!m_pTexture)
	{
		m_pTexture = std::make_shared<Texture>("Menu_Buttons_Text.png");
	}

	const int cols{3}, rows{ 5 };
	const float frameWidth{ m_pTexture->GetWidth() / cols };
	const float frameHeight{ m_pTexture->GetHeight() / rows };

	const int GetRow{ numFrame / cols };
	const int GetColumn{ numFrame % cols };

	int multiplierBack{1};
	if (numFrame == 11)
	{
		multiplierBack = 2;
		m_Bounds.height *= 2;
	}

	m_ScrRect = Rectf(GetColumn * frameWidth, GetRow * frameHeight, frameWidth, frameHeight* multiplierBack);
}

//MenuButton::~MenuButton()
//{
//	m_NumberOfButtons--;
//	if (m_NumberOfButtons == 0)
//	{
//		delete m_pTexture;
//		m_pTexture = nullptr;
//	}
//}

void MenuButton::Draw() const
{
	m_pTexture->Draw(m_Bounds, m_ScrRect);

	if (m_Clicked)
	{
		utils::SetColor(Color4f(0.5f, 0.5f, 0.5f, 0.55f));
		utils::FillRect(m_Bounds);
	}
}

bool MenuButton::MouseInButton(const Vector2f& mousePosition) const
{
	if (utils::IsPointInRect(mousePosition, m_Bounds))
	{
		return true;
	}
	return false;
}
bool MenuButton::CheckClicked()const
{
	return m_Clicked;
}
void MenuButton::MouseClick(const Vector2f& mousePosition)
{
	if (utils::IsPointInRect(mousePosition, m_Bounds))
	{
		m_Clicked = !m_Clicked;
	}
}
void MenuButton::ResetButton()
{
	m_Clicked = false;
}

