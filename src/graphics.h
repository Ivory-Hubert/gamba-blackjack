#pragma once

#include "raylib.h"

#define VERSION_G 1.0

const char* const card_dir = "data/cards/";
const char* const bgrd_path = "data/green_felt.png";

struct cardParam {
	char target[128];
	int x;
	int y;
};

Texture2D loadCard(struct cardParam* cpp);
Texture2D reloadBackround();
