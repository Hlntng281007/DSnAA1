#pragma once

typedef enum {
	FACTION_RED,
	FACTION_BLUE,
	FACTION_GREEN,
}Faction;

typedef struct {
	char username[11];
	int level;
	Faction faction;
}User;

const char* faction_to_string(Faction f);
