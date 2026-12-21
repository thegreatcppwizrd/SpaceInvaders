#include "enemy.h"
#include <iostream>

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
		else if (Enemies::Type::UFO == enemy.type)
		{
			DrawTextureEx(
				ufoTexture,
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
	ufoSpawned = false;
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

void EnemiesManager::Update(int TEXTURE_SCALE, Player& player, Font font, DropManager& dropManager)
{
	float remainingRatio = (float)enemy.size() / (float)enemyVectorStartingSize;

	if (enemyVectorStartingSize > 0)
	{
		speed = (0.8f + (0.45f * remainingRatio)) / (float)currentLevel;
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
		float leftMostX = (float)GetScreenWidth();

		for (const auto& e : enemy)
		{
			if (e.type == Enemies::Type::UFO) continue;
			if (e.x > rightMostX) rightMostX = e.x;
			if (e.x < leftMostX) leftMostX = e.x;
		}

		if (rightMostX >= GetScreenWidth() - 70 || leftMostX <= 10)
		{
			direction *= -1;
			float dropY = (crabTexture[0].height * TEXTURE_SCALE) + padding;

			for (auto& e : enemy)
			{
				if (e.type == Enemies::Type::UFO) continue;
				e.y += dropY;
				e.hitbox.y += dropY;
			}
		}

	
		for (auto& e : enemy)
		{
			float moveStepX = 20.0f;
			if (Enemies::Type::Crab == e.type)
			{
				e.x += moveStepX * direction;
				e.hitbox.x += moveStepX * direction;
			}
			else if (Enemies::Type::Squid == e.type)
			{
				e.x += moveStepX * direction;
				e.hitbox.x += moveStepX * direction;
			}
			else if (Enemies::Type::Octopus == e.type)
			{
				e.x += moveStepX * direction;
				e.hitbox.x += moveStepX * direction;
			}
			
		}

		timer = 0;

		ufoSpawned = false;
		for (auto& e : enemy)
		{
			if (e.type == Enemies::Type::UFO)
			{
				ufoSpawned = true;
				break;
			}
		}

		if (GetRandomValue(1, 100) <= 5 && !ufoSpawned)
		{
			float spriteWidth = ufoTexture.width * TEXTURE_SCALE;
			enemy.push_back({
				Enemies::Type::UFO,
				0.0f - spriteWidth,
				100.0f,
				{ 0, 0, 0, 0 },
				1,
				{ ufoTexture, ufoTexture }
				});

			std::cout << "Ufo spawned" << std::endl;
		}

		
	}

	if (enemy.empty() && currentLevel != numOfLevels)
	{
		currentLevel++;
		SetupLevel(TEXTURE_SCALE);
	}
	else if (numOfLevels == currentLevel && enemy.empty())
	{
		const char* gameOverText = "You Won! Press 'R' to restart";
		float gameOverFontSize = 32.0f;
		float gameOverSpacing = 2.0f;
		Vector2 gameOverTextDimentions = MeasureTextEx(font, gameOverText, gameOverFontSize, gameOverSpacing);

		DrawTextEx(font, gameOverText, { ((float)GetScreenWidth() / 2) - (gameOverTextDimentions.x / 2), 600.0f }, gameOverFontSize, gameOverSpacing, GOLD);

		const char* highScoreText = TextFormat("Highscore: %d", player.highScore);
		float highScoreFontSize = 64.0f;
		float highScoreSpacing = 2.0f;
		Vector2 highScoreTextDimentions = MeasureTextEx(font, highScoreText, highScoreFontSize, highScoreSpacing);

		DrawTextEx(font, highScoreText, { ((float)GetScreenWidth() / 2) - (highScoreTextDimentions.x / 2), 100.0f }, highScoreFontSize, highScoreSpacing, WHITE);
		dropManager.drops.clear();


		if (IsKeyPressed(KEY_R))
		{
			player.lives = 3;
			player.score = 0;
			enemy.clear();
			enemyBullet.clear();
			currentLevel = 0;
			dropManager.fireRateBoostActive = false;
			dropManager.sheildBoostActive = false;
			dropManager.tripleBulletsActive = false;
		}
	}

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

		if (enemyBullet[b].y + enemyBullet[b].hitbox.height < 0)
		{
			enemyBullet.erase(enemyBullet.begin() + b);
			continue; // <--- Fixed: Moved inside the 'if' block!
		}
	}

	float bottomMostAlienY = 0.0f;
	for (const auto& e : enemy)
	{
		if (e.y > bottomMostAlienY)
		{
			bottomMostAlienY = e.y;
		}

		if (bottomMostAlienY > GetScreenHeight() - player.playerTexture.height * TEXTURE_SCALE)
		{
			player.lives = -1;
		}
	}

	for (int e = enemy.size() - 1; e >= 0; e--)
	{
		if (enemy[e].type == Enemies::Type::UFO)
		{
			enemy[e].hitbox = {
		enemy[e].x + (float)enemy[e].texture[0].width - 15.0f,
		enemy[e].y + (float)enemy[e].texture[0].height - 15.0f,
		(float)enemy[e].texture[0].width + 30.0f,
		(float)enemy[e].texture[0].height + 30.0f
			};

			//DrawRectangleLinesEx(enemy[e].hitbox, 2, BLUE);
		}
	}

	if (!enemy.empty() && GetRandomValue(1, 200) <= currentLevel) {
		int randomIndex = GetRandomValue(0, (int)enemy.size() - 1);
		Shoot(TEXTURE_SCALE, enemy[randomIndex]);
	}

	for (int e = (int)enemy.size() - 1; e >= 0; e--)
	{
		if (Enemies::Type::UFO == enemy[e].type)
		{
			enemy[e].x += 2.0f;

			if (enemy[e].x > GetScreenWidth())
			{
				enemy.erase(enemy.begin() + e);
				ufoSpawned = false;
			}
		}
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
					{
						(float)collum * spacingX + 5.0f,
						(float)row * spacingY + 5.0f,
						spriteWidth - 10.0f,
						spriteHeight - 10.0f
					},
					1,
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
					{
						(float)collum * spacingX + 5.0f,
						(float)row * spacingY + 5.0f,
						spriteWidth - 10.0f,
						spriteHeight - 10.0f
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
					{
						(float)collum * spacingX + 5.0f,
						(float)row * spacingY + 5.0f,
						spriteWidth - 10.0f,
						spriteHeight - 10.0f 
					},
					2,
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
		e.y += 200.0f;

		e.hitbox.x += moveFactor;
		e.hitbox.y += 200.0f;
	}
} // <--- Fixed: Removed duplicate closing brace here!

void EnemiesManager::Shoot(int TEXTURE_SCALE, Enemies& shooter)
{
	float spawnX = shooter.x + (shooter.texture[0].width * TEXTURE_SCALE / 2.0f) - (shooter.texture[0].width * TEXTURE_SCALE / 2.0f);
	float spawnY = shooter.y + (shooter.texture[0].height * TEXTURE_SCALE);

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

	PlaySound(bulletFire);
}
