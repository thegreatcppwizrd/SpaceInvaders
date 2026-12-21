#pragma once
#include "raylib.h"
#include <vector>

class Enemies;
class Player;
class EnemiesManager;

struct Drop
{
	enum Type
	{
		FireRate,
		HealLife,
		SheildBoost,
		TripleBullets
	};
	Type type;
	Vector2 position;
	Texture2D texture;
	Rectangle hitbox;
};

class DropManager
{
public:
	DropManager();
	void Update(Player& player, EnemiesManager& enemiesManager);
	void Draw(Font font);
	void DropFireRate(Enemies& targetEnemy);
	void DropHealLife(Enemies& targetEnemy);
	void DropSheildBoost(Enemies& targetEnemy);
	void DropTripleBullets(Enemies& targetEnemy);
	std::vector<Drop> drops;
	bool fireRateBoostActive;
	bool sheildBoostActive;
	float sheildBoostTimer;
	bool tripleBulletsActive;
private:
	float width;
	float height;
	int scale;
	float gravity;
	Texture2D fireBoostTexture;
	Texture2D healLifeTexture;
	Texture2D sheildBoostTexture;
	Texture2D tripleBulletsTexture;
	float fireRateBoostTimer;
	float tripleBulletsTimer;
	void DrawUI(Font font);
	float uiCellSize;
	float uiPadding;
	Vector2 uiCardsPositon[3];
	Sound powerupSound;
};