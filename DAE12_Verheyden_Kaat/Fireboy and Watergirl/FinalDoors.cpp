#include "pch.h"
#include "FinalDoors.h"
#include "Texture.h"
#include "Player.h"
#include "SoundEffect.h"

//Texture* FinalDoors::m_pImg;
//int FinalDoors::m_NumOfDoors{};
//SoundEffect* FinalDoors::m_pDoorSound{};

FinalDoors::FinalDoors(Vector2f posFireDoor, Vector2f posWaterDoor)
	: m_PositionFire{ posFireDoor }, m_PositionWater{ posWaterDoor }
	, m_DoorOpeningFire{1.f}
	, m_DoorOpeningWater{1.f}
	, m_pSpriteWater{ std::make_unique<Sprite>("EndSequence_Watergirl", 25, 25 )}
	, m_pSpriteFire{ std::make_unique<Sprite>( "EndSequence_Fireboy", 25, 25 )}
	, m_WaitCounterEnd { 0 }
{
	/*m_NumOfDoors++;
	if (m_pImg == nullptr)
	{
		m_pImg = new Texture{ "GameObject_Doors.png" };
	}*/
	m_pImg = s_pSharedImg.lock();
	if (!m_pImg) {
		m_pImg = std::make_shared<Texture>("GameObject_Doors.png");
		s_pSharedImg = m_pImg;
	}
	/*if (m_pDoorSound == nullptr)
	{
		m_pDoorSound = new SoundEffect{ "Sounds/SE_Platform.wav" };
		m_pDoorSound->SetVolume(20);
	}*/
	if (!m_pDoorSound)
	{
		m_pDoorSound = std::make_unique<SoundEffect>("Sounds/SE_Platform.wav" );
		m_pDoorSound->SetVolume(20);
	}
	m_FrameWidth = m_pImg->GetWidth() * 0.5f ;
	m_FrameHeight = m_pImg->GetHeight() * 0.5f;
}
//FinalDoors::~FinalDoors()
//{
//	m_NumOfDoors--;
//	if (m_NumOfDoors == 0)
//	{
//		delete m_pImg;
//		delete m_pDoorSound;
//	}
//	delete m_pSpriteWater;
//	delete m_pSpriteFire;
//}
void FinalDoors::Draw() const
{
	const float size{ 0.77f };

	const Rectf dstRectFireBorder{ m_PositionFire.x, m_PositionFire.y, m_FrameWidth * size, m_FrameHeight * size };
	const Rectf dstRectWaterBorder{ m_PositionWater.x, m_PositionWater.y , m_FrameWidth * size, m_FrameHeight * size };
	const Rectf srcRectBorder{ 0, 0, m_FrameWidth, m_FrameHeight };
	const Rectf srcRectBackground{ 0, m_FrameHeight, m_FrameWidth, m_FrameHeight };

	const float fireHeight{ m_FrameHeight * size * m_DoorOpeningFire };
	const Rectf dstRectFire
	{
		m_PositionFire.x,
		m_PositionFire.y + (m_FrameHeight * size * (1.0f - m_DoorOpeningFire)),
		m_FrameWidth * size,
		fireHeight
	};
	const float waterHeight{ m_FrameHeight * size * m_DoorOpeningWater };
	const Rectf dstRectWater
	{
		m_PositionWater.x,
		m_PositionWater.y + (m_FrameHeight * size * (1.0f - m_DoorOpeningWater)),
		m_FrameWidth * size,
		waterHeight
	};

	const Rectf srcRectDoorWater
	{
		m_FrameWidth, m_FrameHeight* (1.0f - m_DoorOpeningWater ),
		m_FrameWidth, m_FrameHeight * m_DoorOpeningWater
	};
	const Rectf srcRectDoorFire
	{
		m_FrameWidth, m_FrameHeight + m_FrameHeight * (1.0f - m_DoorOpeningFire),
		m_FrameWidth, m_FrameHeight * m_DoorOpeningFire 
	};

	m_pImg->Draw(dstRectFireBorder, srcRectBackground);
	if(m_DoorOpeningFire > 0.0f){ m_pImg->Draw(dstRectFire, srcRectDoorFire); }
	else if (m_EndSequence) 
	{
		const Rectf dstRectFireBorderEnd{ m_PositionFire.x - (m_FrameWidth * size * 0.2f), m_PositionFire.y, m_FrameWidth * size, m_FrameHeight };
		m_pSpriteFire->Draw(dstRectFireBorderEnd);
	}
	m_pImg->Draw(dstRectFireBorder, srcRectBorder);
	
	m_pImg->Draw(dstRectWaterBorder, srcRectBackground);
	if (m_DoorOpeningWater > 0.0f) { m_pImg->Draw(dstRectWater, srcRectDoorWater); }
	else if (m_EndSequence)
	{
		const Rectf dstRectWaterBorderEnd{ m_PositionWater.x - (m_FrameWidth * size * 0.2f), m_PositionWater.y , m_FrameWidth * size, m_FrameHeight };
		m_pSpriteWater->Draw(dstRectWaterBorderEnd);
		
	}
	m_pImg->Draw(dstRectWaterBorder, srcRectBorder);

	
}

void FinalDoors::SetPosition(const Vector2f& positionFire, const Vector2f& positionWater)
{
	m_PositionFire = positionFire;
	m_PositionWater = positionWater;
	Reset();
}

void FinalDoors::Update(float elapsedSec, Player& watergirl, Player& fireboy, bool& win)
{
	float speed{0.5f*elapsedSec};
	const bool overlappingFireboy{ utils::IsOverlapping(Rectf(m_PositionFire.x, m_PositionFire.y, m_FrameWidth, m_FrameHeight), fireboy.GetBounds()) };
	const bool overlappingWatergirl{ utils::IsOverlapping(Rectf(m_PositionWater.x, m_PositionWater.y, m_FrameWidth, m_FrameHeight), watergirl.GetBounds()) };

	if (m_EndSequence)
	{
		m_pSpriteWater->Update(elapsedSec);
		m_pSpriteFire->Update(elapsedSec);
		m_WaitCounterEnd++;
		if (m_WaitCounterEnd >= 300.f)
		{
			win = true;
		}
	}
	else {
		if (overlappingFireboy)
		{
			m_DoorOpeningFire = std::max(0.0f, m_DoorOpeningFire - speed);		// return larger of 0 and m_DoorOpeningFire - speed
			m_pDoorSound->Play(0);
		}  
		else { m_DoorOpeningFire = std::min(1.0f, m_DoorOpeningFire + speed); } // return smaller of 1.0f and m_DoorOpeningFire + speed



		if (overlappingWatergirl)
		{
			m_DoorOpeningWater = std::max(0.0f, m_DoorOpeningWater - speed);
			m_pDoorSound->Play(0);
		}
		else { m_DoorOpeningWater = std::min(1.0f, m_DoorOpeningWater + speed); }


		if (m_DoorOpeningFire <= 0.0f && m_DoorOpeningWater <= 0.0f)
		{
			watergirl.EndSequence();
			fireboy.EndSequence();
			m_EndSequence = true;
			
		}
	}
}

void FinalDoors::Reset()
{
	m_DoorOpeningWater = 1.f;
	m_DoorOpeningFire = 1.f;
	m_EndSequence = false;
	m_WaitCounterEnd = 0;
}

