#pragma once
#include "GameObject.h"
class Player;

class PhysicsCube final : public GameObject
{
public:
    explicit PhysicsCube(const Vector2f& position);
    explicit PhysicsCube(const PhysicsCube&) = delete;
    PhysicsCube& operator=(const PhysicsCube&) = delete;
    explicit PhysicsCube(PhysicsCube&&) = delete;
    PhysicsCube& operator=(PhysicsCube&&) = delete;
    virtual ~PhysicsCube() override;

    void Update(float elapsedSec, Player& player1, Player& player2, std::vector<std::vector<Vector2f>>& levelCollision);

    std::vector<Vector2f> GetCollision() const;
    void SetPlaceInVector(const int placeInVector) { m_PlaceInVector = placeInVector; }
    int GetPlaceInVector() const { return m_PlaceInVector; }
    void Reset();

private:
    Vector2f m_StartPosition{};
    Vector2f m_Velocity{};
    int m_PlaceInVector{ -1 };
    bool m_IsGrounded{ false };

    const float m_PushSpeed{ 120.f };
    const float m_Gravity{ 1200.f };
    const float m_Friction{ 350.f };

    void HandlePush(const Player& player1, const Player& player2);
    void ApplyFriction(float elapsedSec);
    void MoveHorizontal(float elapsedSec, const std::vector<std::vector<Vector2f>>& level);
    void MoveVertical(float elapsedSec, const std::vector<std::vector<Vector2f>>& level);
};
