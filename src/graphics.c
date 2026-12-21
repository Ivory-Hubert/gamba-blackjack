#include "graphics.h"
#include "main.h"

int main (void) {
	int screenWidth  = 1920;
	int screenHeight = 1080;

	int hit, stand, do_double, surrender;
	char message[64];

	struct cardParam cpp;
	snprintf(cpp.target, sizeof(cpp.target), "king_of_spades");
	cpp.x = screenHeight / 4.5;
	cpp.y = screenHeight / 6;


	InitWindow(screenWidth, screenHeight, "gamba");
	
	Texture2D backround = reloadBackround();	
	Texture2D card 		= loadCard(&cpp);

	SetTargetFPS(60);
	SetWindowState(FLAG_WINDOW_RESIZABLE);


	while (!WindowShouldClose()) {
		// -- Updates --
		if (IsKeyPressed(KEY_F)) ToggleFullscreen();

		if (IsKeyPressed(KEY_S)) {
			snprintf(message, sizeof(message), "Player stands!");
		}
		if (IsKeyPressed(KEY_H)) {
			snprintf(message, sizeof(message), "Player hits!");
		}
		if (IsKeyPressed(KEY_D)) {
			snprintf(message, sizeof(message), "Player doubles!");
		}
		if (IsKeyPressed(KEY_X)) {
			snprintf(message, sizeof(message), "Player surrenders!");
		}

		if (GetScreenWidth() != screenWidth || GetScreenHeight() != screenHeight) {
			backround = reloadBackround();

			screenWidth  = GetScreenWidth();
			screenHeight = GetScreenHeight();

			snprintf(cpp.target, sizeof(cpp.target), "queen_of_spades");
			cpp.x = screenHeight / 4.5;
			cpp.y = screenHeight / 6;
			card = loadCard(&cpp);
		}

		// -- Drawing --
		BeginDrawing();
		
			ClearBackground(BLACK);
			DrawTexture(backround, GetScreenWidth()/2 - backround.width/2, GetScreenHeight()/2 - backround.height/2, WHITE);
			DrawText("Hubert's Gamba Blackjack", GetScreenWidth()/2-(MeasureText("Hubert's Gamba Blackjack", 30)/2), 20, 30, RAYWHITE);
			DrawText("Dealer must stand on 17", GetScreenWidth()/2-(MeasureText("Dealer must stand on 17", 30)/2), 60, 30, RAYWHITE);
			DrawTexture(card, GetScreenWidth()/2 - card.width/2, GetScreenHeight()/2 - card.height/2, WHITE);
			
			DrawText(message, GetScreenWidth()-(MeasureText(message, 30)+10), 20, 30, RAYWHITE);

		EndDrawing();
	}

	// -- Cleanup --
	UnloadTexture(card);
	UnloadTexture(backround);
	
	CloseWindow();
	return 0;
}

Texture2D loadCard(struct cardParam* cpp) {
	char card_buffer[4096];
	snprintf(card_buffer, sizeof(card_buffer), "%s%s.png", card_dir, cpp->target);

	Image image = LoadImage(card_buffer);
	ImageResize(&image, cpp->y, cpp->x);

	Texture2D card = LoadTextureFromImage(image);

	UnloadImage(image);

	return(card);
}

Texture2D reloadBackround() {
	Image image = LoadImage(bgrd_path);
	ImageResize(&image, GetScreenWidth(), GetScreenHeight());

	Texture2D texture = LoadTextureFromImage(image);

	UnloadImage(image);

	return(texture);
}
