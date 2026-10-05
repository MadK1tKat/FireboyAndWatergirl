#pragma once

class Camera final
{
public:
	explicit Camera(float const screenWidth, float const screenHeight);
	explicit Camera(const Camera& rhs) = delete;
	Camera& operator=(const Camera& rhs) = delete;
	explicit Camera(Camera&& rhs) = delete;
	Camera& operator=(Camera&& rhs) = delete;
	~Camera();

	void Aim(float const levelW, float const levelH, Vector2f const& trackCenter);
	void Reset() const;

private:
	float const m_ScreenWidth{};
	float const m_ScreenHeight{};
};

