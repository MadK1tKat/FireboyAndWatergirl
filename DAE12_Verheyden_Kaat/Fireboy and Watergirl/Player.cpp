#include "pch.h"
#include "Player.h"
#include "SoundEffect.h"
#include <utils.h>
#include <iostream>


Player::Player(const std::string& namePlayer, const Vector2f& position)
	: GameObject{ namePlayer + "_Walking", s_BodyCols, s_BodyFrames, Rectf(position.x, position.y, 0,0) }
	, m_BoundsHead{ m_Bounds }
	, m_EndSequence{ false }
	, m_MovementState{ MovementState::none }
{
	static_assert(s_BodyFrames <= s_BodyCols, "Walking sheet needs at least as many columns as frames");
	
	m_Bounds.width = m_pSprite->GetTextureBounds().width / (s_BodyCols * s_DrawScale);
	m_Bounds.height = m_pSprite->GetTextureBounds().height / (s_BodyRows * s_DrawScale);

	m_SoundEffects.push_back(new SoundEffect{ "Sounds/SE_Jump_fb.mp3" });
	m_SoundEffects.push_back(new SoundEffect{ "Sounds/SE_Jump_wg.mp3" });
	m_SoundEffects.push_back(new SoundEffect{ "Sounds/SE_Death.wav" });
	

	for (SoundEffect*& effect : m_SoundEffects)
	{
		effect->SetVolume(s_SoundVolume);
	}

	if (namePlayer == "Fireboy") {
		m_Color = TypeObjects::fire;
		m_NumFramesHead = 20;
		m_NumColsHead = 5;
		m_pSpriteHead = new Sprite{ "Fireboy_Head", m_NumColsHead, m_NumFramesHead };
		m_BoundsHead.width = m_pSpriteHead->GetFrameWidth() / 5.f;
		m_BoundsHead.height = m_pSpriteHead->GetFrameHeight() / 5.f;
	}
	else {
		m_Color = TypeObjects::water;
		m_NumFramesHead = 44;
		m_NumColsHead = 11;
		m_pSpriteHead = new Sprite{ "Watergirl_Head", m_NumColsHead, m_NumFramesHead };
		m_BoundsHead.width = m_pSpriteHead->GetFrameWidth() / 5.f;
		m_BoundsHead.height = m_pSpriteHead->GetFrameHeight() / 5.f;
		m_HeadGap = 10;
		m_LeftHeadGap = 20;
	}

	m_BoundsHead.left -= m_BoundsHead.width * 0.4f;
	m_BoundsHead.bottom += m_HeadGap;
}

void Player::Draw() const
{
	if (m_Alive && !m_EndSequence) {
		float sizeBody{ 0.5f }, sizeHead{ 1 };
		switch (m_MovementState)
		{
		case MovementState::jump:
			//m_pSpriteHead->Draw(m_BoundsHead, sizeHead);
			break;
		case MovementState::none:

			if (m_Jumping)
			{
				if (m_Color == TypeObjects::fire) 
				{
					const Rectf newBounds{ Rectf(m_BoundsHead.left ,m_BoundsHead.bottom - 20.f, m_BoundsHead.width, m_BoundsHead.height) };
					m_pSpriteHead->Draw(newBounds, sizeHead);
					
				}
				else {
					m_pSpriteHead->Draw(m_BoundsHead, sizeHead);
				}
				m_pSprite->Draw(m_Bounds, sizeBody);
			}
			else {
				m_pSprite->Draw(m_Bounds, sizeBody);
				m_pSpriteHead->Draw(m_BoundsHead, sizeHead);
			}
		break;
		case MovementState::left:
			m_pSprite->Draw(m_Bounds, sizeBody, false);
			m_pSpriteHead->Draw(Rectf(m_BoundsHead.left + m_LeftHeadGap, m_BoundsHead.bottom, m_BoundsHead.width, m_BoundsHead.height), sizeHead, true);
			break;
		case MovementState::right:
			m_pSprite->Draw(m_Bounds, sizeBody, true);
			m_pSpriteHead->Draw(m_BoundsHead, sizeHead, false);
			break;
	}

}
if (m_Debug) {
	const Vector2f topMiddle{ m_Bounds.left + m_Bounds.width / 2, m_Bounds.bottom - 1 + m_Bounds.height, };
	const Vector2f bottomMiddle{ m_Bounds.left + m_Bounds.width / 2, m_Bounds.bottom - 1 };
	const Vector2f leftMiddle{ m_Bounds.left - 1, m_Bounds.bottom + m_Bounds.height / 2 };
	const Vector2f rightMiddle{ m_Bounds.left + m_Bounds.width - 1, m_Bounds.bottom + m_Bounds.height / 2 };


	const Vector2f topLeft{ m_Bounds.left, m_Bounds.bottom + m_Bounds.height, };
	const Vector2f bottomLeft{ m_Bounds.left , m_Bounds.bottom - 1 };
	const Vector2f topRight{ m_Bounds.left + m_Bounds.width, m_Bounds.bottom + m_Bounds.height, };
	const Vector2f bottomRight{ m_Bounds.left + m_Bounds.width, m_Bounds.bottom - 1 };

	//utils::SetColor(Color4f(1, 1, 0, 1));
	//utils::DrawLine(topLeft, bottomLeft);

	utils::SetColor(Color4f(1, 1, 0, 1));
	utils::DrawLine(topMiddle, bottomMiddle);
	utils::DrawRect(m_BoundsHead);
	utils::DrawRect(m_Bounds);
}
}
void Player::Draw(float posX, float posY) const
{
	m_pSprite->Draw(Vector2f(posX - m_Bounds.width / 4 * 3, posY), 0.5f);
	m_pSpriteHead->Draw(Vector2f(posX - m_Bounds.width / 4 * 3 - m_BoundsHead.width / 2, posY + m_HeadGap * 1.75f), 0.25f);
}

void Player::Update(float elapsedSec, const std::vector<std::vector<Vector2f>>& groundVertices)
{
	UpdateAnimations(elapsedSec);
	CollisionUpdate(elapsedSec, groundVertices);
}
void Player::UpdateMenu(float elapsedSec)
{
	m_pSpriteHead->Update(elapsedSec, 0, m_NumColsHead);
}
void Player::CollisionUpdate(float elapsedSec, const std::vector<std::vector<Vector2f>>& groundVertices)
{
	float const gravity{ s_Speed * elapsedSec };
	utils::HitInfo hitInfo{};

	//float maxSlopeCos{ .707f }; //45°
	constexpr float maxSlopeCos{ .707f };
	Vector2f worldUp{ 0,1 };

	m_Bounds.bottom += m_Velocity.y * elapsedSec;
	m_BoundsHead.bottom = m_Bounds.bottom + m_HeadGap;
	m_BoundsHead.left = m_Bounds.left - (m_BoundsHead.width * 0.4f);

	//VERTICAL (FLOOR)
	const Vector2f topMiddle{ m_Bounds.left + m_Bounds.width / 2, m_Bounds.bottom + m_Bounds.height };
	const Vector2f bottomMiddle{ m_Bounds.left + m_Bounds.width / 2, m_Bounds.bottom - 1 };


	for (size_t i{}; i < groundVertices.size(); ++i)
	{
		if (utils::Raycast(groundVertices[i], topMiddle, bottomMiddle, hitInfo))
		{
			m_IsGrounded = true;
			m_Velocity.y = 0;
			SetPosition(hitInfo.intersectPoint.x - m_Bounds.width / 2, hitInfo.intersectPoint.y + 1);

			float groundDot = hitInfo.normal.DotProduct(worldUp);
			float constexpr slideThreshhold{ .90f };

			if (groundDot < slideThreshhold && groundDot > 0)
			{
				float slideSpeed{ s_Speed * .67f };
				m_Bounds.left += hitInfo.normal.x * slideSpeed * elapsedSec;
			}
		}
		else { m_Velocity.y -= gravity; }
	}

	//VERTICAL (ROOF)
	const Vector2f headBottom{ m_BoundsHead.left + m_BoundsHead.width / 2, m_BoundsHead.bottom };
	const Vector2f headTop{ m_BoundsHead.left + m_BoundsHead.width / 2, m_BoundsHead.bottom + m_BoundsHead.height / 2 + 1 };

	for (size_t i{}; i < groundVertices.size(); ++i)
	{
		if (utils::Raycast(groundVertices[i], headBottom, headTop, hitInfo))
		{
			if (m_Velocity.y > 0)
			{
				m_Velocity.y = 0;
				m_Bounds.bottom = hitInfo.intersectPoint.y - (m_BoundsHead.bottom - m_Bounds.bottom) - (m_BoundsHead.height / 2) - 1.f;
				m_BoundsHead.bottom = m_Bounds.bottom + m_HeadGap;
			}
		}
	}

	//HORIZONTAL
	const Vector2f rayStartLeft{ m_Bounds.left + m_Bounds.width / 2, m_Bounds.bottom + m_Bounds.height / 2 };
	const Vector2f rayEndLeft{ m_Bounds.left, m_Bounds.bottom + m_Bounds.height / 2 };

	const Vector2f rayStartRight{ m_Bounds.left + m_Bounds.width / 2, m_Bounds.bottom + m_Bounds.height / 2 };
	const Vector2f rayEndRight{ m_Bounds.left + m_Bounds.width, m_Bounds.bottom + m_Bounds.height / 2 };

	for (const std::vector<Vector2f>& poly : groundVertices)
	{
		//LEFT CHECK
		/// if dotproduct: 0 is vertical (90°), 1 is horizontal (0°).
		/// if dotproduct is smaller than .707f(45°), then it cant move up
		if (utils::Raycast(poly, rayStartLeft, rayEndLeft, hitInfo))
		{
			float slopeSteepness = hitInfo.normal.DotProduct(worldUp);

			if (slopeSteepness < maxSlopeCos)
			{
				m_Bounds.left = hitInfo.intersectPoint.x + 1.f;
				m_Velocity.x = 0;
			}
		}

		//RIGHT CHECK
		if (utils::Raycast(poly, rayStartRight, rayEndRight, hitInfo))
		{
			float slopeSteepness = hitInfo.normal.DotProduct(worldUp);

			if (slopeSteepness < maxSlopeCos)
			{
				m_Bounds.left = hitInfo.intersectPoint.x - m_Bounds.width - 1.f;
				m_Velocity.x = 0;
			}
		}
	}
}

void Player::HandleMovement(float elapsedSec, int level)
{
	switch (m_MovementState)
	{
	case MovementState::jump:
		switch (m_Color)
		{
		case TypeObjects::fire:
			m_SoundEffects[jumpFireSound]->Play(0);
			break;
		case TypeObjects::water:
			m_SoundEffects[jumpWaterSound]->Play(0);
			break;
		}
		m_AnimationState = AnimationState::up;
		m_Bounds.bottom += elapsedSec * s_Speed;
		switch (level)
		{
		case 1:
		case 2:
			m_Velocity.y = s_Speed * 2.8f;
			break;
		case 3:
			m_Velocity.y = s_Speed * 1.7f;
			break;
		}
		m_BoundsHead.bottom += elapsedSec * s_Speed;
		m_IsGrounded = false;
		break;
	case MovementState::none:
		m_AnimationState = AnimationState::none;
		m_pSprite->SetFrame(0);
		m_Velocity.x = 0;
		break;
	case MovementState::left:
		m_AnimationState = AnimationState::left;
		m_Velocity.x = (-s_Speed);
		m_Bounds.left -= elapsedSec * s_Speed;
		m_BoundsHead.left -= elapsedSec * s_Speed;
		break;
	case MovementState::right:
		m_AnimationState = AnimationState::right;
		m_Velocity.x = s_Speed;
		m_Bounds.left += elapsedSec * s_Speed;
		m_BoundsHead.left += elapsedSec * s_Speed;
		break;
	}

}

void Player::UpdateAnimations(float elapsedSec)
{
	if (!m_IsGrounded && m_Velocity.x == 0)
	{
		if (m_Velocity.y > 0) {
			m_Jumping = true;
			if (m_pSpriteHead->GetRow() != 3) {
				m_pSpriteHead->SetFrame(m_NumColsHead * 2);
			}
			m_pSpriteHead->Update(elapsedSec, m_NumColsHead * 2, m_NumColsHead);
		}
		else 
		{ 
			if (m_pSpriteHead->GetRow() != 4) {
				m_pSpriteHead->SetFrame(m_NumColsHead * 3);
			}
			m_Jumping = false;
			m_pSpriteHead->Update(elapsedSec, m_NumColsHead * 3, m_NumColsHead); 
		}
	}
	else {
		m_Jumping = false;
		switch (m_MovementState)
		{
			//case MovementState::jump: //Jump turns off the moment u let go ^^
			//	
			//	break;
		case MovementState::none:
			m_pSpriteHead->Update(elapsedSec, 0, m_NumColsHead);

			break;
		case MovementState::left:
		case MovementState::right:
			m_pSprite->Update(1, elapsedSec);
			m_pSpriteHead->Update(elapsedSec, m_NumColsHead + 1, m_NumColsHead - 1);
			break;
		}
	}
}
bool Player::IsGrounded() const
{
	return m_IsGrounded;
}
void Player::SetMovementState(const MovementState& state)
{
	if (!m_EndSequence)
	{
		m_MovementState = state;
	}
}

Player::~Player()
{
	delete m_pSpriteHead;
	m_pSpriteHead = nullptr;
	for (const SoundEffect* soundEffects : m_SoundEffects)
	{
		delete soundEffects;
	}
}

Vector2f Player::GetPosition() const
{
	return Vector2f(m_Bounds.left + m_Bounds.width / 2, m_Bounds.bottom + m_Bounds.height / 2);
}
void Player::SetPositionDebug(const Vector2f& pos)
{
	m_Bounds.left = pos.x;
	m_Bounds.bottom = pos.y;
}
Rectf Player::GetBounds() const
{
	return m_Bounds;
}
GameObject::TypeObjects Player::GetType() const
{
	return m_Color;
}

bool Player::IsAlive() const
{
	return m_Alive;
}
void Player::Dies()
{
	m_Alive = false;
	m_SoundEffects[deathSound]->Play(0);

}
void Player::ResetLife()
{
	m_Alive = true;
	m_EndSequence = false;
	SetMovementState(Player::MovementState::none);
}
void Player::EndSequence()
{
	m_EndSequence = true;
}

void Player::AddWind(float elapsedSec, float windVelocity)
{
	m_Velocity.y += windVelocity* elapsedSec*100.f;
}

float Player::GetDownVelocity() const
{
	return abs(m_Velocity.y);
}

