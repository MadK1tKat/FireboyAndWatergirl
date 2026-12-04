#pragma once
#include <memory>
class Camera;
class Player;
#include "MenuButton.h"
#include "LevelManager.h"
#include "MenuManager.h"
class SoundEffect;

class GameManager final
{
public:
	explicit GameManager(Rectf viewPort);
	explicit GameManager(const GameManager& otherGameManager) = delete;
	GameManager& operator=(const GameManager& otherGameManager) = delete;
	explicit GameManager(GameManager&& other) = delete;
	GameManager& operator=(GameManager&& other) = delete;	
	~GameManager();
	
	void Draw() const;
	void Update(float elapsedSec);
	void MouseClick(const Vector2f& mousePosition);
	
private:
	void DrawStartMenuBackground() const;
	void DrawSelectLevelMenuBackground() const;
	void DrawLevels() const;

	void UpdateLevel(float elapsedSec);
	void UpdateStartMenu(float elapsedSec);

	Vector2f GetMiddlePosCharacters(const Vector2f& playerFire, const Vector2f& playerWater) const;

	bool m_Debug{ false };
	const Rectf m_ViewPort{};

	MenuManager::Level m_Level{ MenuManager::Level::Level1 };
	MenuManager::GameState m_MenuState{ MenuManager::GameState::startMenu};

	//make something a unique_ptr when something is large or heavy
	//const Texture* m_pStartMenu{ new Texture{"Menu_StartScreen.png"} };
	std::unique_ptr<const Texture> m_pStartMenu{ std::make_unique<const Texture>("Menu_StartScreen.png") };
	//const Texture* m_pSelectMenu{ new Texture{"Menu_LevelSelect.png"} };
	std::unique_ptr<const Texture> m_pSelectMenu{ std::make_unique<const Texture>("Menu_LevelSelect.png")};

	//LevelManager* m_pLevelManager{};
	std::unique_ptr<LevelManager> m_pLevelManager{std::make_unique<LevelManager>(m_ViewPort)};
	
	Player* m_pMenuFireboy{}, * m_pMenuWatergirl{};
	Camera* m_pCamera{};
	MenuManager* m_pMenuManager{};
	const Texture* m_pLevelBackground{ new Texture{"Brick_Background.png"} };
	const Texture* m_pLevel1Foreground{ new Texture{"Level_1_Foreground.png"} };
	const Texture* m_pLevel2Foreground{ new Texture{"Level_2_Foreground.png"} };
	const Texture* m_pLevel3Foreground{ new Texture{"Level_3_Foreground.png"} };

	bool m_Win{ false };
	
};

