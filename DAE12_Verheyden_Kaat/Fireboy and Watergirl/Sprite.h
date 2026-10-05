#pragma once
class Texture;

class Sprite final
{
public:
	explicit Sprite(const std::string& path, int numCols, int numFrames, float numSecVisible = .05f, int startFrame = 0);		//Constructor
	explicit Sprite(const Sprite& otherSprite) = delete;			//Copy contructor
	Sprite& operator=(const Sprite& otherSprite) = delete;			//Copy Assignment
	explicit Sprite(Sprite&& other) = delete;						//Move contructor
	Sprite& operator=(Sprite&& other) = delete;						//Move Assignemnt
	virtual ~Sprite();												//Deconstructor

	//example: void Draw() const;  what the complier makes of it> void Draw(Sprite* const this) const;
	void Draw(const Vector2f& position, float scale = 1.f, bool isFlipped = false) const;
	void Draw(const Rectf& bounds, float scale = 1.f, bool isFlipped = false) const;
	void Draw(const Rectf& bounds, int numFrame) const;
	void Draw(const Rectf& bounds, int numFrame, float angle) const;
	
	void Update(float elapsedSec, int startFrame, int frameCount);
	void Update(float elapsedSec, int startFrame);
	void Update(int startframe, float elapsedsec);
	void Update(float elapsedSec);

	//Accessors 
	float GetFrameHeight() const;
	float GetFrameWidth() const;
	Rectf GetTextureBounds() const;
	int GetRow() const;

	//Mutators 
	void SetFrame(int numberFrame);
	

private:
	int GetRow(int frameNr) const;
	int GetColumn(int frameNr) const;

	//Data Members
	Texture* m_pTexture{};
	int m_Cols{};  //for the operator=(const)
	const int m_StartFrame{};
	int m_Frames{}; 
	float m_SecondsPerFrame{}; 
	float m_AccumulatedSeconds{};
	int m_CurrentFrameIdx{};
	
};

