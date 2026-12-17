#include "enemy.h"


void EnemiesManager::Draw(int TEXTURE_SCALE)
{

	for (const auto& enemy : enemy)
	{
		DrawTextureEx(
			currentCrabTexture,
			{ enemy.x, enemy.y },
			0,
			TEXTURE_SCALE,
			WHITE
		);

		// Show hitboxes
		// DrawRectangle(enemy.hitbox.x, enemy.hitbox.y, enemy.hitbox.width, enemy.hitbox.height, RED);
	}
}

EnemiesManager::EnemiesManager(int TEXTURE_SCALE)
{
	

	currentLevel = 1;

	// Lvl Key
	// . Space
	// C Crab
	// S Squid
	// O Octopus
	levels = {
		//Lvl1
		{
			"CCCCCCCCCCCC",
			"CCCCCCCCCCCC",
			"CCCCCCCCCCCC",
			"CCCCCCCCCCCC",
		}
	};

	currentCrabTexture = crabTexture[0];
	enemyVectorStartingSize = 0;
	speed = 2.0f;
	SetupLevel(TEXTURE_SCALE);
	timer = 0.0f;

}

EnemiesManager::~EnemiesManager()
{
	for (int i = 0; i < 3; i++)
	{
		UnloadTexture(crabTexture[i]);
	}
}

void EnemiesManager::Update()
{
	if (enemyVectorStartingSize > 0)
	{
		float remainingRatio = (float)enemy.size() / (float)enemyVectorStartingSize;
		speed = (0.8f + (1.2f * remainingRatio)) / (float)currentLevel;
	}

	timer += GetFrameTime();

	if (timer >= speed)
	{
		if (currentCrabTexture.id == crabTexture[0].id)
		{
			currentCrabTexture = crabTexture[1];
		}
		else
		{
			currentCrabTexture = crabTexture[0];
		}

		timer = 0;
	}
}

void EnemiesManager::SetupLevel(int TEXTURE_SCALE)
{
	const auto& activeMap = levels[currentLevel - 1];

	for (int row = 0; row < activeMap.size(); row++)
	{
		for (int collum = 0; collum < activeMap[row].size(); collum++)
		{
			char tile = activeMap[row][collum];

			if (tile == 'C')
			{
				float spriteWidth = crabTexture[0].width * TEXTURE_SCALE;
				float spriteHeight = crabTexture[0].height * TEXTURE_SCALE;

				float spacingX = spriteWidth + 2.0f;
				float spacingY = spriteHeight + 2.0f;

				enemy.push_back({
					Enemies::Crab,
					(float)collum * spacingX,
					(float)row * spacingY,
					{ (float)collum * spacingX + 15.0f,
					(float)row * spacingY + 15.0f,
					spriteWidth - 30.0f,
					spriteHeight - 30.0f
					}
					});
			}
		}
	}
	enemyVectorStartingSize = (int)enemy.size();
	float rightMostX = 0.0f;
	for (const auto& e : enemy)
	{
		if (e.x > rightMostX)
		{
			rightMostX = e.x;
		}
	}
	float spriteWidth = crabTexture[0].width * TEXTURE_SCALE;
	rightMostX += spriteWidth;

	float moveFactor = ((float)GetScreenWidth() - rightMostX) / 2.0f;


	for (auto& e : enemy)
	{
		e.x += moveFactor;
		e.y += 100.0f;

		e.hitbox.x += moveFactor;
		e.hitbox.y += 100.0f;
	}
}


	


