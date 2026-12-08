#pragma once
#include "GameObject.h"

class Levers final : public GameObject
{
public:
	explicit Levers(const ColorsObjects& color, const Vector2f& position);
	explicit Levers(const Levers& rhs) = delete;
	Levers& operator=(const Levers& rhs) = delete;
	explicit Levers(Levers&& rhs) = delete;
	Levers& operator=(Levers&& rhs) = delete;
	//virtual ~Levers() override;

	virtual void Draw()const override;
	void Update(float elapsedSec, const Rectf& m_Player1Bounds, const Rectf& m_Player2Bounds, std::vector<std::vector<Vector2f>>& levelCollision);

	bool CheckLever() const;
	std::vector<Vector2f> GetCollision() const;
	std::vector<Vector2f> GetCollisionBase() const;
	void SetPlaceInVector(const int placeInVector) { m_PlaceInVector = placeInVector; }
	int GetPlaceInVector() const { return m_PlaceInVector; }
	void Reset();
private:
	ColorsObjects m_Color{};
	bool m_Pressed{false};
	float m_LeverAngle{};
	Rectf m_Collision{}, m_CollisionLever{};
	int m_PlaceInVector{-1};

	void SetCollisionLever();
};

