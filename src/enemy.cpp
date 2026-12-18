#include "enemy.h"


void EnemiesManager::Draw(int TEXTURE_SCALE)
{

	for (const auto& enemy : enemy)
	{
		if (Enemies::Type::Crab == enemy.type)
		{
			DrawTextureEx(
				currentCrabTexture,
				{ enemy.x, enemy.y },
				0,
				TEXTURE_SCALE,
				WHITE
			);
		}
		else if (Enemies::Type::Squid == enemy.type)
		{
			DrawTextureEx(
				currentSquidTexture,
				{ enemy.x, enemy.y },
				0,
				TEXTURE_SCALE,
				WHITE
			);
		}
		else if (Enemies::Type::Octopus == enemy.type)
		{
			DrawTextureEx(
				currentOctopusTexture,
				{ enemy.x, enemy.y },
				0,
				TEXTURE_SCALE,
				WHITE
			);
		}

		// Show hitboxes
		//DrawRectangleLines(enemy.hitbox.x, enemy.hitbox.y, enemy.hitbox.width, enemy.hitbox.height, RED);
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
		// Lvl 1: Classic Wave
		{
			"OOOOOOOOOOOO",
			"CCCCCCCCCCCC",
			"CCCCCCCCCCCC",
			"SSSSSSSSSSSS",
			"SSSSSSSSSSSS"
		},

		// Lvl 2: Octopus Core (Symmetrical)
		{
			"OOOOOOOOOOOO",
			"CCCCOOOOCCCC",
			"CCCOOOOOOCCC",
			"SSSSSSSSSSSS",
			"SSCOOOOOOCSS"
		},

		// Lvl 3: Twin Columns (Center Gap)
		{
			"OOOOO..OOOOO",
			"CCCCC..CCCCC",
			"CCCCC..CCCCC",
			"SSSSS..SSSSS",
			"SSSSS..SSSSS"
		},

		// Lvl 4: Bunker Shields (Squids guarding Octopuses)
		{
			"OO.OO..OO.OO",
			"CC.CC..CC.CC",
			"CCCCCCCCCCCC",
			"SS.SS..SS.SS",
			"SSSSSSSSSSSS"
		},

		// Lvl 5: The V-Wedge
		{
			"OOOOOOOOOOOO",
			".CCCCCCCCCC.",
			"..CCCCCCCC..",
			"...SSSSSS...",
			"....SSSS...."
		},

		// Lvl 6: Checkerboard Swarm
		{
			"O.O.O.O.O.O.",
			".C.C.C.C.C.C",
			"C.C.C.C.C.C.",
			".S.S.S.S.S.S",
			"S.S.S.S.S.S."
		},

		// Lvl 7: Fortress Walls (Tough outer flanks)
		{
			"OO.OOOOOO.OO",
			"CC.CCCCCC.CC",
			"CC.SSSSSS.CC",
			"CC.SSSSSS.CC",
			"CC........CC"
		},

		// Lvl 8: Diamond Armada
		{
			".....OO.....",
			"...CCOOCC...",
			".CCCCOOCCCC.",
			"...SSSSSS...",
			".....SS....."
		},

		// Lvl 9: Crab & Octopus Phalanx
		{
			"OOOOOOOOOOOO",
			"OOOOOOOOOOOO",
			"CCCCCCCCCCCC",
			"CCCCCCCCCCCC",
			"SS..CCCC..SS"
		},

		// Lvl 10: Final Boss Swarm
		{
			"OOOOOOOOOOOO",
			"OOOOOOOOOOOO",
			"OOCCCCCCCCOO",
			"CCCCCCCCCCCC",
			"CC..OOOO..CC"
		}
	};


	numOfLevels = levels.size();

	currentCrabTexture = crabTexture[0];
	currentOctopusTexture = octopusTexture[0];
	currentSquidTexture = squidTexture[0];

	enemyVectorStartingSize = 0;
	speed = 2.0f;
	padding = .5f;
	direction = 1;
	SetupLevel(TEXTURE_SCALE);
	timer = 0.0f;
	
}

EnemiesManager::~EnemiesManager()
{
	for (int i = 0; i < 3; i++)
	{
		UnloadTexture(crabTexture[i]);
		UnloadTexture(octopusTexture[i]);
		UnloadTexture(squidTexture[i]);
	}
}



void EnemiesManager::Update(int TEXTURE_SCALE)
{
	float remainingRatio = (float)enemy.size() / (float)enemyVectorStartingSize;

	if (enemyVectorStartingSize > 0)
	{
		
		speed = (0.8f + (1.0f * remainingRatio)) / (float)currentLevel;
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

		if (currentOctopusTexture.id == octopusTexture[0].id)
		{
			currentOctopusTexture = octopusTexture[1];
		}
		else
		{
			currentOctopusTexture = octopusTexture[0];
		}

		if (currentSquidTexture.id == squidTexture[0].id)
		{
			currentSquidTexture = squidTexture[1];
		}
		else
		{
			currentSquidTexture = squidTexture[0];
		}

		float rightMostX = 0.0f;
		float leftMostX = GetScreenWidth();
		for (auto& e : enemy)
		{
			

			if (e.x > rightMostX)
			{

				rightMostX = e.x;


			}

			if (e.x < leftMostX)
			{

				leftMostX = e.x;


			}
			int shootChance = 4 + currentLevel; // 5% on Lvl 1, 6% on Lvl 2, up to 14% on Lvl 10
			if (GetRandomValue(1, 100) <= shootChance)
			{
				Shoot(TEXTURE_SCALE, e);
			}
		}

		if (rightMostX >= GetScreenWidth() - 70 || leftMostX <= 10)
		{
			float moveY = 20.0f;
			direction *= -1;

			for (auto& e : enemy)
			{
				if (Enemies::Type::Crab == e.type)
				{
					float spriteWidth = crabTexture[0].width * TEXTURE_SCALE;
					float spriteHeight = crabTexture[0].height * TEXTURE_SCALE;

					float spacingX = spriteWidth + padding;
					float spacingY = spriteHeight + padding;

					e.y += spacingY;
					e.hitbox.y += spacingY;
				}
				else if (Enemies::Type::Squid == e.type)
				{

					float spriteWidth = squidTexture[0].width * TEXTURE_SCALE;
					float spriteHeight = squidTexture[0].height * TEXTURE_SCALE;

					float spacingX = spriteWidth + padding;
					float spacingY = spriteHeight + padding;

					e.y += spacingY;
					e.hitbox.y += spacingY;
				}
				else if (Enemies::Type::Octopus == e.type)
				{

					float spriteWidth = octopusTexture[0].width * TEXTURE_SCALE;
					float spriteHeight = octopusTexture[0].height * TEXTURE_SCALE;

					float spacingX = spriteWidth + padding;
					float spacingY = spriteHeight + padding;

					e.y += spacingY;
					e.hitbox.y += spacingY;
				}
			}
		}
		for (auto& e : enemy)
		{
			float moveStepX = 20.0f;
			if (Enemies::Type::Crab == e.type)
			{
				float spriteWidth = crabTexture[0].width * TEXTURE_SCALE;
				float spriteHeight = crabTexture[0].height * TEXTURE_SCALE;

				float spacingX = spriteWidth + padding;
				float spacingY = spriteHeight + padding;

				e.x += moveStepX * direction;
				e.hitbox.x += moveStepX * direction;
			}
			else if (Enemies::Type::Squid == e.type)
			{

				float spriteWidth = squidTexture[0].width * TEXTURE_SCALE;
				float spriteHeight = squidTexture[0].height * TEXTURE_SCALE;

				float spacingX = spriteWidth + padding;
				float spacingY = spriteHeight + padding;

				e.x += moveStepX * direction;
				e.hitbox.x += moveStepX * direction;
			}
			else if (Enemies::Type::Octopus == e.type)
			{

				float spriteWidth = octopusTexture[0].width * TEXTURE_SCALE;
				float spriteHeight = octopusTexture[0].height * TEXTURE_SCALE;

				float spacingX = spriteWidth + padding;
				float spacingY = spriteHeight + padding;

				e.x += moveStepX * direction;
				e.hitbox.x += moveStepX * direction;
			}
			
		}

		timer = 0;
	}

	if (enemy.empty() && currentLevel != numOfLevels)
	{
		currentLevel++;
		SetupLevel(TEXTURE_SCALE);
	}

	int index = 0;
	for (int b = enemyBullet.size() - 1; b >= 0; --b)
	{

		enemyBullet[b].y += 10.0f;


		enemyBullet[b].hitbox = {
			enemyBullet[b].x + (float)enemyBullet[b].bulletTexture.width * 1.5f,
			enemyBullet[b].y + (float)enemyBullet[b].bulletTexture.height * 1.5f,
			(float)enemyBullet[b].bulletTexture.width,
			(float)enemyBullet[b].bulletTexture.height
		};

		DrawTextureEx(
			enemyBullet[b].bulletTexture,
			{ enemyBullet[b].x, enemyBullet[b].y },
			0,
			TEXTURE_SCALE,
			WHITE
		);

		//DrawRectangleLines(enemyBullet[b].hitbox.x, enemyBullet[b].hitbox.y, enemyBullet[b].hitbox.width, enemyBullet[b].hitbox.height, RED);

		//DrawRectangleLinesEx(bullets[b].hitbox, 2, RED);


		if (enemyBullet[b].y + enemyBullet[b].hitbox.height < 0)
		{ 
			enemyBullet.erase(enemyBullet.begin() + b);

	}		continue;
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

				float spacingX = spriteWidth + padding;
				float spacingY = spriteHeight + padding;

				enemy.push_back({
					Enemies::Crab,
					(float)collum * spacingX,
					(float)row * spacingY,
					{ (float)collum * spacingX + 15.0f,
					(float)row * spacingY + 15.0f,
					spriteWidth - 30.0f,
					spriteHeight - 30.0f
					},
					2,
					{
					crabTexture[0],
					crabTexture[1]
}
					});
			}
			else if (tile == 'S')
			{
				float spriteWidth = squidTexture[0].width * TEXTURE_SCALE;
				float spriteHeight = squidTexture[0].height * TEXTURE_SCALE;

				float spacingX = spriteWidth + padding;
				float spacingY = spriteHeight + padding;

				enemy.push_back({
					Enemies::Squid,
					(float)collum * spacingX,
					(float)row * spacingY,
					{ (float)collum * spacingX + 15.0f,
					(float)row * spacingY + 15.0f,
					spriteWidth - 30.0f,
					spriteHeight - 30.0f
					},
					1,
					{
					squidTexture[0],
					squidTexture[1]
}
					});
			}
			else if (tile == 'O')
			{
				float spriteWidth = octopusTexture[0].width * TEXTURE_SCALE;
				float spriteHeight = octopusTexture[0].height * TEXTURE_SCALE;

				float spacingX = spriteWidth + padding;
				float spacingY = spriteHeight + padding;

				enemy.push_back({
					Enemies::Octopus,
					(float)collum * spacingX,
					(float)row * spacingY,
					{ (float)collum * spacingX + 15.0f,
					(float)row * spacingY + 15.0f,
					spriteWidth - 30.0f,
					spriteHeight - 30.0f
					},
					3,
{
					octopusTexture[0],
					octopusTexture[1]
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

void EnemiesManager::Shoot(int TEXTURE_SCALE, Enemies& shooter)
{
	float spawnX = shooter.x + (shooter.texture[0].width * TEXTURE_SCALE / 2.0f) - (shooter.texture[0].width * TEXTURE_SCALE / 2.0f);
	float spawnY = shooter.y - (shooter.texture[0].height * TEXTURE_SCALE);

	float hitboxWidth = (float)shooter.texture[0].width;
	float hitboxHeight = (float)shooter.texture[0].height;

	enemyBullet.push_back({
		bulletTexture,
		spawnX,
		spawnY,
		TEXTURE_SCALE,
		{
			spawnX,
			spawnY,
			hitboxWidth,
			hitboxHeight
		}
		});
}


	


