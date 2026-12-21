#include "raylib.h"
#include "player.h"
#include "enemy.h"
#include "drops.h"

int main()
{
	InitWindow(1000, 1024, "Space Invaders");
	SetTargetFPS(60);
	InitAudioDevice();

	constexpr int TEXTURE_SCALE = 3;

	Player player = Player(TEXTURE_SCALE);
	EnemiesManager enemiesManager(TEXTURE_SCALE);
	DropManager dropManager;
	Font font = LoadFontEx(RESOURCES_PATH "Silkscreen.ttf", 64, 0, 0);

	while (!WindowShouldClose())
	{
		BeginDrawing();

		ClearBackground(BLACK);
		if (player.lives <= -1)
		{
			dropManager.fireRateBoostActive = false;
			dropManager.sheildBoostActive = false;
			dropManager.tripleBulletsActive = false;

			const char* gameOverText = "Press 'R' to restart";
			float gameOverFontSize = 64.0f;
			float gameOverSpacing = 2.0f;
			Vector2 gameOverTextDimentions = MeasureTextEx(font, gameOverText, gameOverFontSize, gameOverSpacing);

			DrawTextEx(font, gameOverText, { ((float)GetScreenWidth() / 2) - (gameOverTextDimentions.x / 2), 300.0f }, gameOverFontSize, gameOverSpacing, WHITE);
			
			const char* highScoreText = TextFormat("Highscore: %d", player.highScore);
			float highScoreFontSize = 64.0f;
			float highScoreSpacing = 2.0f;
			Vector2 highScoreTextDimentions = MeasureTextEx(font, highScoreText, highScoreFontSize, highScoreSpacing);

			DrawTextEx(font, highScoreText, { ((float)GetScreenWidth() / 2) - (highScoreTextDimentions.x / 2), 100.0f }, highScoreFontSize, highScoreSpacing, WHITE);



			if (IsKeyPressed(KEY_R))
			{
				player.lives = 3;
				player.score = 0;
				enemiesManager.enemy.clear();
				enemiesManager.enemyBullet.clear();
				enemiesManager.currentLevel = 0;
				dropManager.fireRateBoostActive = false;
				dropManager.sheildBoostActive = false;
				dropManager.tripleBulletsActive = false;
				dropManager.drops.clear();
			}
		}
		else
		{
			player.Update(TEXTURE_SCALE, enemiesManager, dropManager);
			player.Draw(TEXTURE_SCALE);                                          
			enemiesManager.Draw(TEXTURE_SCALE);
			enemiesManager.Update(TEXTURE_SCALE, player, font, dropManager);
			dropManager.Update(player, enemiesManager);
			dropManager.Draw(font);

			float iconSpacing = 10.0f;
			float iconWidth = player.playerTexture.width * TEXTURE_SCALE;

			for (int i = 0; i < player.lives; i++)
			{
				DrawTextureEx(
					player.playerTexture,
					{ 20.0f + i * (iconWidth + iconSpacing), 20.0f },
					0.0f,
					TEXTURE_SCALE,
					WHITE
				);
			}
		}

		const char* scoreText = TextFormat("%d", player.score);
		float scoreFontSize = 64.0f;
		float scoreSpacing = 2.0f;
		Vector2 scoreTextDimentions = MeasureTextEx(font, scoreText, scoreFontSize, scoreSpacing);

		DrawTextEx(font, scoreText, { ((float)GetScreenWidth() / 2) - (scoreTextDimentions.x / 2), 20.0f }, scoreFontSize, scoreSpacing, WHITE);

		
		EndDrawing();
	}
	CloseWindow();
	UnloadFont(font);
}