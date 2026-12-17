#include "player.h"

Player::Player(int TEXTURE_SCALE)
{
	playerTexture = LoadTexture(RESOURCES_PATH "Ship/Ship.png");
	x = ((float)GetScreenWidth() / 2) - ((playerTexture.width * TEXTURE_SCALE) / 2);
	y = (float)GetScreenHeight() - (10.0f + playerTexture.width * TEXTURE_SCALE);
	speed = 7.0f;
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

void Player::Update(int TEXTURE_SCALE)
{
	Move(TEXTURE_SCALE);

	if (IsKeyPressed(KEY_SPACE))
	{
		ShootBullet(TEXTURE_SCALE);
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
}
