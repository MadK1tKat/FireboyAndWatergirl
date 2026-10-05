#pragma once
#include "GameObject.h"


class Button final : public GameObject
{
public:

	explicit Button(const ColorsObjects& color, const Vector2f& position);
	explicit Button(const Button& rhs) = delete;
	Button& operator=(const Button& rhs) = delete;
	explicit Button(Button&& rhs) = delete;
	Button& operator=(Button&& rhs) = delete;
	virtual ~Button() override;


	virtual void Draw() const override;
	void UpdateButton();
	bool CheckButton()const;
	void Update(const Rectf& player1Bounds, const Rectf& player2Bounds);
	void Reset();

	
private:
	bool m_Pressed{false};
	//Platform m_platform{};
	ColorsObjects m_Color{};
};

