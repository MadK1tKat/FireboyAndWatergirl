#include "pch.h"
#include "Camera.h"

Camera::Camera(float const screenWidth, float const screenHeight)
	: m_ScreenWidth{ screenWidth }, m_ScreenHeight{ screenHeight }
{
}


Camera::~Camera()
{
}

void Camera::Aim(float const levelW, float const levelH, Vector2f const& trackCenter)
{
	Vector2f posBottomLeft
	{ 
		trackCenter.x - m_ScreenWidth*0.5f, 
		trackCenter.y - m_ScreenHeight*0.5f,
	};
	if (posBottomLeft.x < 0.f)
	{
		posBottomLeft.x = 0.f;
	}
	if (posBottomLeft.x + m_ScreenWidth > levelW)
	{
		posBottomLeft.x = levelW - m_ScreenWidth;
	}
	if (posBottomLeft.y < 0.f)
	{
		posBottomLeft.y = 0.f;
	}
	if (posBottomLeft.y + m_ScreenHeight > levelH)
	{
		posBottomLeft.y = levelH - m_ScreenHeight;
	}

	glPushMatrix();

	glTranslatef(-posBottomLeft.x, -posBottomLeft.y, 1.f);

}

void Camera::Reset() const
{
	glPopMatrix();
}
	