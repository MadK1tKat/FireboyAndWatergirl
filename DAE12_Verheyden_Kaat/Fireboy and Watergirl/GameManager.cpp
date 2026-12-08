#include "pch.h"
#include "GameManager.h"
#include "Player.h"
#include "Camera.h"
#include "SoundEffect.h"
#include <utils.h>

///// Click 1 to get debug menu and click in the level to teleport players there.

GameManager::GameManager(Rectf viewPort)
	: m_ViewPort{ viewPort }, 
	m_pCamera{ std::make_unique<Camera>(viewPort.width, viewPort.height) },
	m_pMenuFireboy{ std::make_unique<Player>("Fireboy", Vector2f(300,250)) },
	m_pMenuWatergirl{ std::make_unique<Player>("WaterGirl", Vector2f(400,250)) },
	m_pLevelManager{std::make_unique<LevelManager>(viewPort) },
	m_pMenuManager{ std::make_unique<MenuManager>(viewPort) }
{
}
void GameManager::Draw() const
{
	switch (m_MenuState)
	{
	case MenuManager::GameState::startMenu:

	case MenuManager::GameState::settings:
		DrawStartMenuBackground();
		break;
	case MenuManager::GameState::selectLevelMenu:
		DrawSelectLevelMenuBackground();
		break;
	case MenuManager::GameState::level:
		
	case MenuManager::GameState::pauseMenu:
		
	case MenuManager::GameState::gameOver:
		
	case MenuManager::GameState::win:
		DrawLevels();
		break;
	}
	m_pMenuManager->Draw(m_MenuState, m_Level);

}

void GameManager::DrawStartMenuBackground() const
{
	constexpr int floorHeight{ 70 };
	m_pStartMenu->Draw(m_ViewPort);
	m_pMenuFireboy->Draw(m_ViewPort.width / 4, floorHeight);
	m_pMenuWatergirl->Draw(m_ViewPort.width / 4 * 3, floorHeight);
}
void GameManager::DrawSelectLevelMenuBackground() const
{
	m_pSelectMenu->Draw(m_ViewPort);
	
}
void GameManager::DrawLevels() const
{
	const Rectf background{ m_ViewPort.left, m_ViewPort.bottom, m_ViewPort.width * 1.2f, m_ViewPort.height * 1.2f };
	m_pLevelBackground->Draw(background);
	m_pCamera->Aim(m_pLevel1Foreground->GetWidth(), m_pLevel1Foreground->GetHeight(), GetMiddlePosCharacters(m_pLevelManager->GetFireboyPosition(), m_pLevelManager->GetWatergirlPosition()));
	
	
	m_pLevelManager->Draw();
	
	if (m_Debug) {
		utils::DrawEllipse(GetMiddlePosCharacters(m_pLevelManager->GetFireboyPosition(), m_pLevelManager->GetWatergirlPosition()).x, GetMiddlePosCharacters(m_pLevelManager->GetFireboyPosition(), m_pLevelManager->GetWatergirlPosition()).y, 10, 10);
	}

	
	switch (m_Level)
	{
	case MenuManager::Level::Level1:
		m_pLevel1Foreground->Draw();
		break;
	case MenuManager::Level::Level2:
		m_pLevel2Foreground->Draw();
		break;
	case MenuManager::Level::Level3:
		m_pLevel3Foreground->Draw(Vector2f(-3,0));
		break;
	}
	m_pCamera->Reset();
}


void GameManager::Update(float elapsedSec)
{
	switch (m_MenuState)
	{
	case MenuManager::GameState::startMenu:
		UpdateStartMenu(elapsedSec);
		break;
	case MenuManager::GameState::settings:
		break;
	case MenuManager::GameState::selectLevelMenu:
		break;
	case MenuManager::GameState::level:
		UpdateLevel(elapsedSec);
		break;
	case MenuManager::GameState::pauseMenu:
		break;
	case MenuManager::GameState::gameOver:
		break;
	case MenuManager::GameState::win:
		m_pMenuManager->Update(elapsedSec, m_Level);
		break;
	}
}
GameManager::~GameManager() = default;
//{
//	//delete m_pSelectMenu;
//	//m_pSelectMenu = nullptr;
//	//delete m_pStartMenu;
//	//m_pStartMenu = nullptr;
//
//	delete m_pLevelBackground;
//	m_pLevelBackground = nullptr;
//	delete m_pLevel1Foreground;
//	m_pLevel1Foreground = nullptr;
//	delete m_pLevel2Foreground;
//	m_pLevel2Foreground = nullptr;
//	delete m_pLevel3Foreground;
//	m_pLevel3Foreground = nullptr;
//	
//	delete m_pMenuFireboy;
//	delete m_pMenuWatergirl;
//	delete m_pCamera;
//	//delete m_pLevelManager;
//	delete m_pMenuManager;
//}

void GameManager::UpdateLevel(float elapsedSec)
{
	m_pLevelManager->Update(elapsedSec, m_MenuState, m_Win);
	
	if (m_Win)
	{
		m_MenuState = MenuManager::GameState::win;
		m_Win = false;
	}
}
void GameManager::UpdateStartMenu(float elapsedSec)
{
	m_pMenuFireboy->UpdateMenu(elapsedSec);
	m_pMenuWatergirl->UpdateMenu(elapsedSec);
}


void GameManager::MouseClick(const Vector2f& mousePosition)
{
	if (m_MenuState == MenuManager::GameState::level)
	{
		m_pLevelManager->DebugClick(mousePosition);
	}
	m_pMenuManager->Click(m_MenuState, m_Level, mousePosition, *m_pLevelManager);
	
}

Vector2f GameManager::GetMiddlePosCharacters(const Vector2f& playerFire, const Vector2f& playerWater) const
{
	Vector2f middlePoint{ playerFire.x - ((playerFire.x - playerWater.x) / 2),
						 playerFire.y - ((playerFire.y - playerWater.y) / 2) };
	return middlePoint;
}