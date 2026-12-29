#pragma once
#include "Entity.h"

// Returns damage dealt (0 on miss). Logs the result.
int resolveAttack(const Entity& attacker, Entity& defender);