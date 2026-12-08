#pragma once
#include "GameObject.h"
#include "Player.h"

class Liquid final : public GameObject
{
public:
	enum class Size
	{
		small =1, big =2
	};
	explicit Liquid(const TypeObjects& type, const Vector2f& position, const Size& size);
	explicit Liquid(const Liquid& otherLiquid) = delete;
	Liquid& operator=(const Liquid& otherLiquid) = delete;
	explicit Liquid(Liquid&& otherLiquid) = delete;
	Liquid& operator=(Liquid&& otherLiquid) = delete;
	//virtual ~Liquid() override;

	virtual void Draw() const override;
	//virtual void Update(float elapsedSec) override;
	void Update(float elapsedSec,  Player& player1, Player& player2);
	
private:
	const TypeObjects m_Type{};
	const Size m_Size{};
	static const int m_AmountOfFrames{ 7 };
};

