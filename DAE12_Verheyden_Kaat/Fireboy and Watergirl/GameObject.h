#pragma once
#include <Texture.h>
#include <utils.h>
#include "Sprite.h"
#include <memory>
//class Sprite;


class GameObject
{
public:
	enum class TypeObjects
	{
		water, fire, both
	};
	enum class ColorsObjects
	{
		white, yellow, orange, pink, blue, green
	};

	explicit GameObject(std::string texturePath, int numCols, int numFrames, Rectf objectBounds, float numSecVisible = .05f, int startFrame = 0);
	explicit GameObject(const GameObject& gameObject) = delete;
	GameObject& operator=(const GameObject& gameObject) = delete;
	explicit GameObject(GameObject&& rhs) = delete;
	GameObject& operator=(GameObject&& rhs) = delete;
	virtual ~GameObject() = default;

	virtual void Draw() const;
	void Draw(int numFrame) const;
	void Draw(int numFrame, float angle) const;
	virtual void Update(float elapsedSec);
	
	void SetPosition(float newPositionX, float newPositionY);
	void SetPosition(const Vector2f& newPosition);

protected:
	std::unique_ptr<Sprite> m_pSprite{};
	Rectf m_Bounds{};
private:
};