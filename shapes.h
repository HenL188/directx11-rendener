#pragma once

#include "types.h"
#include "direct11.h"

DirectX::XMFLOAT2 ScreenToNDC(float x, float y, int screen_width, int screen_height);

int CreateRectangle(Direct& d, const _Rectangle& rec, Color color);
void UpdateRectangle(Direct& d, int shapeIndex, const _Rectangle& rec, Color color);
void DrawRectangle(Direct& d, int element);

int CreateTriangle(Direct& d, const _Rectangle& rec, Color color);
int CreateInvertedTriangle(Direct& d, const _Rectangle& rec, Color color);
void UpdateTriangle(Direct& d, int shapeIndex, const _Rectangle& rec, Color color);
void UpdateInvertedTriangle(Direct& d, int shapeIndex, const _Rectangle& rec, Color color);
void DrawTriangle(Direct& d, int element);
