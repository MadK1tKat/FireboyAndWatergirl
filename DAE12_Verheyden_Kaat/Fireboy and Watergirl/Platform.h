#pragma once
#include "GameObject.h"
class SoundEffect;


class Platform final : public GameObject 
{
public:
	enum class Orient
	{
		vertical, horizontal
	};
	explicit Platform(const Orient& orientation , const ColorsObjects& color, const Vector2f& pos, const Vector2f& endPos, const bool hasButton);
	explicit Platform(const Platform& rhs) = delete;
	Platform& operator=(const Platform& rhs) = delete;
	explicit Platform(Platform&& rhs) = delete;
	Platform& operator=(Platform&& rhs) = delete;
	//virtual ~Platform() override;

	virtual void Draw() const override;
	void Update(float elapsedSec, bool pressed, std::vector<std::vector<Vector2f>>& vector);
	
	std::vector<Vector2f> GetCollision() const ;
	void SetPlaceInVector(const int placeInVector) { m_PlaceInVector = placeInVector; }
	int GetPlaceInVector() const { return m_PlaceInVector; }
	void Reset(std::vector<std::vector<Vector2f>>& levelCollision);
private:
	const ColorsObjects m_Color{};
	const Vector2f m_StartPosition{}, m_EndPosition{};
	Rectf m_Collision{};
	int m_PlaceInVector{-1};
	//static int m_NumOfPlatform;

	static inline std::unique_ptr<SoundEffect> m_pPlatformSound;
	
	bool m_IsMoving{ false };
	const Orient m_Orient{};
	const bool m_HasButton{};

	const bool m_Debug{ false };
};

