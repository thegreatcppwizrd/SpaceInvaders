#pragma once
#include "raylib.h"
#include <vector>

class EnemiesManager;

struct Bullet
{
	Texture2D bulletTexture;
	float x;
	float y;
	int TEXTURE_SCALE;
	Rectangle hitbox;
};

class Player
{
public:
	Player(int TEXTURE_SCALE);
	~Player();
	void Draw(int TEXTURE_SCALE);
	void Update(int TEXTURE_SCALE, const EnemiesManager& enemiesManager);
private:
	void Move(int TEXTURE_SCALE);
	Texture2D playerTexture;
	float x, y;
	float speed;
	bool OffLeftBounds();
	bool OffRightBounds(int TEXTURE_SCALE);
	void ShootBullet(int TEXTURE_SCALE);
	std::vector<Bullet> bullets;
	Texture2D bulletTexture = LoadTexture(RESOURCES_PATH "Bullet.png");
	float bulletSpeed; 
	Bullet bullet;
};