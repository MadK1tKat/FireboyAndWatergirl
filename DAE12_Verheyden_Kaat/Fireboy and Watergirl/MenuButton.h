#pragma once
#include "GameObject.h"

class MenuButton final
{
public:
	explicit MenuButton(const Vector2f& position, float width, float height, int numFrame);
	explicit MenuButton(const MenuButton& rhs) = delete;
	MenuButton& operator=(const MenuButton& rhs) = delete;
	explicit MenuButton(MenuButton&& rhs) = delete;
	MenuButton& operator=(MenuButton&& rhs) = delete;
	//~MenuButton();

	void Draw() const;
	void MouseClick(const Vector2f& mousePosition);
	bool MouseInButton(const Vector2f& mousePosition)const;
	bool CheckClicked() const;
	void ResetButton();
private:
	bool m_Clicked{ false };
	//static Texture* m_pTexture;
	static inline std::shared_ptr<Texture> m_pTexture;
	//static int m_NumberOfButtons;
	Rectf m_Bounds{};
	Rectf m_ScrRect{};
};

