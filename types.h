#pragma once

#include <DirectXMath.h>
#include <string>
#include "include/directxtk/SpriteBatch.h"

struct Color
{
    float r, g, b, a;
};

constexpr Color white = { 1.0f,1.0f,1.0f,1.0f };
constexpr Color black = { 0.0f, 0.0f, 0.0f, 1.0f };
constexpr Color red = { 1.0f, 0.0, 0.0f, 1.0f };

struct _Rectangle {
    float x, y, w, h;
};

struct Sprite
{
    DirectX::XMFLOAT2 pos;
    DirectX::XMVECTOR color;
    float rotation;
    DirectX::XMFLOAT2 origin;
    float scale;
    DirectX::SpriteEffects effects;
    float layerDepth;
};

struct Shaders
{
    const wchar_t *vertex;
    const wchar_t* pixel;
    const char* other;
    const wchar_t* geo;
    const wchar_t* hull;
    const wchar_t* domain;
    const wchar_t* compute;
};

struct Vertex
{
    float x, y, z;
    float r, g, b, a;
};

typedef DirectX::XMFLOAT4 Float4;
