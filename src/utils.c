#include "utils.h"

Vector2 calculate_drone_position(int pIndex, int pTotalDrones, int pRenW, int pRenH)
{
    // Calculate the angle for this drone
    float angle = (float)(2 * PI / pTotalDrones) * pIndex;

    // Calculate the x and y coordinates based on the angle
    Vector2 pos;
    pos.x = pRenW / 2  + (float)(DRONE_RADIUS * cos(angle));
    pos.y = pRenH / 2 + (float)(DRONE_RADIUS * sin(angle));

    return pos;
}

Vector2 calculate_drone_position_grid(int pIndex, int pTotalDrones, int pRenW, int pRenH)
{
    int cols = (int)ceil(sqrt(pTotalDrones));
    int rows = (pTotalDrones + cols - 1) / cols;

    int cell_w = pRenW / DRONE_POS_OFFSET; //(cols + 1);
    int cell_h = pRenH / DRONE_POS_OFFSET; //(rows + 1);

    int row = pIndex / cols;
    int col = pIndex % cols;

    Vector2 pos;
    pos.x = (float)pRenW / 2 - (cols / 2) * cell_w + col * cell_w;
    pos.y = (float)pRenH / 2 - (rows / 2) * cell_h + row * cell_h;

    return pos;
}

Vector2 calculate_drone_position_flock(int pIndex, int pTotalDrones)
{

}
