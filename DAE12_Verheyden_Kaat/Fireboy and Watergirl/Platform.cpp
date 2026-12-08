#include "pch.h"
#include "Platform.h"
#include "SoundEffect.h"


//int Platform::m_NumOfPlatform{};
//SoundEffect* Platform::m_pPlatformSound{};


Platform::Platform(const Orient& orientation, const ColorsObjects& color, const Vector2f& pos, const Vector2f& endPos, const bool hasButton)
	: GameObject{ "Gameobject_Platforms", 2,6, Rectf(pos.x, pos.y, 0, 0) }
	, m_Color{ color }
	, m_StartPosition{ pos }, m_EndPosition{ endPos }
	, m_Collision{ m_Bounds.left + 4, m_Bounds.bottom + 9,0,0 }
	, m_Orient{ orientation }
	, m_HasButton{ }
{
	const float size{ 0.63f };
	switch (m_Orient)
	{
	case Orient::horizontal:
		m_Bounds.width = m_pSprite->GetFrameWidth() * size*1.2f;
		m_Bounds.height = m_pSprite->GetFrameHeight() * size;
		m_Collision.width = m_Bounds.width - 11;
		m_Collision.height = m_Bounds.height - 15;
		break;
	case Orient::vertical:
		m_Bounds.width = m_pSprite->GetFrameWidth() * size;
		m_Bounds.height = m_pSprite->GetFrameHeight() * size;
		m_Collision.width = m_Bounds.height - 15;
		m_Collision.height = m_Bounds.width - 11;
		break;
	}


	//m_NumOfPlatform++;
	/*if (m_pPlatformSound == nullptr)
	{
		m_pPlatformSound = new SoundEffect{ "Sounds/SE_Platform.wav" };
		m_pPlatformSound->SetVolume(20);
	}*/
	if (!m_pPlatformSound)
	{
		m_pPlatformSound = std::make_unique<SoundEffect>("Sounds/SE_Platform.wav");
	}
}

//Platform::~Platform()
//{
//	m_NumOfPlatform--;
//	if (m_NumOfPlatform == 0)
//	{
//		delete m_pPlatformSound;
//	}
//}

void Platform::Draw() const
{
	switch (m_Orient)
	{
	case Orient::horizontal:
		GameObject::Draw(int(m_Color));
		break;
	case Orient::vertical:

		glPushMatrix();
		{
			glTranslatef(-49.f, 63.f, 0.f);
			m_pSprite->Draw(m_Bounds, int(m_Color), 90);
		}
		glPopMatrix();
		break;
	}

	if (m_Debug) {
		utils::SetColor(Color4f(1.f, 1.f, 1.f, 1.f));
		utils::DrawRect(m_Collision);
		utils::SetColor(Color4f(1.f, 0.f, 0.f, 1.f));
		utils::DrawRect(m_EndPosition.x, m_EndPosition.y, m_Collision.width, m_Collision.height);
	}
}

void Platform::Update(float elapsedSec, bool pressed, std::vector<std::vector<Vector2f>>& levelCollision)
{
	const float platformSpeed{ 0.35f };
	const float diffX{ m_StartPosition.x - m_EndPosition.x },
				diffY{ m_StartPosition.y - m_EndPosition.y };
	if (pressed) {
		const bool stillTravelingY{ (m_EndPosition.y > m_StartPosition.y)	//if (m_EndPosition.y > m_StartPosition.y) is true then
			? (m_Bounds.bottom < m_EndPosition.y)							// check if still travelling > 
			: (m_Bounds.bottom > m_EndPosition.y) };						// if false
		const bool stillTravelingX{ (m_EndPosition.x > m_StartPosition.x)	// if this is true then
			? (m_Bounds.left < m_EndPosition.x)								// moving right
			: (m_Bounds.left > m_EndPosition.x) };							// left
		
		if (diffY != 0 && stillTravelingY)
		{
			m_IsMoving = true;
			m_pPlatformSound->Play(0);
			const float dy{ elapsedSec * ((m_EndPosition.y - m_StartPosition.y) * platformSpeed) };
			m_Bounds.bottom += dy;
			m_Collision.bottom += dy;
		}
		else if (diffX != 0 && stillTravelingX)
		{
			m_IsMoving = true;
			m_pPlatformSound->Play(0);
			const float dx{ elapsedSec * ((m_EndPosition.x - m_StartPosition.x) * platformSpeed) };
			m_Bounds.left += dx;
			m_Collision.left += dx;
		}
		if (m_PlaceInVector >= 0 && m_PlaceInVector < int(levelCollision.size()))
		{
			levelCollision[m_PlaceInVector] = GetCollision();
		}
	}
	else {
		const bool needsReturnY{ (m_EndPosition.y > m_StartPosition.y)
			? (m_Bounds.bottom > m_StartPosition.y)
			: (m_Bounds.bottom < m_StartPosition.y) };
		const bool needsReturnX{ (m_EndPosition.x > m_StartPosition.x)
			? (m_Bounds.left > m_StartPosition.x)
			: (m_Bounds.left < m_StartPosition.x) };

		if (diffY != 0 && needsReturnY)
		{
			m_IsMoving = true;
			m_pPlatformSound->Play(0);
			const float dy{ elapsedSec * ((m_EndPosition.y - m_StartPosition.y) * platformSpeed) };
			m_Bounds.bottom -= dy;
			m_Collision.bottom -= dy;
			levelCollision[m_PlaceInVector] = GetCollision();
		}
		else if (diffX != 0 && needsReturnX)
		{
			m_IsMoving = true;
			m_pPlatformSound->Play(0);
			const float dx{ elapsedSec * ((m_EndPosition.x - m_StartPosition.x) * platformSpeed) };
			m_Bounds.left -= dx;
			m_Collision.left -= dx;
			levelCollision[m_PlaceInVector] = GetCollision();
		}
		else {
			m_IsMoving = false;
			if (m_HasButton) {
				m_pPlatformSound->StopAll();
				m_pPlatformSound->ResumeAll();
			}
		}
	}
}

std::vector<Vector2f> Platform::GetCollision() const
{
	return std::vector<Vector2f> {
		Vector2f(m_Collision.left, m_Collision.bottom),
			Vector2f(m_Collision.left + m_Collision.width, m_Collision.bottom),
			Vector2f(m_Collision.left + m_Collision.width, m_Collision.bottom + m_Collision.height),
			Vector2f(m_Collision.left, m_Collision.bottom + m_Collision.height)
	};
}
void Platform::Reset(std::vector<std::vector<Vector2f>>& levelCollision)
{
	m_Bounds.left = m_StartPosition.x;
	m_Bounds.bottom = m_StartPosition.y;
	m_Collision.left = m_StartPosition.x + 4;
	m_Collision.bottom = m_StartPosition.y + 9;

	if (m_PlaceInVector >= 0 && m_PlaceInVector < int(levelCollision.size()))
	{
		levelCollision[m_PlaceInVector] = GetCollision();
	}
}





