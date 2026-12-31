#if !defined(GAME_WORLD_H)
#define GAME_WORLD_H

#include "game.h"
#include "physics_2d.h"


#define TILE_WIDTH 2.0f
#define TILE_HEIGHT 2.0f

#define ROW_TILE_COUNT		20
#define COLUMN_TILE_COUNT	50

//#define METER_TO_PIXELS	5.0f

enum TileType {
	EMPTY,
	SOLID,
	ONE_WAY
};

uint8 WorldTiles[ROW_TILE_COUNT][COLUMN_TILE_COUNT] = {
{12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 41, 12},
{12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12}
};

// returned number is the index to IndustrialTileset array, which holds coordinates inside the Tileset texture
uint8 GetTile(int r, int c)
{
	return WorldTiles[r][c];
}

static inline TileType GetTileType(uint8 Tile)
{
	switch(Tile)
	{
		case 41:
		{
			return EMPTY;
		} break;
		
		case 5:
		case 12:
		case 13:
		case 14:
		case 15:
		case 19:
		case 20:
		case 21:
		case 23:
		case 24:
		{
			return SOLID;
		} break;

		case 9:
		case 10:
		case 11:
		case 25:
		case 26:
		case 27:
		case 28:
		case 29:
		case 30:
		case 31:
		case 32:
		case 33:
		case 34:
		case 35:
		case 36:
		{
			return ONE_WAY;
		} break;
		
		default:
		{
			return EMPTY;
		} break;
	}
}

float TileToWorldX(int col)
{
	return col * TILE_WIDTH;
}

float TileToWorldY(int row)
{
	return row * TILE_HEIGHT;
}

int WorldToTileCol(float worldX)
{
	int Result = FloorReal32ToInt32(worldX / TILE_WIDTH);
	return Result;
}

int WorldToTileRow(float worldY)
{
	int Result = FloorReal32ToInt32(worldY / TILE_HEIGHT);
	return Result;
}

float TileLeft(int tx)
{
	return (tx * TILE_WIDTH);
}

float TileRight(int tx)
{
	return ((tx + 1) * TILE_WIDTH);
}

float TileBottom(int ty)
{
	return ((ty + 1) * TILE_HEIGHT);
}

float TileTop(int ty)
{
	return (ty * TILE_HEIGHT);
}


void ResolveX(hero_entity* e, float dx) {
    if (dx == 0.0f) return;
    e->box.center.x += dx;

    int minTx = WorldToTileCol(e->box.center.x - e->box.halfW);			//Ensure WorldToTile uses std::floor(coord / tileSize)
    int maxTx = WorldToTileCol(e->box.center.x + e->box.halfW);
    int minTy = WorldToTileRow(e->box.center.y - e->box.halfH + EPS);
    int maxTy = WorldToTileRow(e->box.center.y + e->box.halfH - EPS);

    for (int ty = minTy; ty <= maxTy; ++ty) {
        for (int tx = minTx; tx <= maxTx; ++tx) {
            if (GetTileType(GetTile(ty, tx)) == EMPTY) continue;

            if (dx > 0.0f) { // Moving right -> snap to tile left edge
                e->box.center.x = TileLeft(tx) - e->box.halfW;
            } else {         // Moving left -> snap to tile right edge
                e->box.center.x = TileRight(tx) + e->box.halfW;
            }
            e->V.x = 0.0f;
            return;
        }
    }
}

void ResolveY(hero_entity* e, float dy) {
    if (dy == 0.0f) return;
    float prevBottom = e->box.center.y + e->box.halfH; // Assuming +Y is down
    e->box.center.y += dy;

    int minTx = WorldToTileCol(e->box.center.x - e->box.halfW + EPS);
    int maxTx = WorldToTileCol(e->box.center.x + e->box.halfW - EPS);
    int minTy = WorldToTileRow(e->box.center.y - e->box.halfH);
    int maxTy = WorldToTileRow(e->box.center.y + e->box.halfH);

    for (int ty = minTy; ty <= maxTy; ++ty) {
        for (int tx = minTx; tx <= maxTx; ++tx) {
            enum TileType type = GetTileType(GetTile(ty, tx));
            if (type == EMPTY) continue;

            // One-way platform: only collide when falling and previously above the top edge
            if (type == ONE_WAY) {
                float tileTop = TileTop(ty);
                if (dy <= 0.0f || prevBottom > tileTop + EPS) continue;
            }

            if (dy > 0.0f) { // Falling -> land on tile top
                e->box.center.y = TileTop(ty) - e->box.halfH;
                e->onGround = true;
            } else {         // Jumping -> bonk tile bottom
                e->box.center.y = TileBottom(ty) + e->box.halfH;
            }
            e->V.y = 0.0f;
            return;
        }
    }
}

void MoveEntity(hero_entity* e, float totalDx, float totalDy)
{	
	// Step size <= half the smallest dimension to prevent tunneling
    float maxStep = min_float(e->box.halfW, e->box.halfH) * 0.5f;
    float maxDelta = max_float(fabsf(totalDx), fabsf(totalDy));
    int steps = max_int(1, (int)(CeilReal32ToInt32(maxDelta / maxStep)));

    float stepDx = totalDx / steps;
    float stepDy = totalDy / steps;

    e->onGround = false;

    for (int i = 0; i < steps; ++i) {
        ResolveX(e, stepDx);
        ResolveY(e, stepDy);
    }
}

#endif

