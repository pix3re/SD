#pragma once

#include "defs.h"

// utils
Vector2 calculate_drone_position(int pIndex, int pTotalDrones, int pRenW, int pRenH); // circle center
Vector2 calculate_drone_position_grid(int pIndex, int pTotalDrones, int pRenW, int pRenH); // grid center 
Vector2 calculate_drone_position_flock(int pIndex, int pTotalDrones); // calculate flock