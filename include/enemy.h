#include "raylib.h"
#include <vector>
#include <string>

struct Enemies
{
	enum Type
	{
		Squid,
		Crab,
		Octopus,
		UFO
	};

	Type type;

public:
	float x;
	float y; 
	Rectangle hitbox;
};

class EnemiesManager
{
public:
	void Draw(int TEXTURE_SCALE);
	EnemiesManager(int TEXTURE_SCALE);
	~EnemiesManager();
	int currentLevel;
	void Update();
	float speed;
	std::vector<Enemies> enemy;
private:
	std::vector<std::vector<std::string>> levels;
	
	Texture2D crabTexture[2] = {
		LoadTexture(RESOURCES_PATH "Crab/ArmDown.png"),
		LoadTexture(RESOURCES_PATH "Crab/ArmUp.png")
	};
	Texture2D currentCrabTexture;
	
	Enemies enemies;
	void SetupLevel(int TEXTURE_SCALE);
	float timer;
	
	float enemyVectorStartingSize;
};