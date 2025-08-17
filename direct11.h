#pragma once
#include <d3d11.h>
#include <d3dcompiler.h>
#include "include/directxtk/WICTextureLoader.h"
#include "include/directxtk/SpriteBatch.h"
#include <DirectXMath.h>
#include <DirectXColors.h>

#define GLFW_EXPOSE_NATIVE_WIN32
#include "include/GLFW/glfw3.h"
#include "include/GLFW/glfw3native.h"

#include <iostream>
#include <vector>
#include <string>
#include <wrl/client.h>
#include <memory>

#include "types.h"

using Microsoft::WRL::ComPtr;
struct Pointers {
    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11RenderTargetView> renderTargetView;
    ComPtr<ID3D11VertexShader> vertexShader;
    ComPtr<ID3D11PixelShader> pixelShader;
    ComPtr<ID3D11GeometryShader> geo_shader;
    ComPtr<ID3D11HullShader> hull_shader;
    ComPtr<ID3D11DomainShader> domain_shader;
    ComPtr<ID3D11ComputeShader> compute_shader;
    ComPtr<ID3DBlob> vsBlob, psBlob, geoBlob, hull_blob, domain_blob, compute_blob, errorBlob;
    std::vector<ComPtr<ID3D11InputLayout>> inputLayout;
    std::vector<ComPtr<ID3D11Buffer>> vertexBuffer, pixel_buffer;
    ComPtr<ID3D11ShaderResourceView> texure_view;
    std::unique_ptr<DirectX::SpriteBatch> sprite_batch;
    ComPtr<IDXGISwapChain> swapChain;
    ComPtr<ID3D11DeviceContext> context;
    GLFWwindow* window;
};

// Error result enum for consistent error handling
enum class DirectXResult {
    Success,
    DeviceCreationFailed,
    BackBufferCreationFailed,
    ShaderLoadFailed,
    InputLayoutCreationFailed,
    VertexBufferCreationFailed,
    PixelBufferCreationFailed,
    TextureLoadFailed,
    InitializationFailed
};


struct Direct {
    Pointers pointers;
    int screen_width;
    int screen_height;
    D3D11_BUFFER_DESC vbDesc;
};

void LogDirectXError(const std::string& operation, HRESULT hr);
DirectX::XMFLOAT4 ConvertColorFloat4(Color color);
DirectX::XMVECTOR ConvertColorXMVector(Color color);
 DirectXResult CreateDevice(Direct& d,uint32_t width, uint32_t height);
 DirectXResult CreateBackBuffer(Direct& d);
void CreateViewPort(Direct& d,float width, float height);
 DirectXResult Resize(Direct& d, uint32_t width, uint32_t height);
 DirectXResult CreateShaders(Direct& d, Shaders& shaders);
 DirectXResult CreateInputLayouts(Direct& d,const std::vector<std::vector<D3D11_INPUT_ELEMENT_DESC>>& layouts);
DirectXResult CreateVertexBuffer(Direct& d, const std::vector<Vertex>& vertices, size_t count, D3D_PRIMITIVE_TOPOLOGY topology);
void DrawVertex(Direct& d,D3D_PRIMITIVE_TOPOLOGY topology, int element);
DirectXResult CreatePixelBuffer(Direct& d);
 DirectXResult UpdatePixelBuffer(Direct& d,const DirectX::XMFLOAT4& color, int element);
 inline void ClearBackground(Direct& d, const Color* color)
 {
     d.pointers.context->ClearRenderTargetView(d.pointers.renderTargetView.Get(), reinterpret_cast<const float*>(color));
 }
 inline void SetShaders(Direct& d)
 {
     d.pointers.context->VSSetShader(d.pointers.vertexShader.Get(), nullptr, 0);
     d.pointers.context->PSSetShader(d.pointers.pixelShader.Get(), nullptr, 0);
 }
 DirectXResult LoadTexture(Direct& d,const wchar_t* filename);
 DirectXResult LoadSprite(Direct& d,const wchar_t* filename);
 void DrawSprite(Direct& d,Sprite& sprite);
DirectXResult Init(Direct& d);