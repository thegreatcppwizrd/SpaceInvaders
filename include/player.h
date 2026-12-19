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
	bool isExploding;
};

class Player
{
public:
	int lives;
	Player(int TEXTURE_SCALE);
	~Player();
	void Draw(int TEXTURE_SCALE);
	void Update(int TEXTURE_SCALE, EnemiesManager& enemiesManager);
	int score;
	Texture2D playerTexture;
	int currentFrame;
private:
	void Move(int TEXTURE_SCALE);
	
	float x, y;
	float speed;
	bool OffLeftBounds();
	bool OffRightBounds(int TEXTURE_SCALE);
	void ShootBullet(int TEXTURE_SCALE);
	std::vector<Bullet> bullets;
	Texture2D bulletTexture = LoadTexture(RESOURCES_PATH "Bullet.png");
	float bulletSpeed; 
	Bullet bullet;
	Rectangle hitbox;
	float fireTimer;
	float fireCooldown;
	Texture2D bulletExplotionTexture[5];
	void ExplodeBullet(Rectangle bulletHitbox, Texture2D& bulletTexture, EnemiesManager& enemiesManager, int affectedAlien);
	Sound bulletFire = LoadSound(RESOURCES_PATH "BulletFire.wav");
	Sound bulletHit = LoadSound(RESOURCES_PATH "BulletHit.wav");
};