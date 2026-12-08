#pragma once
#include "GameObject.h"
#include <array>
class SoundEffect;
class vector;

class Player final : public GameObject
{
public:
	enum class AnimationState
	{
		none, down, left, right, up
	};

	enum class MovementState
	{
		none, left, right, jump
	};

	explicit Player(const std::string& namePlayer, const Vector2f& position);
	explicit Player(const Player& otherPlayer) = delete; 
	Player& operator=(const Player& otherPlayer) = delete;
	explicit Player(Player&& other) = delete;
	Player& operator=(Player&& other) = delete;
	virtual ~Player() override;

	virtual void Draw()const override;
	void Draw(float posX, float posY) const;
	//virtual void Update() override;
	void Update(float elapsedSec, const std::vector<std::vector<Vector2f>>& groundVertices);
	void UpdateMenu(float elapsedSec);
	
	bool IsGrounded() const;
	void SetMovementState(const MovementState& state);
	void HandleMovement(float elapsedSec, int level);
	
	Vector2f GetPosition() const;
	void SetPositionDebug(const Vector2f& newPosition);
	
	Rectf GetBounds() const;
	TypeObjects GetType() const;
	void Dies();
	void ResetLife();
	bool IsAlive() const;
	void EndSequence();
	
	void AddWind(float elapsedSec, float windVelocity);
	float GetDownVelocity() const;
private:
	
	Vector2f m_Velocity{};
	//const float m_Speed{ 160.f };				//constexpr == implicitly const //static == shared by all players, not one copy each
	static constexpr float s_Speed{ 160.f };	//constexpr == constant expression > guarantees the value is known at compile time and implies const
	bool m_IsGrounded{false};
	int m_NumFramesHead{};
	int m_NumColsHead{};

	static constexpr int s_BodyCols{ 9 };   
	static constexpr int s_BodyRows{ 1 };
	static constexpr int s_BodyFrames{ 9 };
	static constexpr int s_DrawScale{ 3 };

	MovementState m_MovementState{ MovementState::none };
	AnimationState m_AnimationState{ AnimationState::none };

	TypeObjects m_Color{};
	Sprite* m_pSpriteHead{};
	Rectf m_BoundsHead{};
	int m_HeadGap{24};
	int m_LeftHeadGap{25};
	bool m_Jumping{ false };
	
	bool m_Alive{ true };
	bool m_Debug{ false };
	bool m_EndSequence{ };

	std::vector<SoundEffect*> m_SoundEffects;
	//std::array<SoundEffect*, 3> m_SoundEffects{ new SoundEffect{ "Sounds/SE_Jump_fb.mp3" } , new SoundEffect{ "Sounds/SE_Jump_wg.mp3" }, new SoundEffect{ "Sounds/SE_Death.wav" } };
	enum SoundIndex {
		jumpFireSound = 0,    
		jumpWaterSound = 1,   
		deathSound = 2        
	};
	static constexpr int s_SoundVolume{ 20 };
	
	void CollisionUpdate(float elapsedSec, const std::vector<std::vector<Vector2f>>& groundVertices);
	void UpdateAnimations(float elapsedSec);
};

