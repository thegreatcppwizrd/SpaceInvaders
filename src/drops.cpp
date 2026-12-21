#include "drops.h"
#include "enemy.h"
#include "player.h"
#include <iostream>
  
DropManager::DropManager()
{
	width = 20.0f;
	height = 20.0f;
	scale = 2.0f;
	gravity = 4.0f;
	fireBoostTexture = LoadTexture(RESOURCES_PATH "DropIcons/FirerateBoost.png");
	healLifeTexture = LoadTexture(RESOURCES_PATH "DropIcons/HealLife.png");
	sheildBoostTexture = LoadTexture(RESOURCES_PATH "DropIcons/SheildBoost.png");
	tripleBulletsTexture = LoadTexture(RESOURCES_PATH "DropIcons/TripleBullets.png");
	fireRateBoostTimer = 10.0f;
	fireRateBoostActive = false;
	uiCellSize = 0.0f;
	uiPadding = 10.0f;
	sheildBoostActive = false;
	tripleBulletsActive = false;
	powerupSound = LoadSound(RESOURCES_PATH "Powerup.wav");
	sheildBoostTimer = 10.0f;
	tripleBulletsTimer = 10.0f;
}

void DropManager::Update(Player& player, EnemiesManager& enemiesManager)
{
	for (int d = drops.size() - 1; d >= 0; d--)
	{ 
		drops[d].position.y += gravity;

		drops[d].hitbox = {
			drops[d].position.x,
			drops[d].position.y,
			(float)drops[d].texture.width* scale,
			(float)drops[d].texture.height* scale,
		};

		if (drops[d].position.y - drops[d].texture.height * scale >= GetScreenHeight())
		{
			drops.erase(drops.begin() + d);
			continue;
		}

		if (CheckCollisionRecs(drops[d].hitbox, player.hitbox))
		{
			PlaySound(powerupSound);
			std::cout << "Got powerup" << std::endl;
			if (drops[d].type == Drop::Type::FireRate)
			{
				if (fireRateBoostActive)
				{
					fireRateBoostTimer = 10.0f;
				}
				else
				{
					fireRateBoostActive = true;
				}
			}
			else if (drops[d].type == Drop::Type::SheildBoost)
			{
				if (sheildBoostActive)
				{
					sheildBoostTimer = 10.0f;
				}
				else
				{
					sheildBoostActive = true;
				}
			}
			else if (drops[d].type == Drop::Type::TripleBullets)
			{
				tripleBulletsActive = true;
			}
			else if (drops[d].type == Drop::Type::HealLife)
			{
				player.lives++;
			}

			drops.erase(drops.begin() + d);
		}


	}

	if (fireRateBoostActive)
	{
		player.fireCooldown = 0.25f;
		fireRateBoostTimer -= GetFrameTime();

		if (fireRateBoostTimer <= 0.0f)
		{
			player.fireCooldown = 0.5f;
			fireRateBoostTimer = 10.0f;
			fireRateBoostActive = false;
		}
	}

	if (sheildBoostActive)
	{
		sheildBoostTimer -= GetFrameTime();

		DrawCircleLines(
			player.x + (player.playerTexture.width * 4 / 2),
			player.y + (player.playerTexture.height * 4 / 2),
			40,
			BLUE
		);

		for (int b = enemiesManager.enemyBullet.size() - 1; b >= 0; --b)
		{
			if (CheckCollisionCircleRec(
				{ player.x + (player.playerTexture.width * 4 / 2),
			player.y + (player.playerTexture.height * 4 / 2) },
				40,
				enemiesManager.enemyBullet[b].hitbox
			))
			{
				sheildBoostTimer = 0.0f;
				enemiesManager.enemyBullet.erase(enemiesManager.enemyBullet.begin() + b);
			}
		}

		if (sheildBoostTimer <= 0.0f)
		{
			sheildBoostTimer = 10.0f;
			sheildBoostActive = false;
		} 
	}   

	if (tripleBulletsActive && tripleBulletsTimer <= 0.0f)
	{
		tripleBulletsActive = false;
		tripleBulletsTimer = 10.0f;
	}
	else if (tripleBulletsActive)
	{
		tripleBulletsTimer -= GetFrameTime();
	}

}

void DropManager::Draw(Font font)
{
	for (auto& drop : drops) 
	{
		DrawTextureEx(drop.texture, drop.position, 0, scale, WHITE);
		//DrawRectangleLinesEx(drop.hitbox, 3, RED);
	}

	DrawUI(font);
}

void DropManager::DropFireRate(Enemies& targetEnemy)
{
	drops.push_back({
		Drop::Type::FireRate,
		{targetEnemy.hitbox.x, targetEnemy.hitbox.y},
		fireBoostTexture,
		{0, 0, 0, 0}
		});

	
}

void DropManager::DropHealLife(Enemies& targetEnemy)
{
	drops.push_back({
		Drop::Type::HealLife,
		{ targetEnemy.hitbox.x, targetEnemy.hitbox.y },
		healLifeTexture,
		{ 0, 0, 0, 0 }
		});

}

void DropManager::DropSheildBoost(Enemies& targetEnemy)
{
	drops.push_back({
		Drop::Type::SheildBoost,
		{ targetEnemy.hitbox.x, targetEnemy.hitbox.y },
		sheildBoostTexture,
		{ 0, 0, 0, 0 }
		});
}

void DropManager::DropTripleBullets(Enemies& targetEnemy)
{
	drops.push_back({
		Drop::Type::TripleBullets,
		{ targetEnemy.hitbox.x, targetEnemy.hitbox.y },
		tripleBulletsTexture,
		{ 0, 0, 0, 0 }
		});
}


void DropManager::DrawUI(Font font)
{
	uiCellSize = 40.0f;

	for (int i = 0; i <= 2; i++)
	{
		uiCardsPositon[i].x = 700.0f + 100.0f * i;
		uiCardsPositon[i].y = 20.0f;
	}

	if (fireRateBoostActive)
	{
		DrawTextureEx(
			fireBoostTexture,
			{ uiCardsPositon[0].x, uiCardsPositon[0].y },
			0,
			5,
			WHITE
		); 

		const char* timerText = TextFormat("%.0fs", fireRateBoostTimer);

		DrawTextEx(
			font,
			timerText,
			{
				uiCardsPositon[0].x + (fireBoostTexture.width * 5) / 2.0f - MeasureTextEx(font, timerText, 32, 1).x / 2.0f,
				uiCardsPositon[0].y + (fireBoostTexture.height * 5) + 4.0f
			},
			32,
			1,
			WHITE
		);
	}

	if (sheildBoostActive)
	{
		DrawTextureEx(
			sheildBoostTexture,
			{ uiCardsPositon[1].x, uiCardsPositon[1].y },
			0,
			5,
			WHITE
		);

		const char* timerText = TextFormat("%.0fs", sheildBoostTimer);

		DrawTextEx(   
			font,
			timerText,
			{
				uiCardsPositon[1].x + (sheildBoostTexture.width * 5) / 2.0f - MeasureTextEx(font, timerText, 32, 1).x / 2.0f,
				uiCardsPositon[1].y + (sheildBoostTexture.height * 5) + 4.0f
			},
			32,
			1,
			WHITE);
	}

	if (tripleBulletsActive)
	{
		DrawTextureEx(
			tripleBulletsTexture,
			{ uiCardsPositon[2].x, uiCardsPositon[2].y },
			0,
			5,
			WHITE
		);

		const char* timerText = TextFormat("%.0fs", tripleBulletsTimer);

		DrawTextEx(
			font,
			timerText,
			{
				uiCardsPositon[2].x + (tripleBulletsTexture.width * 5) / 2.0f - MeasureTextEx(font, timerText, 32, 1).x / 2.0f,
				uiCardsPositon[2].y + (tripleBulletsTexture.height * 5) + 4.0f
			},
			32,
			1,
			WHITE);
	}
}
