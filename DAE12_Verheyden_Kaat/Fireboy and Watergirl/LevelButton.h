#pragma once
#include "GameObject.h"

class LevelButton final : public GameObject
{
public:
	enum class LevelIcon
	{
		hexagon, diamond, triangle
	};

	explicit LevelButton(const Vector2f& position, const LevelIcon& icon);
	explicit LevelButton(const LevelButton& other) = delete;
	LevelButton& operator=(const LevelButton& other) = delete;		
	explicit LevelButton(LevelButton&& other) = delete;
	LevelButton& operator=(LevelButton&& other) = delete;			
	virtual ~LevelButton() override;


	virtual void Draw() const override;
	void Draw(float positionX, float positionY) const;
	virtual void Update(float elapsedSec) override;
	void MouseClick(const Vector2f& mousePosition);
	bool MouseInButton(const Vector2f& mousePosition) const;
	bool CheckClicked() const;
	void ResetButton();

	void SetLevelCompleted();
private:
	bool m_Clicked{ false };
	bool m_Completed{ false };

	float m_Timer{0.f};
};

