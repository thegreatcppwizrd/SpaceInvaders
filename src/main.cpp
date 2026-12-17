#include "raylib.h"
#include "player.h"
#include "enemy.h"

int main()
{
	InitWindow(1000, 1024, "Space Invaders");
	SetTargetFPS(60);

	constexpr int TEXTURE_SCALE = 4;

	Player player = Player(TEXTURE_SCALE);
	EnemiesManager enemiesManager(TEXTURE_SCALE);

	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(BLACK);
		player.Update(TEXTURE_SCALE, enemiesManager);
		player.Draw(TEXTURE_SCALE);
		enemiesManager.Draw(TEXTURE_SCALE);
		enemiesManager.Update();
		

		EndDrawing();
	}
	CloseWindow();
}