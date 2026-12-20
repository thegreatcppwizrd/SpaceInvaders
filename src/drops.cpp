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
}

void DropManager::Update(Player& player)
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

				drops.erase(drops.begin() + d);

			
				
			}
		}


	}

	if (fireRateBoostActive)
	{
		player.fireCooldown = 0.25f;
		fireRateBoostTimer -= GetFrameTime();
		std::cout << "Timer: " << fireRateBoostTimer << std::endl;

		if (fireRateBoostTimer <= 0.0f)
		{
			player.fireCooldown = 0.5f;
			fireRateBoostTimer = 10.0f;
			fireRateBoostActive = false;
		}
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
}

void DropManager::DropSheildBoost(Enemies& targetEnemy)
{
}

void DropManager::DropTripleBullets(Enemies& targetEnemy)
{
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
	}
}
