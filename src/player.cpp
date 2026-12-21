#include "player.h"
#include <iostream>
#include "enemy.h"
#include <vector>
#include "drops.h"

Player::Player(int TEXTURE_SCALE)
{
	playerTexture = LoadTexture(RESOURCES_PATH "Ship/Ship.png");
	x = ((float)GetScreenWidth() / 2) - ((playerTexture.width * TEXTURE_SCALE) / 2);
	y = (float)GetScreenHeight() - (30.0f + playerTexture.width * TEXTURE_SCALE);
	speed = 7.0f;
	bulletSpeed = 10.0f;
	score = 0;
	lives = 3;
	hitbox = { 0,0,0,0 };
	fireTimer = 0.0f;
	fireCooldown = 0.5f;
	currentFrame = 0;
	bulletExplotionTexture[0] = LoadTexture(RESOURCES_PATH "BulletExplotion/BulletExplotion1.png");
	bulletExplotionTexture[1] = LoadTexture(RESOURCES_PATH "BulletExplotion/BulletExplotion2.png");
	bulletExplotionTexture[2] = LoadTexture(RESOURCES_PATH "BulletExplotion/BulletExplotion3.png");
	bulletExplotionTexture[3] = LoadTexture(RESOURCES_PATH "BulletExplotion/BulletExplotion4.png");
	bulletExplotionTexture[4] = LoadTexture(RESOURCES_PATH "BulletExplotion/BulletExplotion5.png");
	highScore = LoadHighScoreSave("save.txt");
}

Player::~Player()
{
	UnloadTexture(playerTexture);
}

void Player::Draw(int TEXTURE_SCALE)
{
	DrawTextureEx(
		playerTexture,
		{ x, y },
		0,
		4,
		WHITE
	);

	//DrawRectangleLinesEx(hitbox, 1, RED);
}

void Player::Update(int TEXTURE_SCALE, EnemiesManager& enemiesManager, DropManager& dropManager)
{

	if (score > highScore)
	{
		highScore = score;
		UpdateHighScoreSave("save.txt");
	}

	Move(3);

	if (fireTimer > 0.0f)
	{
		fireTimer -= GetFrameTime();
	}

	if (IsKeyDown(KEY_SPACE) && fireTimer <= 0.0f)
	{
		ShootBullet(3, dropManager);
		fireTimer = fireCooldown;
	}

	hitbox = {
		x + (float)playerTexture.width * ((4 - 3.0f) / 2.0f),
		y + (float)playerTexture.height * ((4 - 3.0f) / 2.0f),
		(float)playerTexture.width * 3.0f,
		(float)playerTexture.height * 3.0f
	};

	int index = 0;
	for (int b = bullets.size() - 1; b >= 0; --b)
	{
	
		if (!bullets[b].isExploding)
		{
			bullets[b].y -= bulletSpeed;
		}
		 
	
		bullets[b].hitbox = {
			bullets[b].x + (float)bullets[b].bulletTexture.width * 1.5f,
			bullets[b].y + (float)bullets[b].bulletTexture.height * 1.5f,
			(float)bullets[b].bulletTexture.width,
			(float)bullets[b].bulletTexture.height
		};

		DrawTextureEx(
			bullets[b].bulletTexture,
			{ bullets[b].x, bullets[b].y },
			0,
			TEXTURE_SCALE,
			WHITE
		);





		//DrawRectangleLinesEx(bullets[b].hitbox, 2, RED);

	
		if (bullets[b].y + bullets[b].hitbox.height < 0)
		{
			bullets.erase(bullets.begin() + b);
			std::cout << "Erased Bullet" << std::endl;
			continue;
		}

	
		for (int e = enemiesManager.enemy.size() - 1; e >= 0; --e)
		{
			if (CheckCollisionRecs(enemiesManager.enemy[e].hitbox, bullets[b].hitbox) && !bullets[b].isExploding)
			{
				std::cout <<  "hit alien" << std::endl;
				//bullets.erase(bullets.begin() + b);
				
				PlaySound(bulletHit);
			
				

				enemiesManager.enemy[e].health -= 1;
				if (enemiesManager.enemy[e].health <= 0 && enemiesManager.numOfLevels != enemiesManager.currentLevel && !enemiesManager.levels.empty())

				{
				
					if (Enemies::Type::Crab == enemiesManager.enemy[e].type)
					{
						score += 20;
					}
					else if (Enemies::Type::Squid == enemiesManager.enemy[e].type)
					{
						score += 10;
					}
					else if (Enemies::Type::Octopus == enemiesManager.enemy[e].type)
					{
						score += 30;
					}
					else if (Enemies::Type::UFO == enemiesManager.enemy[e].type)
					{
						score += 300;
						enemiesManager.ufoSpawned = false;
					}

					int dropChance = GetRandomValue(1, 100);
					
					if (enemiesManager.enemy[e].health == 0)
					{
						if (Enemies::Type::Crab == enemiesManager.enemy[e].type ||
							Enemies::Type::Squid == enemiesManager.enemy[e].type ||
							Enemies::Type::Octopus == enemiesManager.enemy[e].type
							)
						{
							if (dropChance <= 10)
							{
								int specificBoostDropChance = GetRandomValue(1, 100);

								if (specificBoostDropChance <= 33)
								{
									dropManager.DropFireRate(enemiesManager.enemy[e]);
								}
								else if (specificBoostDropChance > 33 && specificBoostDropChance <= 66)
								{
									dropManager.DropSheildBoost(enemiesManager.enemy[e]);
								}
								else
								{
									dropManager.DropTripleBullets(enemiesManager.enemy[e]);
								}
							}

						}


						else if (Enemies::Type::UFO == enemiesManager.enemy[e].type && lives < 3 && dropChance <= 30)
						{
							dropManager.DropHealLife(enemiesManager.enemy[e]);
						}
					} 
					

					if (enemiesManager.enemy[e].health <= 0)
					{
						enemiesManager.enemy.erase(enemiesManager.enemy.begin() + e);
					}
					else
					{
						enemiesManager.enemy[e].health--;
					}
					
				}

				bullets[b].isExploding = true;
				break;
			}
		}

		if (bullets[b].isExploding)
		{
			ExplodeBullet(bullets[b].hitbox, bullets[b].bulletTexture, enemiesManager, b);
		}
	}

	for (int b = enemiesManager.enemyBullet.size() - 1; b >= 0; --b)
	{
		if (CheckCollisionRecs(enemiesManager.enemyBullet[b].hitbox, hitbox))
		{
			
			lives--;
			enemiesManager.enemyBullet.erase(enemiesManager.enemyBullet.begin() + b);
			
			

			                    
		}
	}

	}

	



	int Player::LoadHighScoreSave(const std::string& fileName)
	{
		std::ifstream file(fileName);;
		if (file.is_open())
		{
			bool empty = std::filesystem::is_empty("save.txt");
			if (empty)
			{
				highScore = 0;
			}
			file >> highScore;
			file.close();
		}
		else
		{
			std::ofstream newFile(fileName);
			if (newFile.is_open())
			{
				highScore = 0;
				newFile << highScore;
				newFile.close();
			}
		}
		return highScore;
	}

	void Player::UpdateHighScoreSave(const std::string& fileName)
	{
		std::ofstream file(fileName);;
		if (file.is_open())
		{
			file << highScore;
			file.close();
		}
	}

	void Player::Move(int TEXTURE_SCALE)
{
	if (IsKeyDown(KEY_LEFT) && !OffLeftBounds())
	{
		x -= speed;
	}
	if (IsKeyDown(KEY_RIGHT) && !OffRightBounds(3))
	{
		x += speed;
	}
}

bool Player::OffLeftBounds()
{
	if (x < 0.0f)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool Player::OffRightBounds(int TEXTURE_SCALE)
{
	if (x + playerTexture.width * TEXTURE_SCALE > GetScreenWidth())
	{
		return true;
	}
	else
	{ 
		return false;
	}
}

void Player::ShootBullet(int TEXTURE_SCALE, DropManager& dropManager)
{
	float spawnX = x + (playerTexture.width * TEXTURE_SCALE / 2.0f) - (bulletTexture.width * TEXTURE_SCALE / 2.0f);
	float spawnY = y - (playerTexture.height * TEXTURE_SCALE);

	float hitboxWidth = (float)bulletTexture.width ;
	float hitboxHeight = (float)bulletTexture.height;

	PlaySound(bulletFire);

	bullets.push_back({
		bulletTexture,
		spawnX,
		spawnY,
		TEXTURE_SCALE,
		{
			spawnX,
			spawnY,
			hitboxWidth,
			hitboxHeight
		},
		false
		});

	std::cout << "Bullet spawned (Hitbox: " << hitboxWidth << "x" << hitboxHeight << ")" << std::endl;

	if (dropManager.tripleBulletsActive)
	{
	
		bullets.push_back({
			bulletTexture,
			spawnX - 50.0f,
			spawnY,
			TEXTURE_SCALE,
			{
				spawnX - 50.0f,
				spawnY,
				hitboxWidth,
				hitboxHeight
			},
			false
			});

		// Right bullet
		bullets.push_back({
			bulletTexture,
			spawnX + 50.0f + bulletTexture.width, 
			spawnY,
			TEXTURE_SCALE,
			{
				spawnX + 50.0f,
				spawnY,
				hitboxWidth,
				hitboxHeight
			},
			false
			});

	}
	
}

void Player::ExplodeBullet(Rectangle bulletHitbox, Texture2D& bulletTexture, EnemiesManager& enemiesManager, int affectedAlien)
{
	if (currentFrame < 5 && bullets[affectedAlien].isExploding)
	{
		
		bulletTexture = bulletExplotionTexture[currentFrame];
		currentFrame++;
	}
	else if (currentFrame >= 5)
	{
		bullets.erase(bullets.begin() + affectedAlien);
		currentFrame = 0;
	}
}
