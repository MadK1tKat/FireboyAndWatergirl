#include "pch.h"
#include "LevelManager.h"
#include "Button.h"
#include "Platform.h"
#include "Levers.h"
#include "Liquid.h"
#include "Pickup.h"
#include "SoundEffect.h"
#include "PhysicsCube.h"
#include "FinalDoors.h"
#include "Player.h"
#include "ChainPlatform.h"
#include "Fan.h"
#include <iostream>

#include <concepts>
#include <vector>

LevelManager::LevelManager(const Rectf& viewPort)
	: m_ViewPort{ viewPort }
	, m_pFireboy{ new Player{"Fireboy", Vector2f(300,250)} }
	, m_pWatergirl{ new Player{"WaterGirl", Vector2f(400,250) } }
	, m_pFinalDoors{ new FinalDoors{ Vector2f{0,0}, Vector2f{0,0} } }
	, m_CurrLvlNumber{1}
{
	m_Parser.GetVerticesFromSvgFile("Level_1.svg", m_Level1Collision);
	m_Parser.GetVerticesFromSvgFile("Level_2.svg", m_Level2Collision);
	m_Parser.GetVerticesFromSvgFile("Level_3_1.svg", m_Level3Collision);

	InitLevel1();
	InitLevel2();
	InitLevel3();

	m_CurrLevelCollision = m_Level1Collision;
}

void LevelManager::Draw() const
{
	switch (m_CurrLvlNumber)
	{
	case 1:
		DrawLevel1();
		break;
	case 2:
		DrawLevel2();
		break;
	case 3:
		DrawLevel3();
		break;
	}
	
	if (m_Debug) {
		DebugDrawLevel(m_CurrLevelCollision);
	}
}

void LevelManager::DebugDrawLevel(std::vector<std::vector<Vector2f>>const& currLevel) const
{
	utils::SetColor(Color4f(1, 1, 1, 1));
	for (std::vector<Vector2f>const& level : currLevel)
	{
		for (size_t i{ 0 }; i < level.size() - 1; i++)
		{
			utils::DrawLine(level[i], level[i + 1]);
		}
		utils::DrawLine(level[level.size() - 1], level[0]);
	}
}
void LevelManager::DebugClick(const Vector2f& mousePos)
{
	if (m_Debug) {
		m_pFireboy->SetPositionDebug(mousePos);
		m_pWatergirl->SetPositionDebug(mousePos);
	}
}

void LevelManager::InitLevel1()
{
	m_pPinkButton1Lvl1 = std::make_unique<Button>(GameObject::ColorsObjects::pink, Vector2f{m_ViewPort.width * 0.33f,m_ViewPort.height * 0.68f} );
	m_pPinkButton2Lvl1 = std::make_unique<Button>(GameObject::ColorsObjects::pink, Vector2f{m_ViewPort.width * 0.87f,m_ViewPort.height * 0.85f} );
	m_pPinkPlatformLvl1 = std::make_unique<Platform>(Platform::Orient::horizontal, GameObject::ColorsObjects::pink, Vector2f{m_ViewPort.width * 0.975f,m_ViewPort.height * 0.76f}, Vector2f{m_ViewPort.width * 0.975f,m_ViewPort.height * 0.642f},true );
	m_pYellowPlatformLvl1 = std::make_unique<Platform>(Platform::Orient::horizontal, GameObject::ColorsObjects::yellow, Vector2f{m_ViewPort.width * 0.105f,m_ViewPort.height * 0.64f}, Vector2f{m_ViewPort.width * 0.105f,m_ViewPort.height * 0.525f}, false );
	m_pYellowLeverLvl1 = std::make_unique<Levers>(GameObject::ColorsObjects::yellow, Vector2f{m_ViewPort.width * 0.3f,m_ViewPort.height * 0.475f} );
	m_pCubeLvl1 = std::make_unique<PhysicsCube>(Vector2f{m_ViewPort.width * 0.615f, m_ViewPort.height * 0.938f } );
	
	m_ButtonLinksLvl1.push_back(ButtonLink{ m_pPinkButton1Lvl1.get(), m_pPinkButton2Lvl1.get(), m_pPinkPlatformLvl1.get() });
	m_LeverLinksLvl1.push_back(LeverLink{ m_pYellowLeverLvl1.get(), m_pYellowPlatformLvl1.get() });

	//m_pPickupsLvl1.push_back(new Pickup{ Vector2f{m_ViewPort.width * 0.585f,m_ViewPort.height * 0.15f},		Fire });  //OLD VERSION WITHOUT UNIQUE POINTER
	m_pPickupsLvl1.push_back(std::make_unique<Pickup>(Vector2f{m_ViewPort.width * 0.585f,m_ViewPort.height * 0.15f},		Fire ));
	m_pPickupsLvl1.push_back(std::make_unique<Pickup>(Vector2f{m_ViewPort.width * 0.24f,	m_ViewPort.height * 0.69f },	Fire ));
	m_pPickupsLvl1.push_back(std::make_unique<Pickup>(Vector2f{m_ViewPort.width * 0.36f,	m_ViewPort.height * 1.15f },	Fire ));
	m_pPickupsLvl1.push_back(std::make_unique<Pickup>(Vector2f{m_ViewPort.width * 0.8f,m_ViewPort.height * 0.15f},			Water ));
	m_pPickupsLvl1.push_back(std::make_unique<Pickup>(Vector2f{m_ViewPort.width * 0.64f,	m_ViewPort.height * 0.64f},		Water ));
	m_pPickupsLvl1.push_back(std::make_unique<Pickup>(Vector2f{m_ViewPort.width * 0.65f,	m_ViewPort.height * 1.06f},		Water ));
	m_pPickupsLvl1.push_back(std::make_unique<Pickup>(Vector2f{m_ViewPort.width * 0.12f,	m_ViewPort.height * 1.015f },	Water	));

	m_pLiquidsLvl1.push_back(std::make_unique<Liquid>(Toxic,	Vector2f{m_ViewPort.width * 0.72f, m_ViewPort.height * 0.355f}, Liquid::Size::small ));
	m_pLiquidsLvl1.push_back(std::make_unique<Liquid>(Water,	Vector2f{m_ViewPort.width * 0.77f, m_ViewPort.height * 0.105f}, Liquid::Size::small ));
	m_pLiquidsLvl1.push_back(std::make_unique<Liquid>(Fire,		Vector2f{m_ViewPort.width * 0.56f, m_ViewPort.height * 0.105f}, Liquid::Size::small ));

	m_pPinkPlatformLvl1->SetPlaceInVector(int(m_Level1Collision.size()));
	m_Level1Collision.push_back(m_pPinkPlatformLvl1->GetCollision());
	m_pYellowPlatformLvl1->SetPlaceInVector(int(m_Level1Collision.size()));
	m_Level1Collision.push_back(m_pYellowPlatformLvl1->GetCollision());
	m_Level1Collision.push_back(m_pYellowLeverLvl1->GetCollisionBase());
	m_pYellowLeverLvl1->SetPlaceInVector(int(m_Level1Collision.size()));
	m_Level1Collision.push_back(m_pYellowLeverLvl1->GetCollision());

	m_pCubeLvl1->SetPlaceInVector(int(m_Level1Collision.size()));
	m_Level1Collision.push_back(m_pCubeLvl1->GetCollision());

}
void LevelManager::InitLevel2()
{
	const Rectf viewPort{ m_ViewPort };

	//m_pWhiteButton1Lvl2= new Button{GameObject::ColorsObjects::white,	Vector2f{viewPort.width * 0.2f,		viewPort.height * 0.45f}} ;
	m_pWhiteButton1Lvl2= std::make_unique<Button>(GameObject::ColorsObjects::white,	Vector2f{viewPort.width * 0.2f,		viewPort.height * 0.45f}	) ;
	m_pWhiteButton2Lvl2=  std::make_unique<Button>(GameObject::ColorsObjects::white,	Vector2f{viewPort.width * 0.85f,	viewPort.height * 0.45f}) ;
	m_pGreenButton1Lvl2=  std::make_unique<Button>(GameObject::ColorsObjects::green,	Vector2f{viewPort.width * 0.75f,	viewPort.height * 1.05f}) ;
	m_pGreenButton2Lvl2 = std::make_unique<Button>(GameObject::ColorsObjects::green, Vector2f{viewPort.width * 0.33f,	viewPort.height * 1.05f}	);

	m_pWhitePlatformLvl2= std::make_unique<Platform>(Platform::Orient::vertical, GameObject::ColorsObjects::white, Vector2f{viewPort.width * 0.57f,viewPort.height * 0.45f}, Vector2f{viewPort.width * 0.57f,viewPort.height * 0.65f},true	) ;
	m_pGreenPlatformLvl2= std::make_unique<Platform>(Platform::Orient::horizontal, GameObject::ColorsObjects::green, Vector2f{viewPort.width * 0.63f,viewPort.height * 1.005f}, Vector2f{viewPort.width * 0.5f,viewPort.height * 1.005f},true) ;
	
	m_ButtonLinksLvl2.push_back(ButtonLink{ m_pWhiteButton1Lvl2.get(), m_pWhiteButton2Lvl2.get(), m_pWhitePlatformLvl2.get() });
	m_ButtonLinksLvl2.push_back(ButtonLink{ m_pGreenButton1Lvl2.get(), m_pGreenButton2Lvl2.get(), m_pGreenPlatformLvl2.get() });

	m_pChainPlatform1Lvl2 = std::make_unique<ChainPlatform>(Vector2f{viewPort.width * 0.7f,viewPort.height * 0.74f} );
	m_pChainPlatform2Lvl2 = std::make_unique<ChainPlatform>(Vector2f{viewPort.width * 0.34f,viewPort.height * 0.74f} );
	

	const Liquid::Size size{ Liquid::Size::big };
	m_pLiquidsLvl2.push_back(std::make_unique<Liquid>(Toxic,	Vector2f{viewPort.width * 0.283f, viewPort.height * 0.622f}, size ));
	m_pLiquidsLvl2.push_back(std::make_unique<Liquid>(Toxic,	Vector2f{viewPort.width * 0.62f, viewPort.height * 0.622f}, size ));

	m_pLiquidsLvl2.push_back(std::make_unique<Liquid>(Water,	Vector2f{viewPort.width * 0.635f, viewPort.height * 0.105f}, size ));
	m_pLiquidsLvl2.push_back(std::make_unique<Liquid>(Water,	Vector2f{viewPort.width * 0.235f, viewPort.height * 0.225f}, size ));
	m_pLiquidsLvl2.push_back(std::make_unique<Liquid>(Fire,		Vector2f{viewPort.width * 0.235f, viewPort.height * 0.105f}, size	  ));
	m_pLiquidsLvl2.push_back(std::make_unique<Liquid>(Fire,		Vector2f{viewPort.width * 0.635f, viewPort.height * 0.225f}, size	  ));
	

	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{ viewPort.width * 0.26f, viewPort.height * 0.24f},	Water ));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.36f, viewPort.height * 0.24f},	Water));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.26f, viewPort.height * 0.12f},	Fire ));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.36f, viewPort.height * 0.12f},	Fire ));

	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.765f, viewPort.height * 0.24f},	Fire  ));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.665f, viewPort.height * 0.24f},	Fire  ));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.665f, viewPort.height * 0.12f},	Water ));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.765f, viewPort.height * 0.12f},	Water ));


	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.29f, viewPort.height * 0.47f},	Water ));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.42f, viewPort.height * 0.47f},	Fire  ));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.665f, viewPort.height * 0.47f},	Water ));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.765f, viewPort.height * 0.47f},	Fire  ));

	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.515f, viewPort.height * 0.69f},	Fire  ));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.575f, viewPort.height * 0.69f},	Water ));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.515f, viewPort.height * 1.05f},	Fire  ));
	m_pPickupsLvl2.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.575f, viewPort.height * 1.05f},	Water ));

	m_pWhitePlatformLvl2->SetPlaceInVector(int(m_Level2Collision.size()));
	m_Level2Collision.push_back(m_pWhitePlatformLvl2->GetCollision());
	m_pGreenPlatformLvl2->SetPlaceInVector(int(m_Level2Collision.size()));
	m_Level2Collision.push_back(m_pGreenPlatformLvl2->GetCollision());
	
	m_pChainPlatform1Lvl2->SetPlaceInVector(int(m_Level2Collision.size()));
	m_Level2Collision.push_back(m_pChainPlatform1Lvl2->GetCollision());
	m_pChainPlatform2Lvl2->SetPlaceInVector(int(m_Level2Collision.size()));
	m_Level2Collision.push_back(m_pChainPlatform2Lvl2->GetCollision());
}
void LevelManager::InitLevel3()
{
	const Rectf viewPort{ m_ViewPort };
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.235f, viewPort.height * 0.12f},	Fire  ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.335f, viewPort.height * 0.12f},	Fire  ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.41f, viewPort.height * 0.19f},	Fire  ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.235f, viewPort.height * 0.36f},	Water ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.335f, viewPort.height * 0.36f},	Water ));
				   

	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.715f, viewPort.height * 0.12f},	Water ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.815f, viewPort.height * 0.12f},	Water ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.65f, viewPort.height * 0.19f},	Water ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.815f, viewPort.height * 0.36f},	Fire  ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.715f, viewPort.height * 0.36f},	Fire  ));
				   
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.345f, viewPort.height * 0.715f},	Fire  ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.715f, viewPort.height * 0.715f},	Water ));
				   
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.45f, viewPort.height * 0.83f}, Water  ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.61f, viewPort.height * 0.83f}, Fire	));
				   
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.4f, viewPort.height * 1.08f}, Water  ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.66f, viewPort.height * 1.08f}, Fire  ));
				   
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.11f, viewPort.height * 0.81f}, Water  ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.11f, viewPort.height * 0.91f}, Water  ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.11f, viewPort.height * 1.01f}, Water  ));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.945f, viewPort.height * 0.81f}, Fire	));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.945f, viewPort.height * 0.91f}, Fire	));
	m_pPickupsLvl3.push_back(std::make_unique<Pickup>(Vector2f{viewPort.width * 0.945f, viewPort.height * 1.01f}, Fire	));
	
	const Liquid::Size size{ Liquid::Size::big };
	m_pLiquidsLvl3.push_back(std::make_unique<Liquid>( Water,	Vector2f{viewPort.width * 0.7f, viewPort.height * 0.105f}, size		));
	m_pLiquidsLvl3.push_back(std::make_unique<Liquid>( Water,	Vector2f{viewPort.width * 0.235f, viewPort.height * 0.34f}, size	));
	m_pLiquidsLvl3.push_back(std::make_unique<Liquid>( Fire,	Vector2f{viewPort.width * 0.235f, viewPort.height * 0.105f}, size	));
	m_pLiquidsLvl3.push_back(std::make_unique<Liquid>( Fire,	Vector2f{viewPort.width * 0.7f, viewPort.height * 0.34f}, size		));
	
	m_pLiquidsLvl3.push_back(std::make_unique<Liquid>( Fire,	Vector2f{viewPort.width * 0.305f, viewPort.height * 0.7f}, Liquid::Size::small	));
	m_pLiquidsLvl3.push_back(std::make_unique<Liquid>( Water,	Vector2f{viewPort.width * 0.7f, viewPort.height * 0.7f}, Liquid::Size::small	));

	m_pFans.push_back(std::make_unique<Fan>(Vector2f{ viewPort.width * 0.098f, viewPort.height * 0.625f }));
	m_pFans.push_back(std::make_unique<Fan>(Vector2f{viewPort.width*0.945f, viewPort.height * 0.625f}));
}

void LevelManager::DrawLevel1() const
{
	m_pFinalDoors->Draw();
	
	//for (const Pickup* pickUp : m_pPickupsLvl1) {	pickUp->Draw();	}
	//for (const std::unique_ptr<Pickup>& pickUp : m_pPickupsLvl1) pickUp->Draw();
	for (const auto& pickUp : m_pPickupsLvl1) pickUp->Draw();

	//for (const Liquid* liquids : m_pLiquidsLvl1){	liquids->Draw(); }
	for(const auto& liquid : m_pLiquidsLvl1) liquid->Draw();
	
	
	m_pPinkPlatformLvl1->Draw();
	m_pYellowPlatformLvl1->Draw();
	m_pFireboy->Draw();
	m_pWatergirl->Draw();

	
	m_pPinkButton1Lvl1->Draw();
	m_pPinkButton2Lvl1->Draw();
	
	m_pYellowLeverLvl1->Draw();
	m_pCubeLvl1->Draw();
}
void LevelManager::DrawLevel2() const
{
	m_pFinalDoors->Draw();
	/*for (const Pickup* pickUps : m_pPickupsLvl2)
	{ pickUps->Draw();	}*/
	//for(const std::unique_ptr<Pickup>&pickUp : m_pPickupsLvl2) pickUp->Draw();
	for(const auto& pickUp : m_pPickupsLvl2) pickUp->Draw();

	//for (const Liquid* liquids : m_pLiquidsLvl2){	liquids->Draw(); }
	for (const auto& liquid : m_pLiquidsLvl2) liquid->Draw();

	
	m_pChainPlatform1Lvl2->Draw();
	m_pChainPlatform2Lvl2->Draw();
	
	m_pWhitePlatformLvl2->Draw();
	m_pGreenPlatformLvl2->Draw();
	m_pFireboy->Draw();
	m_pWatergirl->Draw();
	
	m_pWhiteButton1Lvl2->Draw();
	m_pWhiteButton2Lvl2->Draw();
	m_pGreenButton1Lvl2->Draw();
	m_pGreenButton2Lvl2->Draw();
}
void LevelManager::DrawLevel3() const
{
	m_pFinalDoors->Draw();
	/*for (const Pickup* pickUps : m_pPickupsLvl3)
	{ pickUps->Draw(); }*/
	//for (const std::unique_ptr<Pickup>& pickUp : m_pPickupsLvl3) pickUp->Draw();
	for (const auto& pickUp : m_pPickupsLvl3) pickUp->Draw();

	m_pFireboy->Draw();
	m_pWatergirl->Draw();

	//for (const Liquid* liquids : m_pLiquidsLvl3){	liquids->Draw(); }
	for (const auto& liquid : m_pLiquidsLvl3) liquid->Draw();
	//for (const Fan* fans : m_pFans)
	for (const auto& fan : m_pFans) fan->Draw();
}


void LevelManager::Update(float elapsedSec, MenuManager::GameState& menuState, bool& win)
{
	UpdatePlayers(elapsedSec, menuState);
	switch (m_CurrLvlNumber)
	{
	case 1:
		UpdateLvl1(elapsedSec);
		break;
	case 2:
		UpdateLvl2(elapsedSec);
		break;
	case 3:
		UpdateLvl3(elapsedSec);
		break;
	}
	m_pFinalDoors->Update(elapsedSec, *m_pWatergirl, *m_pFireboy, win);
}
void LevelManager::UpdateLvl1(float elapsedSec)
{
	//for (Pickup* pickUps : m_pPickupsLvl1)
	//for (const std::unique_ptr<Pickup>& pickUps : m_pPickupsLvl1)
	//works with const bcs im changing things in the class, Im not changing the vector
	for (const auto& pickUp : m_pPickupsLvl1) pickUp->PickUp(*m_pFireboy, *m_pWatergirl);

	//for (Liquid* liquids : m_pLiquidsLvl1)
	for (auto& liquid : m_pLiquidsLvl1) liquid->Update(elapsedSec, *m_pFireboy, *m_pWatergirl);
	
	m_pCubeLvl1->Update(elapsedSec, *m_pFireboy, *m_pWatergirl, m_CurrLevelCollision);
	
	const Rectf boundsFire{ m_pFireboy->GetBounds() };
	const Rectf boundsWater{ m_pWatergirl->GetBounds() };
	
	
	/*bool buttonPinkPressed{ false };
	if (m_pPinkButton1Lvl1->CheckButton() || m_pPinkButton2Lvl1->CheckButton())
	{	buttonPinkPressed = true;	}
	else { buttonPinkPressed = false; }*/
	//const bool buttonPinkPressed{ m_pPinkButton1Lvl1->CheckButton() || m_pPinkButton2Lvl1->CheckButton() };
	
	/*m_pPinkButton1Lvl1->Update(boundsFire, boundsWater);
	m_pPinkButton2Lvl1->Update(boundsFire, boundsWater);
	const bool buttonPinkPressed{ AnyPressed(m_pPinkButton1Lvl1, m_pPinkButton2Lvl1) };
	m_pPinkPlatformLvl1->Update(elapsedSec, buttonPinkPressed, m_CurrLevelCollision);*/
	for (const ButtonLink& link : m_ButtonLinksLvl1) {
		UpdateButtonPlatform(elapsedSec, link.pButton1, link.pButton2, link.pPlatform, boundsFire, boundsWater);
	}


	///Yellow Lever
	/*bool leverYellowPressed{ false };
	if (m_pYellowLeverLvl1->CheckLever()){	leverYellowPressed = true;	}
	else { leverYellowPressed = false; }*/
	/*m_pYellowLeverLvl1->Update(elapsedSec, boundsFire, boundsWater, m_CurrLevelCollision);
	const bool leverYellowPressed{ m_pYellowLeverLvl1->CheckLever() };
	m_pYellowPlatformLvl1->Update(elapsedSec, leverYellowPressed, m_CurrLevelCollision);*/
	for (const LeverLink& link : m_LeverLinksLvl1) {
		UpdateLeverPlatform(elapsedSec, link.pLever1, link.pPlatform, boundsFire, boundsWater);
	}

}
void LevelManager::UpdateLvl2(float elapsedSec)
{
	const Rectf boundsFire{ m_pFireboy->GetBounds() };
	const Rectf boundsWater{ m_pWatergirl->GetBounds() };
	//for (Pickup* pickUps : m_pPickupsLvl2)
	//for (std::unique_ptr<Pickup>& pickUps : m_pPickupsLvl2)
	for (const auto& pickUp : m_pPickupsLvl2) pickUp->PickUp(*m_pFireboy, *m_pWatergirl);
	
	//for (Liquid* liquids : m_pLiquidsLvl2)
	for (auto& liquid : m_pLiquidsLvl2) liquid->Update(elapsedSec, *m_pFireboy, *m_pWatergirl);


	m_pChainPlatform1Lvl2->Update(elapsedSec, *m_pFireboy, *m_pWatergirl, m_CurrLevelCollision);
	m_pChainPlatform2Lvl2->Update(elapsedSec, *m_pFireboy, *m_pWatergirl, m_CurrLevelCollision);

	/*bool buttonWhitePressed{ false };
	if (m_pWhiteButton1Lvl2->CheckButton() || m_pWhiteButton2Lvl2->CheckButton())
	{	buttonWhitePressed = true;	}	else { buttonWhitePressed = false; }*/
	/*const bool buttonWhitePressed{ m_pWhiteButton1Lvl2->CheckButton() || m_pWhiteButton2Lvl2->CheckButton() };
	m_pWhiteButton1Lvl2->Update(boundsFire, boundsWater);
	m_pWhiteButton2Lvl2->Update(boundsFire, boundsWater);
	m_pWhitePlatformLvl2->Update(elapsedSec, buttonWhitePressed, m_CurrLevelCollision);*/
	//UpdateButtonPlatform(elapsedSec, m_pWhiteButton1Lvl2, m_pWhiteButton2Lvl2, m_pWhitePlatformLvl2, boundsFire, boundsWater);

	/*bool buttonGreenPressed{ false };
	if (m_pGreenButton1Lvl2->CheckButton() || m_pGreenButton2Lvl2->CheckButton())
	{ buttonGreenPressed = true; } else { buttonGreenPressed = false; }*/
	/*const bool buttonGreenPressed{ m_pGreenButton1Lvl2->CheckButton() || m_pGreenButton2Lvl2->CheckButton() };
	m_pGreenButton1Lvl2->Update(boundsFire, boundsWater);
	m_pGreenButton2Lvl2->Update(boundsFire, boundsWater);
	m_pGreenPlatformLvl2->Update(elapsedSec, buttonGreenPressed, m_CurrLevelCollision);*/
	//UpdateButtonPlatform(elapsedSec, m_pGreenButton1Lvl2, m_pGreenButton2Lvl2, m_pGreenPlatformLvl2, boundsFire, boundsWater);
	for (const ButtonLink& link : m_ButtonLinksLvl2) {
		UpdateButtonPlatform(elapsedSec, link.pButton1, link.pButton2, link.pPlatform, boundsFire, boundsWater);
	}
}
void LevelManager::UpdateLvl3(float elapsedSec)
{
	//for (Pickup* pickUps : m_pPickupsLvl3)
	//for (std::unique_ptr<Pickup>& pickUp : m_pPickupsLvl3) 
	for (const auto& pickUp : m_pPickupsLvl3) pickUp->PickUp(*m_pFireboy, *m_pWatergirl);

	//for (Liquid* liquids : m_pLiquidsLvl3)
	for (auto& liquid : m_pLiquidsLvl3) liquid->Update(elapsedSec, *m_pFireboy, *m_pWatergirl);

	//for (Fan* fans : m_pFans)
	for (auto& fan : m_pFans) fan->Update(elapsedSec, *m_pFireboy, *m_pWatergirl);
}
void LevelManager::UpdatePlayers(float elapsedSec, MenuManager::GameState& menuState)
{
	const Uint8* pStates = SDL_GetKeyboardState(nullptr);
	if (pStates[SDL_SCANCODE_1])
	{
		m_Debug = !m_Debug;
	}

	m_pFireboy->Update(elapsedSec, GetCurrLevelCollision());
	if (pStates[SDL_SCANCODE_UP])
	{
		if (m_pFireboy->IsGrounded()) {
			m_pFireboy->SetMovementState(Player::MovementState::jump);

		}
	}
	m_pFireboy->HandleMovement(elapsedSec, m_CurrLvlNumber);
	if (pStates[SDL_SCANCODE_LEFT])
	{
		m_pFireboy->SetMovementState(Player::MovementState::left);
	}
	else if (pStates[SDL_SCANCODE_RIGHT])
	{
		m_pFireboy->SetMovementState(Player::MovementState::right);
	}
	else {
		m_pFireboy->SetMovementState(Player::MovementState::none);
	}

	m_pWatergirl->Update(elapsedSec, GetCurrLevelCollision());
	if (pStates[SDL_SCANCODE_W])
	{
		if (m_pWatergirl->IsGrounded()) {
			m_pWatergirl->SetMovementState(Player::MovementState::jump);
		}
	}
	m_pWatergirl->HandleMovement(elapsedSec, m_CurrLvlNumber);
	if (pStates[SDL_SCANCODE_A])
	{
		m_pWatergirl->SetMovementState(Player::MovementState::left);
	}
	else if (pStates[SDL_SCANCODE_D])
	{
		m_pWatergirl->SetMovementState(Player::MovementState::right);
	}
	else {
		m_pWatergirl->SetMovementState(Player::MovementState::none);
	}

	if (m_pFireboy->IsAlive() == false || m_pWatergirl->IsAlive() == false)
	{
		menuState = MenuManager::GameState::gameOver;
	}
}

void LevelManager::UpdateButtonPlatform(float elapsedSec, Button* pButton1, Button* pButton2, Platform* pPlatform, const Rectf& boundsFire, const Rectf& boundsWater)
{
	pButton1->Update(boundsFire, boundsWater);
	pButton2->Update(boundsFire, boundsWater);
	//const bool pressed{ pButton1->CheckButton() || pButton2->CheckButton() };
	const bool pressed{ AnyPressed(pButton1, pButton2) };
	pPlatform->Update(elapsedSec, pressed, m_CurrLevelCollision);
}

void LevelManager::UpdateLeverPlatform(float elapsedSec, Levers* pLever1, Platform* pPlatform, const Rectf& boundsFire, const Rectf& boundsWater)
{
	pLever1->Update(elapsedSec, boundsFire, boundsWater, m_CurrLevelCollision);
	const bool leverPressed{ pLever1->CheckLever() };
	pPlatform->Update(elapsedSec, leverPressed, m_CurrLevelCollision);
}


void LevelManager::ResetLevel(const int levelNumber)
{
	m_pFireboy->ResetLife();
	m_pWatergirl->ResetLife();
	m_pFinalDoors->Reset();
	switch (levelNumber)
	{
	case 1:
		ResetLevel1();
		m_pFireboy->SetPosition(m_ViewPort.width / 7.11f, m_ViewPort.height / 5.53f);
		m_pWatergirl->SetPosition(m_ViewPort.width / 7.11f, m_ViewPort.height / 2.8f);
		break;
	case 2:
		ResetLevel2();
		m_pFireboy->SetPosition(m_ViewPort.width / 8.f, m_ViewPort.height / 5.33f);
		m_pWatergirl->SetPosition(m_ViewPort.width / 5.6f, m_ViewPort.height / 5.33f);
		break;
	case 3:
		ResetLevel3();
		m_pFireboy->SetPosition(m_ViewPort.width *0.15f, m_ViewPort.height / 5.33f);
		m_pWatergirl->SetPosition(m_ViewPort.width * 0.95f, m_ViewPort.height / 5.33f);
		break;
	}
}
void LevelManager::ResetLevel1()
{
	//for (Pickup* pickUps : m_pPickupsLvl1)
	//for (std::unique_ptr<Pickup>& pickUps : m_pPickupsLvl1) pickUps->Reset();
	for (const auto& pickUps : m_pPickupsLvl1) pickUps->Reset();
	
	m_pPinkButton1Lvl1->Reset();
	m_pPinkButton2Lvl1->Reset();
	m_pYellowLeverLvl1->Reset();
	m_pYellowPlatformLvl1->Reset(m_CurrLevelCollision);
	m_pPinkPlatformLvl1->Reset(m_CurrLevelCollision);
	m_pCubeLvl1->Reset();
}
void LevelManager::ResetLevel2()
{
	//for (Pickup* pickUps : m_pPickupsLvl2)
	//for (std::unique_ptr<Pickup>& pickUps : m_pPickupsLvl2) pickUps->Reset();
	for (const auto& pickUps : m_pPickupsLvl2) pickUps->Reset();
	
	m_pWhiteButton1Lvl2->Reset();
	m_pWhiteButton2Lvl2->Reset();
	m_pGreenButton1Lvl2->Reset();
	m_pGreenButton2Lvl2->Reset();
	m_pChainPlatform1Lvl2->Reset();
	m_pChainPlatform2Lvl2->Reset();
	m_pWhitePlatformLvl2->Reset(m_CurrLevelCollision);
	m_pGreenPlatformLvl2->Reset(m_CurrLevelCollision);
}
void LevelManager::ResetLevel3()
{
	//for (Pickup* pickUps : m_pPickupsLvl3)
	//for (std::unique_ptr<Pickup>& pickUps : m_pPickupsLvl3) pickUps->Reset();
	for (const auto& pickUps : m_pPickupsLvl3) pickUps->Reset();
}


void LevelManager::ChangeLevel(const int level)
{
	switch (level)
	{
	case 1:
		m_CurrLvlNumber = 1;
		m_CurrLevelCollision = m_Level1Collision;
		m_pFinalDoors->SetPosition(Vector2f{ m_ViewPort.width * 0.93f, m_ViewPort.height * 1.056f }, Vector2f{ m_ViewPort.width * 1.01f, m_ViewPort.height * 1.056f });
		static_assert(static_cast<int>(MenuManager::Level::Level1) == 1, "Level enum must match level numbers");
		break;
	case 2:
		m_CurrLvlNumber = 2;
		m_CurrLevelCollision = m_Level2Collision;
		m_pFinalDoors->SetPosition(Vector2f{ m_ViewPort.width * 0.12f, m_ViewPort.height * 1.047f }, Vector2f{ m_ViewPort.width * 0.2f, m_ViewPort.height * 1.047f });
		static_assert(static_cast<int>(MenuManager::Level::Level2) == 2, "Level enum must match level numbers");
		break;
	case 3:
		m_CurrLvlNumber = 3;
		m_CurrLevelCollision = m_Level3Collision;
		m_pFinalDoors->SetPosition(Vector2f{ m_ViewPort.width * 0.35f, m_ViewPort.height * 0.53f }, Vector2f{ m_ViewPort.width * 0.71f, m_ViewPort.height * 0.53f });
		static_assert(static_cast<int>(MenuManager::Level::Level3) == 3, "Level enum must match level numbers");
		break;
	}
	ResetLevel(level);
}
int LevelManager::GetCurrentLevel() const
{
	return m_CurrLvlNumber;
}

Vector2f LevelManager::GetFireboyPosition() const
{
	return m_pFireboy->GetPosition();
}
Vector2f LevelManager::GetWatergirlPosition() const
{
	return m_pWatergirl->GetPosition();
}

const std::vector<std::vector<Vector2f>>& LevelManager::GetCurrLevelCollision() const
{
	return m_CurrLevelCollision;
}

LevelManager::~LevelManager() = default;
/*LevelManager::~LevelManager() 
{
	//CleanupLvl1();
	//CleanupLvl2();
	//CleanupLvl3();
	//delete m_pFinalDoors;
	delete m_pFireboy;
	delete m_pWatergirl;
}*/
/*void LevelManager::CleanupLvl1()
{
	delete m_pPinkButton1Lvl1;
	delete m_pPinkButton2Lvl1;
	delete m_pPinkPlatformLvl1;

	delete m_pYellowPlatformLvl1;
	delete m_pYellowLeverLvl1;

	delete m_pCubeLvl1;

	for (Pickup* pickUps : m_pPickupsLvl1)
	{
		delete pickUps;
	}

	for (Liquid* liquids : m_pLiquidsLvl1)
	{
		delete liquids;
	}
}*/
/*
void LevelManager::CleanupLvl2()
{
	delete m_pChainPlatform1Lvl2;
	delete m_pChainPlatform2Lvl2;

	delete m_pWhiteButton1Lvl2;
	delete m_pWhiteButton2Lvl2;
	delete m_pGreenButton1Lvl2;
	delete m_pGreenButton2Lvl2;
	delete m_pWhitePlatformLvl2;
	delete m_pGreenPlatformLvl2;


	for (Pickup* pickUps : m_pPickupsLvl2)
	{
		delete pickUps;
	}

	for (Liquid* liquids : m_pLiquidsLvl2)
	{
		delete liquids;
	}
}
void LevelManager::CleanupLvl3()
{
	for (Pickup* pickUps : m_pPickupsLvl3)
	{
		delete pickUps;
	}

	for (Liquid* liquids : m_pLiquidsLvl3)
	{
		delete liquids;
	}
	for (Fan* fans : m_pFans)
	{
		delete fans;
	}
}*/

