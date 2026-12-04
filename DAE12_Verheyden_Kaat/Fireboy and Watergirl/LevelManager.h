#pragma once
#include <vector>
#include <SVGParser.h>
class Button;
class Platform;
class Levers;
class Liquid;
class Pickup;
class Player;
class PhysicsCube;
class FinalDoors;
class ChainPlatform;
class Fan;
#include "Fan.h"
#include "MenuManager.h"


class LevelManager final
{
public:
	explicit LevelManager(const Rectf& viewport);
	explicit LevelManager(const LevelManager& otherLevelManager) = delete;
	LevelManager& operator=(const LevelManager& otherLevelManager) = delete;
	explicit LevelManager(LevelManager&& other) = delete;				
	LevelManager& operator=(LevelManager&& other) = delete;					
	~LevelManager();

	void Draw() const;
	void Update(float elapsedSec, MenuManager::GameState& menuState, bool& win);

	void ResetLevel(const int levelNumber);
	void ChangeLevel(const int levelNumber);
	int GetCurrentLevel() const;

	Vector2f GetFireboyPosition()const;
	Vector2f GetWatergirlPosition()const;

	const std::vector<std::vector<Vector2f>>& GetCurrLevelCollision() const;
	void DebugClick(const Vector2f& mousePos);
protected:
	static constexpr GameObject::TypeObjects Toxic{ GameObject::TypeObjects::both };
	static constexpr GameObject::TypeObjects Water{ GameObject::TypeObjects::water };
	static constexpr GameObject::TypeObjects Fire{ GameObject::TypeObjects::fire };
private:
	const Rectf m_ViewPort{};
	Player* m_pFireboy{}, * m_pWatergirl{};

	Button* m_pPinkButton1Lvl1{}, * m_pPinkButton2Lvl1{};
	Platform* m_pPinkPlatformLvl1{}, * m_pYellowPlatformLvl1{};
	Levers* m_pYellowLeverLvl1{};
	PhysicsCube* m_pCubeLvl1{};
	FinalDoors* m_pFinalDoors{};
	
	struct ButtonLink {
		Button* pButton1;
		Button* pButton2;
		Platform* pPlatform;
	};
	std::vector<ButtonLink> m_ButtonLinksLvl2{};

	//make unique pointer bcs polymorphishm, unique pointer should be ur standard
	//std::vector <Pickup*> m_pPickupsLvl1{};
	//std::vector <Liquid*> m_pLiquidsLvl1{};
	std::vector <std::unique_ptr<Pickup>> m_pPickupsLvl1{};
	std::vector <std::unique_ptr<Liquid>> m_pLiquidsLvl1{};
	
	std::vector <std::unique_ptr<Pickup>> m_pPickupsLvl2{};
	std::vector <std::unique_ptr<Liquid>> m_pLiquidsLvl2{};
	
	std::vector <std::unique_ptr<Pickup>> m_pPickupsLvl3{};
	std::vector <std::unique_ptr<Liquid>> m_pLiquidsLvl3{};


	Button* m_pWhiteButton1Lvl2{}, * m_pWhiteButton2Lvl2{};
	Button* m_pGreenButton1Lvl2{}, * m_pGreenButton2Lvl2{};
	Platform* m_pWhitePlatformLvl2{}, * m_pGreenPlatformLvl2{};  //* m_pWhitePlatform1Lvl2{}, * m_pWhitePlatform2Lvl2{};
	ChainPlatform* m_pChainPlatform1Lvl2{}, * m_pChainPlatform2Lvl2{};

	//std::vector <Fan*> m_pFans{};
	std::vector <std::unique_ptr<Fan>> m_pFans{};

	bool m_Debug{ false };

	SVGParser m_Parser{};
	std::vector<std::vector<Vector2f>> m_Level1Collision{};
	std::vector<std::vector<Vector2f>> m_Level2Collision{};
	std::vector<std::vector<Vector2f>> m_Level3Collision{};
	std::vector<std::vector<Vector2f>> m_CurrLevelCollision{ };

	int m_LevelNumber{};
	void DebugDrawLevel(std::vector<std::vector<Vector2f>>const& currentLevel)const;
	void InitLevel1();
	void InitLevel2();
	void InitLevel3();
	void DrawLevel1()const ;
	void DrawLevel2()const ;
	void DrawLevel3()const ;

	void UpdateLvl1(float elapsedSec);
	void UpdateLvl2(float elapsedSec);
	void UpdateLvl3(float elapsedSec);
	void UpdatePlayers(float elapsedSec,  MenuManager::GameState& menuState);

	void UpdateButtonPlatform(float elapsedSec, Button* pButton1, Button* pButton2, 
							Platform* pPlatform,const Rectf& boundsFire, const Rectf& boundsWater);

	void ResetLevel1();
	void ResetLevel2();
	void ResetLevel3();
	void CleanupLvl1();
	void CleanupLvl2();
	//void CleanupLvl3();
};

