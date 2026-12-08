#pragma once
#include "GameObject.h"
class Player;
class SoundEffect;

class Pickup final : public GameObject
{
public:
	explicit Pickup(const Vector2f& position, const TypeObjects& color);
	explicit Pickup(const Pickup& rhs) = delete;
	Pickup& operator=(const Pickup& rhs) = delete;
	explicit Pickup(Pickup&& rhs) = delete;
	Pickup& operator=(Pickup&& rhs) = delete;
	//virtual ~Pickup() override;
	
	virtual void Draw() const override;
	bool CheckPickedUp() const;
	void PickUp(const Player& player1, const Player& player2);
	void Reset();
private:
	bool m_PickedUp{ false };
	TypeObjects m_Color;
	static inline std::unique_ptr<SoundEffect> m_pPickupSound;
	//static int m_NumOfPickups;
};

