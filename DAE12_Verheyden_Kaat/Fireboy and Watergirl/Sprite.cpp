#include "pch.h"
#include "Sprite.h"
#include <Texture.h>
#include <iostream>

Sprite::Sprite(const std::string& path, int numCols, int numFrames, float numSecVisible, int startFrame)
	: m_pTexture{ new Texture(path + ".png") },
	m_Cols{ numCols },
	m_Frames{ numFrames },
	m_SecondsPerFrame{ numSecVisible },
	m_StartFrame{ startFrame },
	m_CurrentFrameIdx{ m_StartFrame }
{
}

//Sprite::Sprite(const Sprite& otherSprite)
//	: m_Cols{ otherSprite.m_Cols },
//	m_Frames{ otherSprite.m_Frames },
//	m_SecondsPerFrame{ otherSprite.m_SecondsPerFrame },
//	m_pTexture { new Texture{ "Menu_Pause.png" }}  // >>> this is just to show I can do it, but i do not want to add m_Name for the right path
//{
//}
//
//Sprite& Sprite::operator=(const Sprite& rhs)
//{
//	if (&rhs != this) //1:check self assignment
//	{
//		this->m_AccumulatedSeconds = rhs.m_AccumulatedSeconds;
//		this->m_Cols = rhs.m_Cols;
//		this->m_CurrentFrameIdx = rhs.m_CurrentFrameIdx;
//		this->m_Frames = rhs.m_Frames;
//		this->m_SecondsPerFrame = rhs.m_SecondsPerFrame;
//		this->m_pTexture = new Texture{ "Menu_Pause.png" };
//	}
//	return *this;
//}

//Sprite::Sprite(Sprite&& other)
//	: m_Cols(std::move(other.m_Cols))
//	, m_SecondsPerFrame(std::move(other.m_SecondsPerFrame))
//	, m_AccumulatedSeconds{ std::move(other.m_AccumulatedSeconds) }
//	, m_CurrentFrameIdx{ std::move(other.m_CurrentFrameIdx) }
//	, m_pTexture{ other.m_pTexture }
//{
//	other.m_pTexture = nullptr;
//}
//
//Sprite& Sprite::operator=(Sprite&& rhs)
//{
//	if (&rhs != this)
//	{
//		delete this->m_pTexture;						//avoid memory leaks
//
//		this->m_Cols = std::move(rhs.m_Cols);
//		this->m_SecondsPerFrame = std::move(rhs.m_SecondsPerFrame);
//		this->m_AccumulatedSeconds = std::move(rhs.m_AccumulatedSeconds);
//		this->m_CurrentFrameIdx = std::move(rhs.m_CurrentFrameIdx);
//
//		this->m_pTexture = std::move(rhs.m_pTexture);
//		rhs.m_pTexture = nullptr;
//	}
//	return *this;
//}

Sprite::~Sprite()
{
	delete m_pTexture;
	m_pTexture = nullptr;
}

void Sprite::Draw(const Vector2f& pos, float scale, bool isFlipped) const
{
	const float frameWidth{ GetFrameWidth() };
	const float frameHeight{ GetFrameHeight() };

	const Rectf dstRect
	{
		0.f, 0.f,
		frameWidth, frameHeight
	};

	const Rectf srcRect
	{
		GetColumn(m_CurrentFrameIdx) * frameWidth,
		GetRow(m_CurrentFrameIdx) * frameHeight,
		frameWidth, frameHeight
	};

	int xFlipper{ 1 };
	if (isFlipped)
	{
		xFlipper = -xFlipper;
	}

	glPushMatrix();
	{
		glTranslatef(pos.x, pos.y, 1.f);
		glScalef(xFlipper * scale, scale, scale);
		m_pTexture->Draw(dstRect, srcRect);
	}
	glPopMatrix();
}
void Sprite::Draw(const Rectf& bounds, float scale, bool isFlipped) const
{
	const float frameWidth{ GetFrameWidth() };
	const float frameHeight{ GetFrameHeight() };

	const Rectf dstRect
	{
		0.f, 0.f, frameWidth, frameHeight
	};
	
	const Rectf srcRect
	{
		GetColumn(m_CurrentFrameIdx) * frameWidth, GetRow(m_CurrentFrameIdx) * frameHeight,
		frameWidth, frameHeight
	};

	int xFlipper{ 1 };
	if (isFlipped)
	{
		xFlipper = -xFlipper;
	}
	glPushMatrix();
	{
		glTranslatef(bounds.left, bounds.bottom, 0.f);

		glTranslatef(bounds.width / 2.f, bounds.height / 2.f, 0.f); // move pivot to center of the final size
		float scaleX = bounds.width / frameWidth;
		float scaleY = bounds.height / frameHeight;
		glScalef(xFlipper * scaleX, scaleY, 1.f);

		glTranslatef(-frameWidth / 2.f, -frameHeight / 2.f, 0.f); // move back using ORIGINAL frame size

		m_pTexture->Draw(dstRect, srcRect);
	}
	glPopMatrix();
	//utils::DrawRect(bounds);
}
void Sprite::Draw(const Rectf& bounds, int numFrame) const
{
	const float frameWidth{ GetFrameWidth() };
	const float frameHeight{ GetFrameHeight() };

	const Rectf srcRect
	{
		GetColumn(numFrame) * frameWidth,
		GetRow(numFrame) * frameHeight,
		frameWidth, frameHeight
	};

	m_pTexture->Draw(bounds, srcRect);
}
void Sprite::Draw(const Rectf& bounds, int numFrame, float angle) const
{
	const float frameWidth{ GetFrameWidth() };
	const float frameHeight{ GetFrameHeight() };

	const Rectf srcRect
	{
		GetColumn(numFrame) * frameWidth, GetRow(numFrame) * frameHeight,
		frameWidth, frameHeight
	};
	
	float scaleX = bounds.width / frameWidth;
	float scaleY = bounds.height / frameHeight;

	glPushMatrix();
	{
		glTranslatef(bounds.left, bounds.bottom, 0.f);  // move to right point

		glTranslatef(bounds.width / 2.f, bounds.height / 3.f, 0.f); // move pivot to center of the final size

		glRotatef(angle, 0.f, 0.f, 1.f);

		glScalef(scaleX, scaleY, 1.f);

		glTranslatef(-frameWidth / 2.f, -frameHeight / 3.f, 0.f); // move back using ORIGINAL frame size

		m_pTexture->Draw(Rectf(0,0, frameWidth, frameHeight), srcRect);
	}
	glPopMatrix();
}

void Sprite::Update(float elapsedSec)
{
	Sprite::Update(elapsedSec, m_StartFrame, m_Frames);
	/*m_AccumulatedSeconds += elapsedSec;
	while (m_AccumulatedSeconds >= m_SecondsPerFrame)	{
		m_AccumulatedSeconds -= m_SecondsPerFrame;
		++m_CurrentFrameIdx;
		m_CurrentFrameIdx %= m_Frames;			    	}*/
}
void Sprite::Update(int startframe, float elapsedsec)
{
	Sprite::Update(elapsedsec, startframe,(m_Frames - startframe));
}
void Sprite::Update(float elapsedSec, int frameCount)
{
	Sprite::Update(elapsedSec, m_StartFrame, frameCount);
}
void Sprite::Update(float elapsedSec, int startFrame, int frameCount)
{
	m_AccumulatedSeconds += elapsedSec;

	while (m_AccumulatedSeconds >= m_SecondsPerFrame)
	{
		m_AccumulatedSeconds -= m_SecondsPerFrame;
		++m_CurrentFrameIdx;
		//std::cout << m_CurrentFrameIdx << std::endl;

		if (m_CurrentFrameIdx >= startFrame + frameCount)
		{
			m_CurrentFrameIdx = startFrame;
		}
	}
}
int Sprite::GetRow(int frameNr) const
{
	const int row{ frameNr / m_Cols };
	return row;
}

int Sprite::GetColumn(int frameNr) const
{
	const int column{ frameNr % m_Cols };
	return column;
}
float Sprite::GetFrameHeight() const
{
	const int rows{(m_Frames+ m_Cols -1)/m_Cols};
	return m_pTexture->GetHeight() / rows;
}

float Sprite::GetFrameWidth() const
{
	return m_pTexture->GetWidth() / m_Cols;
}

Rectf Sprite::GetTextureBounds() const
{
	return Rectf(0,0,m_pTexture->GetWidth(), m_pTexture->GetHeight());
}

void Sprite::SetFrame(int numberFrame)
{
	m_CurrentFrameIdx = numberFrame;
}

int Sprite::GetRow() const
{
	const int row{ m_CurrentFrameIdx / m_Cols };
	return row;
}
