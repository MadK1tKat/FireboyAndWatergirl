#pragma once
#include <memory>
class Texture;
class Player;
class Sprite;
class SoundEffect;

class FinalDoors final
{
public:
	FinalDoors(Vector2f posFireDoor, Vector2f posWaterDoor);
	FinalDoors(const FinalDoors& other) = delete;
	FinalDoors& operator=(const FinalDoors& other) = delete;
	FinalDoors(FinalDoors&& other) = delete;
	FinalDoors& operator=(FinalDoors&& other) = delete;
	//~FinalDoors();

	void Draw() const;
	void SetPosition(const Vector2f& positionFire, const Vector2f& positionWater);
	void Update(float elapsedSec, Player& watergirl, Player& fireboy, bool& win);
	void Reset();

private:
	static inline std::weak_ptr<Texture> s_pSharedImg; 
	std::shared_ptr<Texture> m_pImg;
	Vector2f m_PositionFire{}, m_PositionWater{};
	static int m_NumOfDoors;
	float m_FrameWidth{}, m_FrameHeight{};
	float m_DoorOpeningFire{}, m_DoorOpeningWater{};
	bool m_EndSequence{false};
	std::unique_ptr<Sprite> m_pSpriteWater;
	std::unique_ptr<Sprite> m_pSpriteFire;
	int m_WaitCounterEnd{0};
	//static SoundEffect* m_pDoorSound;
	static inline std::unique_ptr<SoundEffect> m_pDoorSound;
};

