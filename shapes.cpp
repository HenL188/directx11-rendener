#include "shapes.h"

DirectX::XMFLOAT2 ScreenToNDC(float x, float y, int screen_width, int screen_height) {
    return {
        (2.0f * x) / static_cast<float>(screen_width) - 1.0f,
        1.0f - (2.0f * y) / static_cast<float>(screen_height)
    };
}

int CreateRectangle(Direct& d , const  _Rectangle& rec, Color color)
{
    float tlx = rec.x;
    float tly = rec.y;
    float trx = rec.x + rec.w;
    float try_ = rec.y;
    float blx = rec.x;
    float bly = rec.y + rec.h;
    float brx = rec.x + rec.w;
    float bry = rec.y + rec.h;

    auto tl = ScreenToNDC(tlx, tly, d.screen_width, d.screen_height);
    auto tr = ScreenToNDC(trx, try_, d.screen_width, d.screen_height);
    auto bl = ScreenToNDC(blx, bly, d.screen_width, d.screen_height);
    auto br = ScreenToNDC(brx, bry, d.screen_width, d.screen_height);
    std::vector<Vertex> rectangle = {
        {tl.x, tl.y, 0.0f, color.r, color.g, color.b, color.a}, // Top-left
        {tr.x, tr.y, 0.0f, color.r, color.g, color.b, color.a}, // Top-right
        {bl.x, bl.y, 0.0f, color.r, color.g, color.b, color.a}, // Bottom-left
        {br.x, br.y, 0.0f, color.r, color.g, color.b, color.a}  // Bottom-right
    };
    CreateVertexBuffer(d,rectangle, 4, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP);
    CreatePixelBuffer(d);

    return static_cast<int>(d.pointers.vertexBuffer.size() - 1);
}

void UpdateRectangle(Direct& d, int shapeIndex, const _Rectangle& rec, Color color)
{
    if (shapeIndex >= d.pointers.vertexBuffer.size()) {
        std::cerr << "Invalid shape index: " << shapeIndex << std::endl;
        return;
    }

    // Calculate new vertex data
    float tlx = rec.x;
    float tly = rec.y;
    float trx = rec.x + rec.w;
    float try_ = rec.y;
    float blx = rec.x;
    float bly = rec.y + rec.h;
    float brx = rec.x + rec.w;
    float bry = rec.y + rec.h;

    auto tl = ScreenToNDC(tlx, tly, d.screen_width, d.screen_height);
    auto tr = ScreenToNDC(trx, try_, d.screen_width, d.screen_height);
    auto bl = ScreenToNDC(blx, bly, d.screen_width, d.screen_height);
    auto br = ScreenToNDC(brx, bry, d.screen_width, d.screen_height);

    std::vector<Vertex> rectangle = {
        {tl.x, tl.y, 0.0f, color.r, color.g, color.b, color.a},
        {tr.x, tr.y, 0.0f, color.r, color.g, color.b, color.a},
        {bl.x, bl.y, 0.0f, color.r, color.g, color.b, color.a},
        {br.x, br.y, 0.0f, color.r, color.g, color.b, color.a}
    };
    // Update existing buffer instead of creating new one
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HRESULT hr = d.pointers.context->Map(d.pointers.vertexBuffer[shapeIndex].Get(), 0,
                                        D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (SUCCEEDED(hr)) {
        memcpy(mappedResource.pData, rectangle.data(), sizeof(Vertex) * 4);
        d.pointers.context->Unmap(d.pointers.vertexBuffer[shapeIndex].Get(), 0);
    }
}

void DrawRectangle(Direct& d, int shapeIndex) {
    if (shapeIndex >= d.pointers.vertexBuffer.size()) {
        std::cerr << "Invalid shape index: " << shapeIndex << std::endl;
        return;
    }

    DrawVertex(d, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLESTRIP, shapeIndex);
    d.pointers.context->Draw(4, 0);
}

int CreateTriangle(Direct& d, const _Rectangle& rec, Color color) {
    float tip_x = rec.x + rec.w / 2.0f;  // Top vertex centered
    float tip_y = rec.y;                 // Top vertex at the top
    float base_right_x = rec.x + rec.w;  // Bottom right
    float base_right_y = rec.y + rec.h;  // Bottom right
    float base_left_x = rec.x;           // Bottom left
    float base_left_y = rec.y + rec.h;   // Bottom left

    auto tip = ScreenToNDC(tip_x, tip_y, d.screen_width, d.screen_height);
    auto br = ScreenToNDC(base_right_x, base_right_y, d.screen_width, d.screen_height);
    auto bl = ScreenToNDC(base_left_x, base_left_y, d.screen_width, d.screen_height);

    std::vector<Vertex> triangle = {
        {tip.x, tip.y, 0.0f, color.r, color.g, color.b, color.a},  // Top vertex
        {br.x, br.y, 0.0f, color.r, color.g, color.b, color.a},   // Bottom-right vertex
        {bl.x, bl.y, 0.0f, color.r, color.g, color.b, color.a}    // Bottom-left vertex
    };

    CreateVertexBuffer(d, triangle, 3, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    CreatePixelBuffer(d);

    return static_cast<int>(d.pointers.vertexBuffer.size() - 1);
}

int CreateInvertedTriangle(Direct& d, const _Rectangle& rec, Color color) {
    // Fixed variable names for clarity
    float top_left_x = rec.x;
    float top_left_y = rec.y;
    float top_right_x = rec.x + rec.w;
    float top_right_y = rec.y;
    float bottom_tip_x = rec.x + rec.w / 2.0f;  // Bottom tip (centered)
    float bottom_tip_y = rec.y + rec.h;

    auto tl = ScreenToNDC(top_left_x, top_left_y, d.screen_width, d.screen_height);
    auto tr = ScreenToNDC(top_right_x, top_right_y, d.screen_width, d.screen_height);
    auto bt = ScreenToNDC(bottom_tip_x, bottom_tip_y, d.screen_width, d.screen_height);

    std::vector<Vertex> triangle = {
        {tl.x, tl.y, 0.0f, color.r, color.g, color.b, color.a},  // Top-left vertex
        {tr.x, tr.y, 0.0f, color.r, color.g, color.b, color.a},  // Top-right vertex
        {bt.x, bt.y, 0.0f, color.r, color.g, color.b, color.a}   // Bottom tip vertex
    };

    CreateVertexBuffer(d, triangle, 3, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    CreatePixelBuffer(d);

    return static_cast<int>(d.pointers.vertexBuffer.size() - 1);
}
// Update existing triangle without creating new buffers
void UpdateTriangle(Direct& d, int shapeIndex, const _Rectangle& rec, Color color)
{
    if (shapeIndex >= d.pointers.vertexBuffer.size()) {
        std::cerr << "Invalid shape index: " << shapeIndex << std::endl;
        return;
    }

    // Calculate new vertex positions
    float tip_x = rec.x + rec.w / 2.0f;  // Top vertex centered
    float tip_y = rec.y;                 // Top vertex at the top
    float base_right_x = rec.x + rec.w;  // Bottom right
    float base_right_y = rec.y + rec.h;  // Bottom right
    float base_left_x = rec.x;           // Bottom left
    float base_left_y = rec.y + rec.h;   // Bottom left

    auto tip = ScreenToNDC(tip_x, tip_y, d.screen_width, d.screen_height);
    auto br = ScreenToNDC(base_right_x, base_right_y, d.screen_width, d.screen_height);
    auto bl = ScreenToNDC(base_left_x, base_left_y, d.screen_width, d.screen_height);

    std::vector<Vertex> triangle = {
        {tip.x, tip.y, 0.0f, color.r, color.g, color.b, color.a},  // Top vertex
        {br.x, br.y, 0.0f, color.r, color.g, color.b, color.a},   // Bottom-right vertex
        {bl.x, bl.y, 0.0f, color.r, color.g, color.b, color.a}    // Bottom-left vertex
    };

    // Update existing buffer instead of creating new one
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HRESULT hr = d.pointers.context->Map(d.pointers.vertexBuffer[shapeIndex].Get(), 0,
                                        D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (SUCCEEDED(hr)) {
        memcpy(mappedResource.pData, triangle.data(), sizeof(Vertex) * 3);
        d.pointers.context->Unmap(d.pointers.vertexBuffer[shapeIndex].Get(), 0);
    }
}

// Update existing inverted triangle without creating new buffers
void UpdateInvertedTriangle(Direct& d, int shapeIndex, const _Rectangle& rec, Color color)
{
    if (shapeIndex >= d.pointers.vertexBuffer.size()) {
        std::cerr << "Invalid shape index: " << shapeIndex << std::endl;
        return;
    }

    // Calculate new vertex positions
    float top_left_x = rec.x;
    float top_left_y = rec.y;
    float top_right_x = rec.x + rec.w;
    float top_right_y = rec.y;
    float bottom_tip_x = rec.x + rec.w / 2.0f;  // Bottom tip (centered)
    float bottom_tip_y = rec.y + rec.h;

    auto tl = ScreenToNDC(top_left_x, top_left_y, d.screen_width, d.screen_height);
    auto tr = ScreenToNDC(top_right_x, top_right_y, d.screen_width, d.screen_height);
    auto bt = ScreenToNDC(bottom_tip_x, bottom_tip_y, d.screen_width, d.screen_height);

    std::vector<Vertex> triangle = {
        {tl.x, tl.y, 0.0f, color.r, color.g, color.b, color.a},  // Top-left vertex
        {tr.x, tr.y, 0.0f, color.r, color.g, color.b, color.a},  // Top-right vertex
        {bt.x, bt.y, 0.0f, color.r, color.g, color.b, color.a}   // Bottom tip vertex
    };

    // Update existing buffer instead of creating new one
    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HRESULT hr = d.pointers.context->Map(d.pointers.vertexBuffer[shapeIndex].Get(), 0,
                                        D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (SUCCEEDED(hr)) {
        memcpy(mappedResource.pData, triangle.data(), sizeof(Vertex) * 3);
        d.pointers.context->Unmap(d.pointers.vertexBuffer[shapeIndex].Get(), 0);
    }
}

void DrawTriangle(Direct& d, int shapeIndex) {
    if (shapeIndex >= d.pointers.vertexBuffer.size()) {
        std::cerr << "Invalid shape index: " << shapeIndex << std::endl;
        return;
    }

    DrawVertex(d, D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST, shapeIndex);
    d.pointers.context->Draw(3, 0);
}
