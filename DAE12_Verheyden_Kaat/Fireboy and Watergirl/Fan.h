#pragma once
class Player;

#include "GameObject.h"
class Fan final: public GameObject
{
public:
	explicit Fan(Vector2f position);
	explicit Fan(const Fan& rhs) = delete;
	Fan& operator=(const Fan& rhs) = delete;
	explicit Fan(Fan&& rhs) = delete;
	Fan& operator=(Fan&& rhs) = delete;
	//virtual ~Fan() override;

	virtual void Draw()const override;
	void Update(float elapsedSec, Player& player1, Player& player2);
private:
	//static Texture* m_pImg;
	static inline std::weak_ptr<Texture> s_pSharedImg;
	std::shared_ptr<Texture> m_pImg;
	static int m_NumOfFans;
	const bool m_FanBlowing{ true };
	const Rectf m_WindBounds{};
};

