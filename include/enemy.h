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
	int health;
	Texture2D texture[2];
};

struct EnemyBullet
{
	Texture2D bulletTexture;
	float x;
	float y;
	int TEXTURE_SCALE;
	Rectangle hitbox;
};


class EnemiesManager
{
public:
	void SetupLevel(int TEXTURE_SCALE);
	void Draw(int TEXTURE_SCALE);
	EnemiesManager(int TEXTURE_SCALE);
	~EnemiesManager();
	int currentLevel;
	void Update(int TEXTURE_SCALE);
	float speed;
	std::vector<Enemies> enemy;
	std::vector<EnemyBullet> enemyBullet;
	int numOfLevels;
	
private:
	std::vector<std::vector<std::string>> levels;
	
	Texture2D crabTexture[2] = {
		LoadTexture(RESOURCES_PATH "Crab/ArmDown.png"),
		LoadTexture(RESOURCES_PATH "Crab/ArmUp.png")
	};
	Texture2D octopusTexture[2] = {
		LoadTexture(RESOURCES_PATH "Octopus/Octopus1.png"),
		LoadTexture(RESOURCES_PATH "Octopus/Octopus2.png")
	};
	Texture2D squidTexture[2] = {
		LoadTexture(RESOURCES_PATH "Squid/Squid1.png"),
		LoadTexture(RESOURCES_PATH "Squid/Squid2.png")
	};
	Texture2D currentCrabTexture;
	Texture2D currentOctopusTexture;
	Texture2D currentSquidTexture;
	
	Enemies enemies;
	
	float timer;
	int direction;
	float enemyVectorStartingSize;
	void Shoot(int TEXTURE_SCALE, Enemies& shooter);
	float padding;
	Texture2D bulletTexture = LoadTexture(RESOURCES_PATH "EnemyBullet.png");
	
};