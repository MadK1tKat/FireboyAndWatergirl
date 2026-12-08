#pragma once
class Player;
class Texture;
#include <vector>
#include <memory>

class ChainPlatform final
{
public:
	explicit ChainPlatform(const Vector2f& position);
	explicit ChainPlatform(const ChainPlatform& rhs) = delete;
	ChainPlatform& operator=(const ChainPlatform& rhs) = delete;
	explicit ChainPlatform(ChainPlatform&& rhs) = delete;
	ChainPlatform& operator=(ChainPlatform&& rhs) = delete;
	//~ChainPlatform();


	void Draw() const;
	void Update(float elapsedSec, const Player& player1, const Player& player2, std::vector<std::vector<Vector2f>>& levelCollision);

	std::vector<Vector2f> GetCollision() const;
	void SetPlaceInVector(const int placeInVector) { m_PlaceInVector = placeInVector; }
	int GetPlaceInVector() const { return m_PlaceInVector; }
	void Reset();

private:
	//static Texture* m_pImg;
	static inline std::weak_ptr<Texture> s_pSharedImg;
	std::shared_ptr<Texture> m_pImg;
	//static int m_NumOfPlatform;
	Vector2f m_Position{};

	Rectf m_BoundsChain{};
	Rectf m_BoundsPlatform{};
	static const float m_Size;
	static const float m_HeightPlatform;
	static const float m_WidthPlatform;

	float m_RotationDegrees{};
	const bool m_Debug{false};

	int m_PlaceInVector{};
	std::vector<Vector2f> m_Collision{};
	
	Vector2f GetTopCollision1() const;
	Vector2f GetTopCollision2() const;
};

