#include "pch.h"
#include "MenuManager.h"
#include "Player.h"
#include "MenuButton.h"
#include "LevelButton.h"
#include "SoundStream.h"
#include "SoundEffect.h"
#include "LevelManager.h"

//int MenuManager::m_NumOfMenus{};
Rectf MenuManager::m_DstRectMenu{};
//Texture* MenuManager::m_pImgMenu{};
//std::weak_ptr<Texture> MenuManager::s_SharedMenuImg{};

MenuManager::MenuManager(const Rectf& viewPort)
	: m_pSettingsButton{ new MenuButton{Vector2f(viewPort.width * 0.05f,viewPort.height * 0.065f), 200, 70, 4}}	
	, m_pSettingsPauseButton{ new MenuButton{Vector2f(viewPort.width * 0.825f,viewPort.height * 0.75f), 200, 70, 4}}	
	, m_pSoundButton{ new MenuButton{Vector2f(viewPort.width * 0.35f,viewPort.height * 0.5f), 200*1.5f, 70 * 1.5f, 10} }
	, m_pMusicButton{ new MenuButton{Vector2f(viewPort.width * 0.65f,viewPort.height * 0.5f), 200 * 1.5f, 70 * 1.5f, 7} }
	, m_pPauseButton{ new MenuButton{Vector2f(viewPort.width * 0.97f, viewPort.height * 0.95f),180, 100, 1} }
	, m_pPause{ new MenuButton{Vector2f(viewPort.width * 0.5f, viewPort.height * 0.55f), 310, 130, 5} }
	, m_pGameOver { new MenuButton{Vector2f(viewPort.width * 0.5f, viewPort.height * 0.55f),370, 150, 2} }
	, m_pMenuButton { new MenuButton{Vector2f(viewPort.width * 0.35f, viewPort.height * 0.35f),250, 100, 12} }
	, m_pRetryButton { new MenuButton{Vector2f(viewPort.width * 0.65f, viewPort.height * 0.35f),250, 100, 6} }
	, m_pEndButton{ new MenuButton{Vector2f(viewPort.width * 0.35f, viewPort.height * 0.35f), 250, 100, 0} }
	, m_pResumeButton{ new MenuButton{Vector2f(viewPort.width * 0.65f, viewPort.height * 0.35f), 250, 100, 3} }
 	, m_pStartButton{ new MenuButton{Vector2f(viewPort.width *0.5f, viewPort.height * 0.45f), 200, 80 , 8 } }
	, m_pBackButton{ new MenuButton{Vector2f(viewPort.width * 0.1f, viewPort.height * 0.05f), 200, 95, 11} }
	, m_ViewPort{ viewPort }
	, m_pLevel1Button{ new LevelButton{Vector2f{viewPort.width * 0.5f, viewPort.height * 0.14f}, LevelButton::LevelIcon::hexagon } }
	, m_pLevel2Button{ new LevelButton{Vector2f(viewPort.width *0.533f, viewPort.height * 0.235f), LevelButton::LevelIcon::hexagon } }
	, m_pLevel3Button{ new LevelButton{Vector2f(viewPort.width *0.501f, viewPort.height * 0.32f), LevelButton::LevelIcon::hexagon } }
	, m_pMenuMusic{ new SoundStream{"Sounds/Music.mp3"}}
{
	/*m_NumOfMenus++;
	if (m_pImgMenu == nullptr) {
		m_pImgMenu = new Texture("Menu_Pause.png");
		m_DstRectMenu = Rectf(viewPort.width * 0.5f - m_pImgMenu->GetWidth() * 0.5f, viewPort.height * 0.5f - m_pImgMenu->GetHeight() * 0.5f, m_pImgMenu->GetWidth(), m_pImgMenu->GetHeight());
	}*/
	m_pImgMenu = s_SharedMenuImg.lock();
	if (!m_pImgMenu) {
		m_pImgMenu = std::make_shared<Texture>("Menu_Pause.png");
		s_SharedMenuImg = m_pImgMenu;
		m_DstRectMenu = Rectf(viewPort.width * 0.5f - m_pImgMenu->GetWidth() * 0.5f, viewPort.height * 0.5f - m_pImgMenu->GetHeight() * 0.5f, m_pImgMenu->GetWidth(), m_pImgMenu->GetHeight());
	}

	if (m_pMenuMusic->IsLoaded()) {
		m_pMenuMusic->Play(true);
		m_pMenuMusic->SetVolume(20);
	}
}

MenuManager::~MenuManager()
{
	/*m_NumOfMenus--;
	if (m_NumOfMenus == 0)
	{
		delete m_pImgMenu;
		m_pImgMenu = nullptr;
	}*/
	m_pImgMenu.reset();              // this menu stops using the texture
	if (s_SharedMenuImg.expired())   // no other MenuManager is still using it
	{
		s_SharedMenuImg.reset(); 
	}


	delete m_pBackButton;
	delete m_pButton;

	delete m_pSettingsButton;
	delete m_pSettingsPauseButton;
	delete m_pMusicButton;
	delete m_pSoundButton;

	delete m_pPauseButton;
	delete m_pStartButton;
	delete m_pPause;
	delete m_pEndButton;
	delete m_pResumeButton;

	delete m_pGameOver;
	delete m_pMenuButton;
	delete m_pRetryButton;
	
	delete m_pLevel1Button;
	delete m_pLevel2Button;
	delete m_pLevel3Button;

	delete m_pMenuMusic;

	/*for (LevelButton* levelButtons : m_pLevelButtons)
	{
		delete levelButtons;
	}*/
}

void MenuManager::Draw(const GameState& state, const Level& level) const
{
	
	switch (state)
	{
	case GameState::startMenu:
		m_pSettingsButton->Draw();
		m_pStartButton->Draw();
		break;
	case GameState::settings:
		m_pImgMenu->Draw(m_DstRectMenu);
		m_pMusicButton->Draw();
		m_pSoundButton->Draw();
		break;
	case GameState::selectLevelMenu:
		m_pBackButton->Draw();
		/*for (const LevelButton* levelButtons : m_pLevelButtons)
		{
			levelButtons->Draw();
		}*/
		m_pLevel1Button->Draw();
		m_pLevel2Button->Draw();
		m_pLevel3Button->Draw();
		break;
	case GameState::level:
		m_pPauseButton->Draw();
		break;
	case GameState::pauseMenu:
		m_pPauseButton->Draw();
		utils::SetColor(Color4f(0.f,0.f,0.f,0.5f));
		utils::FillRect(m_ViewPort);
		m_pImgMenu->Draw(m_DstRectMenu);
		m_pPause->Draw();
		m_pEndButton->Draw();
		m_pResumeButton->Draw();
		m_pSettingsPauseButton->Draw();
		break;
	case GameState::gameOver:
		utils::SetColor(Color4f(0, 0, 0, 0.5f));
		utils::FillRect(m_ViewPort);
		m_pImgMenu->Draw(m_DstRectMenu);
		m_pPauseButton->Draw();
		m_pRetryButton->Draw();
		m_pMenuButton->Draw();
		m_pGameOver->Draw();
		break;
	case GameState::win:
		m_pPauseButton->Draw();
		utils::SetColor(Color4f(0, 0, 0, 0.5f));
		utils::FillRect(m_ViewPort);
		m_pImgMenu->Draw(m_DstRectMenu);
		m_pMenuButton->Draw();
		m_pResumeButton->Draw();
		switch (int(level))
		{
		case 1:
			m_pLevel1Button->Draw(m_ViewPort.width * 0.5f, m_ViewPort.height * 0.6f);
			break;
		case 2:
			m_pLevel2Button->Draw(m_ViewPort.width * 0.5f, m_ViewPort.height * 0.6f);
			break;
		case 3:
			m_pLevel3Button->Draw(m_ViewPort.width * 0.5f, m_ViewPort.height * 0.6f);
			break;
		}
		
		break;
	}
}
void MenuManager::Click(GameState& state, Level& level, const Vector2f& mousePos, LevelManager& levelManager)
{
	switch (state)
	{
	case GameState::startMenu:
		m_pSettingsButton->MouseClick(mousePos);
		if (m_pSettingsButton->CheckClicked())
		{
			state = GameState::settings;
			m_pSettingsButton->ResetButton();
		}
		m_pStartButton->MouseClick(mousePos);
		if (m_pStartButton->CheckClicked())
		{
			state = GameState::selectLevelMenu;
			m_pStartButton->ResetButton();
		}
		break;
	case GameState::settings:
		if (utils::IsPointInRect(mousePos, m_ViewPort) && !(utils::IsPointInRect(mousePos, m_DstRectMenu)))
		{
			state = GameState::startMenu;
		}
		m_pMusicButton->MouseClick(mousePos);
		if (m_pMusicButton->CheckClicked())
		{
			if (SoundStream::IsPlaying())
			{
				SoundStream::Pause();
			}
			else {
				SoundStream::Resume();
			}
			//m_pMusicButton->ResetButton();
		}
		m_pSoundButton->MouseClick(mousePos);
		if (m_pSoundButton->CheckClicked())
		{
			if (m_SoundsEffects)
			{
				SoundEffect::StopAll();
				m_SoundsEffects = false;
			}
			else {
				SoundEffect::ResumeAll();
				m_SoundsEffects = true;
			}
			//m_pSoundButton->ResetButton();
		}
		
		break;
	case GameState::selectLevelMenu:
		m_pBackButton->MouseClick(mousePos);
		if (m_pBackButton->CheckClicked())
		{
			state = GameState::startMenu;
			m_pBackButton->ResetButton();
		}
		m_pLevel1Button->MouseClick(mousePos);
		if (m_pLevel1Button->CheckClicked())
		{
			level = Level::Level1;
			state = MenuManager::GameState::level;
			levelManager.ChangeLevel(1);
			levelManager.ResetLevel(1);
			m_pLevel1Button->ResetButton();
			
		}
		m_pLevel2Button->MouseClick(mousePos);
		if (m_pLevel2Button->CheckClicked())
		{
			level = Level::Level2;
			state = MenuManager::GameState::level;
			levelManager.ChangeLevel(2);
			levelManager.ResetLevel(2);
			m_pLevel2Button->ResetButton();
		}
		m_pLevel3Button->MouseClick(mousePos);
		if (m_pLevel3Button->CheckClicked())
		{
			level = Level::Level3;
			state = MenuManager::GameState::level;
			levelManager.ChangeLevel(3);
			levelManager.ResetLevel(3);
			m_pLevel3Button->ResetButton();
		}
		break;
	case GameState::level:
		m_pPauseButton->MouseClick(mousePos);
		if (m_pPauseButton->CheckClicked()) {
			state = GameState::pauseMenu;
			m_pPauseButton->ResetButton();
		}
		break;
	case GameState::pauseMenu:
		if (utils::IsPointInRect(mousePos, m_ViewPort) && !(utils::IsPointInRect(mousePos, m_DstRectMenu)))
		{
			state = GameState::level;
			levelManager.ResetLevel(int(level));
		}
		m_pSettingsPauseButton->MouseClick(mousePos);
		if (m_pSettingsPauseButton->CheckClicked())
		{
			state = GameState::settings;
			m_pSettingsPauseButton->ResetButton();
		}
		m_pResumeButton->MouseClick(mousePos);
		if (m_pResumeButton->CheckClicked())
		{
			state = GameState::level;
			m_pResumeButton->ResetButton();
		}
		
		m_pEndButton->MouseClick(mousePos);
		if (m_pEndButton->CheckClicked())
		{
			state = GameState::selectLevelMenu;
			m_pEndButton->ResetButton();
		}
		
		break;
	case GameState::gameOver: 
		m_pRetryButton->MouseClick(mousePos);
		if (m_pRetryButton->CheckClicked())
		{
			state = MenuManager::GameState::level;
			levelManager.ResetLevel(int(level));
			m_pRetryButton->ResetButton();
		}
		m_pMenuButton->MouseClick(mousePos);
		if (m_pMenuButton->CheckClicked())
		{
			levelManager.ResetLevel(levelManager.GetCurrentLevel());
			state = GameState::startMenu;
			m_pMenuButton->ResetButton();
		}
		break;
	case GameState::win:
		switch (int(level))
		{
		case 1:
			m_pLevel1Button->SetLevelCompleted();
			break;
		case 2:
			m_pLevel2Button->SetLevelCompleted();
			break;
		case 3:
			m_pLevel2Button->SetLevelCompleted();
			break;
		}
		m_pMenuButton->MouseClick(mousePos);
		if (m_pMenuButton->CheckClicked())
		{
			levelManager.ResetLevel(levelManager.GetCurrentLevel());
			state = GameState::startMenu;
			m_pMenuButton->ResetButton();
		}
		m_pResumeButton->MouseClick(mousePos);
		if (m_pResumeButton->CheckClicked())
		{
			state = GameState::selectLevelMenu;
			m_pResumeButton->ResetButton();
		}
		break;
	}
}

void MenuManager::Update(float elapsedSec, const Level& level)
{
	switch (int(level))
	{
	case 1:
		m_pLevel1Button->Update(elapsedSec);
		break;
	case 2:
		m_pLevel2Button->Update(elapsedSec);
		break;
	case 3:
		m_pLevel3Button->Update(elapsedSec);
		break;
	}
}


void MenuManager::SetGameState(GameState state)
{
	m_GameState = state;
}

MenuManager::GameState MenuManager::GetGameState() const
{
	return m_GameState;
}


