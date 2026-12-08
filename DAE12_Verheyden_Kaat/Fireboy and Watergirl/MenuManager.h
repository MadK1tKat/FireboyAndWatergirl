#pragma once
#include <memory>
class MenuButton;
class Player;
class LevelButton;
class Texture;
class SoundStream;
class SoundEffect;
class LevelManager;

class MenuManager final
{
public:
	enum class GameState
	{
		startMenu = 0, settings = 1, selectLevelMenu = 2, level = 3, pauseMenu = 4, gameOver = 5, win = 6
	};
	

	enum class Level
	{
		Level1 = 1, Level2 = 2, Level3 = 3
	};

	explicit MenuManager(const Rectf& viewPort) ;							//constructor
	explicit MenuManager(const MenuManager& other) = delete;				//copy contructor
	MenuManager& operator=(const MenuManager& other) = delete;				//copy assignment
	explicit MenuManager(MenuManager&& other) = delete;						//move contructor
	MenuManager& operator=(MenuManager&& other) = delete;					//move assignemnt
	~MenuManager();															//destructor

	void Draw(const GameState& state, const Level& level) const;
	void Click(GameState& state, Level& level, const Vector2f& mousePos, LevelManager& levelManager);
	void Update(float elapsedSec, const Level& level);

	void SetGameState(GameState state);
	GameState GetGameState() const;

private:
	MenuButton* m_pSettingsButton{}, * m_pSettingsPauseButton{},*m_pButton{}, * m_pPauseButton{}, * m_pStartButton{}, * m_pBackButton{}, * m_pRetryButton{},
		* m_pPause{}, * m_pEndButton{}, * m_pResumeButton{ }, * m_pSoundButton{}, * m_pMusicButton{}, * m_pGameOver{}, * m_pMenuButton{};

	LevelButton* m_pLevel1Button{}, * m_pLevel2Button{}, * m_pLevel3Button{};
	//std::vector<LevelButton*> m_pLevelButtons{};
	SoundStream* m_pMenuMusic{};
	SoundEffect* m_pSoundEffects{};

	//static Texture* m_pImgMenu;
	static inline std::weak_ptr<Texture> s_SharedMenuImg;  //lets u define a static member inside the header
	std::shared_ptr<Texture> m_pImgMenu;
	//OR std::unique_ptr<Texture> m_pImgMenu; //and in MenuManager.cpp constructor //m_pImgMenu = std::make_unique<Texture>("Menu_Pause.png"); 
	//then can delete weak_ptr and code in ~destructor
	//u only create 1 menuManager so the tex never actually gets shared so ^ == better actaully 

	static Rectf m_DstRectMenu;
	GameState m_GameState{ GameState::startMenu }; 
	//static int m_NumOfMenus;
	Rectf m_ViewPort{};

	bool m_SoundsEffects{true};
};