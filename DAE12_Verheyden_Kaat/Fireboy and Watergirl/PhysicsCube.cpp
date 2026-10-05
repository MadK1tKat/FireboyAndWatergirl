#include "pch.h"
#include "PhysicsCube.h"
#include "Player.h"
#include <iostream>

PhysicsCube::PhysicsCube(const Vector2f& position)
    : GameObject{ "Cube", 1, 1, Rectf(position.x, position.y, 0, 0) }
    , m_StartPosition{ position }
{
    const float size{ 0.7f };
    m_Bounds.width = m_pSprite->GetFrameWidth() * size;
    m_Bounds.height = m_pSprite->GetFrameHeight() * size;
}

PhysicsCube::~PhysicsCube()
{
}

std::vector<Vector2f> PhysicsCube::GetCollision() const
{
    return std::vector<Vector2f>
    {
        Vector2f(m_Bounds.left, m_Bounds.bottom),
            Vector2f(m_Bounds.left + m_Bounds.width, m_Bounds.bottom),
            Vector2f(m_Bounds.left + m_Bounds.width, m_Bounds.bottom + m_Bounds.height),
            Vector2f(m_Bounds.left, m_Bounds.bottom + m_Bounds.height)
    };
}

void PhysicsCube::Reset()
{
    m_Bounds.left = m_StartPosition.x;
    m_Bounds.bottom = m_StartPosition.y;
    m_Velocity = Vector2f{};
    m_IsGrounded = false;
}

void PhysicsCube::Update(float elapsedSec, Player& player1, Player& player2, std::vector<std::vector<Vector2f>>& level)
{
    if (m_IsGrounded)
    {
        HandlePush(player1, player2);
        ApplyFriction(elapsedSec);
    }
    m_Velocity.y -= m_Gravity * elapsedSec;

    MoveHorizontal(elapsedSec, level);
    MoveVertical(elapsedSec, level);


    if (m_PlaceInVector >= 0 && m_PlaceInVector < int(level.size()))
    {
        level[m_PlaceInVector] = GetCollision();
    }
}

void PhysicsCube::HandlePush(const Player& player1,const Player& player2)
{
    const Player* players[2]{ &player1, &player2 };
    for (const Player* player : players)
    {
        const Rectf playerBounds{ player->GetBounds() };
        if (utils::IsOverlapping(m_Bounds, playerBounds))
        {
            const float playerCenterX{ playerBounds.left + playerBounds.width / 2.f };
            const float cubeCenterX{ m_Bounds.left + m_Bounds.width / 2.f };

            if (playerCenterX < cubeCenterX && m_Velocity.x < m_PushSpeed)
            {
                m_Velocity.x = m_PushSpeed;
            }
            else if (playerCenterX > cubeCenterX && m_Velocity.x > -m_PushSpeed)
            {
                m_Velocity.x = -m_PushSpeed;
            }
        }
    }
}

void PhysicsCube::ApplyFriction(float elapsedSec)
{
    const float deceleration{ m_Friction * elapsedSec };
    if (m_Velocity.x > deceleration) { m_Velocity.x -= deceleration; }
    else if (m_Velocity.x < -deceleration) { m_Velocity.x += deceleration; }
    else { m_Velocity.x = 0.f; }
}

void PhysicsCube::MoveHorizontal(float elapsedSec, const std::vector<std::vector<Vector2f>>& level)
{
    if (m_Velocity.x != 0.f)
    {
        m_Bounds.left += m_Velocity.x * elapsedSec;

        const float midX{ m_Bounds.left + m_Bounds.width / 2.f };
        const float midY{ m_Bounds.bottom + m_Bounds.height / 2.f };
        const Vector2f rayStart{ midX, midY };
        Vector2f rayEnd{};
        if (m_Velocity.x > 0.f) 
        {  
            rayEnd = Vector2f{ m_Bounds.left + m_Bounds.width + 1.f, midY }; 
        }
        else  { 
            rayEnd = Vector2f{ m_Bounds.left - 1.f, midY }; 
        }

        const Vector2f worldUp{ 0.f, 1.f };
        utils::HitInfo hit{};
        bool hitWall{ false };

        for (size_t i{ 0 }; i < level.size() && !hitWall; ++i)
        {
            if (int(i) != m_PlaceInVector)
            {
                if (utils::Raycast(level[i], rayStart, rayEnd, hit))
                {
                    if (hit.normal.DotProduct(worldUp) < 0.707f)
                    {
                        if (m_Velocity.x > 0.f) { m_Bounds.left = hit.intersectPoint.x - m_Bounds.width - 1.f; }
                        else                    { m_Bounds.left = hit.intersectPoint.x + 1.f; }
                        m_Velocity.x = 0.f;
                        hitWall = true;
                    }
                }
            }
        }
    }
}

void PhysicsCube::MoveVertical(float elapsedSec, const std::vector<std::vector<Vector2f>>& level)
{
    m_Bounds.bottom += m_Velocity.y * elapsedSec;

    const float midX{ m_Bounds.left + m_Bounds.width / 2.f };
    const Vector2f rayTop{ midX, m_Bounds.bottom + m_Bounds.height };
    const Vector2f rayBot{ midX, m_Bounds.bottom - 1.f };

    utils::HitInfo hit{};
    bool landed{ false };

    for (size_t i{ 0 }; i < level.size() && !landed; ++i)
    {
        if (int(i) != m_PlaceInVector)
        {
            if (utils::Raycast(level[i], rayTop, rayBot, hit))
            {
                if (m_Velocity.y <= 0.f)
                {
                    m_Bounds.bottom = hit.intersectPoint.y;
                    m_Velocity.y = 0.f;
                    m_IsGrounded = true;
                    landed = true;
                }
            }
        }
    }
    if (!landed)
    {
        m_IsGrounded = false;
    }
}
