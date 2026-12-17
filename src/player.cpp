#include "player.h"
#include <iostream>
#include "enemy.h"

Player::Player(int TEXTURE_SCALE)
{
	playerTexture = LoadTexture(RESOURCES_PATH "Ship/Ship.png");
	x = ((float)GetScreenWidth() / 2) - ((playerTexture.width * TEXTURE_SCALE) / 2);
	y = (float)GetScreenHeight() - (10.0f + playerTexture.width * TEXTURE_SCALE);
	speed = 7.0f;
	bulletSpeed = 10.0f;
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
		TEXTURE_SCALE,
		WHITE
	);
}

void Player::Update(int TEXTURE_SCALE, const EnemiesManager& enemiesManager)
{
	static float fireTimer = 0.0f;
	float fireCooldown = 0.5f;

	Move(TEXTURE_SCALE);

	if (fireTimer > 0.0f)
	{
		fireTimer -= GetFrameTime();
	}

	if (IsKeyDown(KEY_SPACE) && fireTimer <= 0)
	{
		ShootBullet(TEXTURE_SCALE);
		fireTimer = fireCooldown;
	} 


	int index = 0;
	for (int b = bullets.size() - 1; b >= 0; --b)
	{
	
		bullets[b].y -= bulletSpeed;

	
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


		DrawRectangleLinesEx(bullets[b].hitbox, 2, RED);

	
		if (bullets[b].y + bullets[b].hitbox.height < 0)
		{
			bullets.erase(bullets.begin() + b);
			std::cout << "Erased Bullet" << std::endl;
			continue;
		}

	
		for (int e = enemiesManager.enemy.size() - 1; e >= 0; --e)
		{
			if (CheckCollisionRecs(enemiesManager.enemy[e].hitbox, bullets[b].hitbox))
			{
				std::cout << "hit alien" << std::endl;
				bullets.erase(bullets.begin() + b);
				break;
			}
		}
	}

	}

	



void Player::Move(int TEXTURE_SCALE)
{
	if (IsKeyDown(KEY_LEFT) && !OffLeftBounds())
	{
		x -= speed;
	}
	if (IsKeyDown(KEY_RIGHT) && !OffRightBounds(TEXTURE_SCALE))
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

void Player::ShootBullet(int TEXTURE_SCALE)
{
	float spawnX = x + (playerTexture.width * TEXTURE_SCALE / 2.0f) - (bulletTexture.width * TEXTURE_SCALE / 2.0f);
	float spawnY = y - (playerTexture.height * TEXTURE_SCALE);

	float hitboxWidth = (float)bulletTexture.width ;
	float hitboxHeight = (float)bulletTexture.height;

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
		}
		});

	std::cout << "Bullet spawned (Hitbox: " << hitboxWidth << "x" << hitboxHeight << ")" << std::endl;

	
	
}
