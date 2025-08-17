#include "direct11.h"

// Helper function to log DirectX errors
void LogDirectXError(const std::string& operation, HRESULT hr) {
    std::cerr << "DirectX Error in " << operation << ": HRESULT = 0x"
              << std::hex << hr << std::dec << std::endl;
}

DirectX::XMFLOAT4 ConvertColorFloat4(Color color)
{
    DirectX::XMFLOAT4 Color = { color.r, color.g, color.b, color.a };
    return Color;
}

DirectX::XMVECTOR ConvertColorXMVector(Color color) {
    DirectX::XMVECTOR Color = DirectX::XMVectorSet(color.r, color.g, color.b, color.a);
    return Color;
}

DirectXResult CreateDevice(Direct& d, uint32_t width, uint32_t height)
{
    DXGI_SWAP_CHAIN_DESC sd = {};
    sd.BufferCount = 1;
    sd.BufferDesc.Width = width;
    sd.BufferDesc.Height = height;
    sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
    sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    sd.OutputWindow = glfwGetWin32Window(d.pointers.window);
    sd.SampleDesc.Count = 1;
    sd.Windowed = TRUE;

    D3D_FEATURE_LEVEL featureLevel;
    HRESULT hr = D3D11CreateDeviceAndSwapChain(
        nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, 0, nullptr, 0,
        D3D11_SDK_VERSION, &sd, d.pointers.swapChain.GetAddressOf(),
        d.pointers.device.GetAddressOf(), &featureLevel, d.pointers.context.GetAddressOf());

    if (FAILED(hr)) {
        LogDirectXError("CreateDevice", hr);
        return DirectXResult::DeviceCreationFailed;
    }

    return DirectXResult::Success;
}

DirectXResult CreateBackBuffer(Direct& d)
{
    ComPtr<ID3D11Texture2D> backBuffer;
    HRESULT hr = d.pointers.swapChain->GetBuffer(0, IID_PPV_ARGS(&backBuffer));

    if (FAILED(hr)) {
        LogDirectXError("GetBuffer", hr);
        return DirectXResult::BackBufferCreationFailed;
    }

    if (!backBuffer) {
        std::cerr << "DirectX Error: GetBuffer succeeded but returned null buffer" << std::endl;
        return DirectXResult::BackBufferCreationFailed;
    }

    hr = d.pointers.device->CreateRenderTargetView(backBuffer.Get(), nullptr,
        d.pointers.renderTargetView.GetAddressOf());

    if (FAILED(hr)) {
        LogDirectXError("CreateRenderTargetView", hr);
        return DirectXResult::BackBufferCreationFailed;
    }

    d.pointers.context->OMSetRenderTargets(1, d.pointers.renderTargetView.GetAddressOf(), nullptr);
    return DirectXResult::Success;
}

void CreateViewport(Direct& d, float width, float height)
{
    D3D11_VIEWPORT viewport = {};
    viewport.Width = width;
    viewport.Height = height;
    viewport.MinDepth = 0.0f;
    viewport.MaxDepth = 1.0f;
    d.pointers.context->RSSetViewports(1, &viewport);
}

DirectXResult Resize(Direct& d, uint32_t width, uint32_t height)
{
    d.pointers.renderTargetView.Reset();

    HRESULT hr = d.pointers.swapChain->ResizeBuffers(0, width, height, DXGI_FORMAT_UNKNOWN, 0);
    if (FAILED(hr)) {
        LogDirectXError("ResizeBuffers", hr);
        return DirectXResult::BackBufferCreationFailed;
    }

    DirectXResult result = CreateBackBuffer(d);
    if (result != DirectXResult::Success) {
        return result;
    }

    CreateViewport(d, static_cast<float>(width), static_cast<float>(height));
    return DirectXResult::Success;
}

DirectXResult CreateShaders(Direct& d, Shaders& shaders)
{
    HRESULT hr;

    // Load required vertex shader
    hr = D3DReadFileToBlob(shaders.vertex, d.pointers.vsBlob.GetAddressOf());
    if (FAILED(hr)) {
        LogDirectXError("D3DReadFileToBlob (vertex shader)", hr);
        return DirectXResult::ShaderLoadFailed;
    }

    // Load required pixel shader
    hr = D3DReadFileToBlob(shaders.pixel, d.pointers.psBlob.GetAddressOf());
    if (FAILED(hr)) {
        LogDirectXError("D3DReadFileToBlob (pixel shader)", hr);
        return DirectXResult::ShaderLoadFailed;
    }

    // Load optional shaders if specified
    if (shaders.other != nullptr) {
        if (shaders.geo != nullptr) {
            hr = D3DReadFileToBlob(shaders.geo, d.pointers.geoBlob.GetAddressOf());
            if (FAILED(hr)) {
                LogDirectXError("D3DReadFileToBlob (geometry shader)", hr);
                return DirectXResult::ShaderLoadFailed;
            }
            hr = d.pointers.device->CreateGeometryShader(d.pointers.geoBlob->GetBufferPointer(),
                d.pointers.geoBlob->GetBufferSize(), nullptr, d.pointers.geo_shader.GetAddressOf());
            if (FAILED(hr)) {
                LogDirectXError("CreateGeometryShader", hr);
                return DirectXResult::ShaderLoadFailed;
            }
        }

        if (shaders.hull != nullptr) {
            hr = D3DReadFileToBlob(shaders.hull, d.pointers.hull_blob.GetAddressOf());
            if (FAILED(hr)) {
                LogDirectXError("D3DReadFileToBlob (hull shader)", hr);
                return DirectXResult::ShaderLoadFailed;
            }
            hr = d.pointers.device->CreateHullShader(d.pointers.hull_blob->GetBufferPointer(),
                d.pointers.hull_blob->GetBufferSize(), nullptr, d.pointers.hull_shader.GetAddressOf());
            if (FAILED(hr)) {
                LogDirectXError("CreateHullShader", hr);
                return DirectXResult::ShaderLoadFailed;
            }
        }

        if (shaders.domain != nullptr) {
            hr = D3DReadFileToBlob(shaders.domain, d.pointers.domain_blob.GetAddressOf());
            if (FAILED(hr)) {
                LogDirectXError("D3DReadFileToBlob (domain shader)", hr);
                return DirectXResult::ShaderLoadFailed;
            }
            hr = d.pointers.device->CreateDomainShader(d.pointers.domain_blob->GetBufferPointer(),
                d.pointers.domain_blob->GetBufferSize(), nullptr, d.pointers.domain_shader.GetAddressOf());
            if (FAILED(hr)) {
                LogDirectXError("CreateDomainShader", hr);
                return DirectXResult::ShaderLoadFailed;
            }
        }

        if (shaders.compute != nullptr) {
            hr = D3DReadFileToBlob(shaders.compute, d.pointers.compute_blob.GetAddressOf());
            if (FAILED(hr)) {
                LogDirectXError("D3DReadFileToBlob (compute shader)", hr);
                return DirectXResult::ShaderLoadFailed;
            }
            hr = d.pointers.device->CreateComputeShader(d.pointers.compute_blob->GetBufferPointer(),
                d.pointers.compute_blob->GetBufferSize(), nullptr, d.pointers.compute_shader.GetAddressOf());
            if (FAILED(hr)) {
                LogDirectXError("CreateComputeShader", hr);
                return DirectXResult::ShaderLoadFailed;
            }
        }
    }

    // Create required shaders
    hr = d.pointers.device->CreateVertexShader(d.pointers.vsBlob->GetBufferPointer(),
        d.pointers.vsBlob->GetBufferSize(), nullptr, d.pointers.vertexShader.GetAddressOf());
    if (FAILED(hr)) {
        LogDirectXError("CreateVertexShader", hr);
        return DirectXResult::ShaderLoadFailed;
    }

    hr = d.pointers.device->CreatePixelShader(d.pointers.psBlob->GetBufferPointer(),
        d.pointers.psBlob->GetBufferSize(), nullptr, d.pointers.pixelShader.GetAddressOf());
    if (FAILED(hr)) {
        LogDirectXError("CreatePixelShader", hr);
        return DirectXResult::ShaderLoadFailed;
    }

    return DirectXResult::Success;
}

DirectXResult CreateInputLayouts(Direct& d, const std::vector<std::vector<D3D11_INPUT_ELEMENT_DESC>>& layouts)
{
    for (const auto& layout : layouts)
    {
        ComPtr<ID3D11InputLayout> newLayout;
        HRESULT hr = d.pointers.device->CreateInputLayout(
            layout.data(),
            static_cast<UINT>(layout.size()),
            d.pointers.vsBlob->GetBufferPointer(),
            d.pointers.vsBlob->GetBufferSize(),
            newLayout.GetAddressOf());

        if (FAILED(hr))
        {
            LogDirectXError("CreateInputLayout", hr);
            return DirectXResult::InputLayoutCreationFailed;
        }

        d.pointers.inputLayout.push_back(newLayout);
    }

    return DirectXResult::Success;
}

DirectXResult CreateVertexBuffer(Direct& d, const std::vector<Vertex>& vertices,
                                size_t count, D3D_PRIMITIVE_TOPOLOGY topology)
{
    D3D11_BUFFER_DESC vbDesc = {};
    vbDesc.ByteWidth = static_cast<UINT>(sizeof(Vertex) * count);
    vbDesc.Usage = D3D11_USAGE_DEFAULT;
    vbDesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

    D3D11_SUBRESOURCE_DATA vbData = {};
    vbData.pSysMem = vertices.data();

    ComPtr<ID3D11Buffer> buffer;
    HRESULT hr = d.pointers.device->CreateBuffer(&vbDesc, &vbData, buffer.GetAddressOf());
    if (FAILED(hr))
    {
        LogDirectXError("CreateBuffer (vertex)", hr);
        return DirectXResult::VertexBufferCreationFailed;
    }

    d.pointers.vertexBuffer.push_back(buffer);
    return DirectXResult::Success;
}

void DrawVertex(Direct& d, D3D_PRIMITIVE_TOPOLOGY topology, int element)
{
    if (element >= static_cast<int>(d.pointers.vertexBuffer.size())) {
        std::cerr << "DrawVertex Error: Invalid element index " << element << std::endl;
        return;
    }

    UINT stride = sizeof(Vertex);
    UINT offset = 0;
    ID3D11Buffer* buf = d.pointers.vertexBuffer[element].Get();
    d.pointers.context->IASetVertexBuffers(0, 1, &buf, &stride, &offset);
    d.pointers.context->IASetPrimitiveTopology(topology);
    d.pointers.context->IASetInputLayout(d.pointers.inputLayout[element].Get());
}

DirectXResult CreatePixelBuffer(Direct& d)
{
    D3D11_BUFFER_DESC vbDesc = {};
    //vbDesc.Usage = D3D11_USAGE_DYNAMIC;
    vbDesc.Usage = D3D11_USAGE_DYNAMIC;
    vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    vbDesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    vbDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    vbDesc.ByteWidth = sizeof(Float4);

    ComPtr<ID3D11Buffer> buffer;
    HRESULT hr = d.pointers.device->CreateBuffer(&vbDesc, nullptr, buffer.GetAddressOf());
    if (FAILED(hr))
    {
        LogDirectXError("CreateBuffer (pixel constant)", hr);
        return DirectXResult::PixelBufferCreationFailed;
    }

    d.pointers.pixel_buffer.push_back(buffer);
    return DirectXResult::Success;
}

DirectXResult UpdatePixelBuffer(Direct& d, const DirectX::XMFLOAT4& color, int element)
{
    if (element >= static_cast<int>(d.pointers.pixel_buffer.size())) {
        std::cerr << "UpdatePixelBuffer Error: Invalid element index " << element << std::endl;
        return DirectXResult::PixelBufferCreationFailed;
    }

    D3D11_MAPPED_SUBRESOURCE mappedResource;
    HRESULT hr = d.pointers.context->Map(d.pointers.pixel_buffer[element].Get(), 0,
                                        D3D11_MAP_WRITE_DISCARD, 0, &mappedResource);
    if (FAILED(hr))
    {
        LogDirectXError("Map (pixel buffer)", hr);
        return DirectXResult::PixelBufferCreationFailed;
    }

    memcpy(mappedResource.pData, &color, sizeof(Float4));
    d.pointers.context->Unmap(d.pointers.pixel_buffer[element].Get(), 0);
    ID3D11Buffer* pBuffer = d.pointers.pixel_buffer[element].Get();
    d.pointers.context->PSSetConstantBuffers(0, 1, &pBuffer);

    return DirectXResult::Success;
}

DirectXResult LoadTexture(Direct& d, const wchar_t* filename)
{
    HRESULT hr = DirectX::CreateWICTextureFromFile(
        d.pointers.device.Get(),
        filename,
        nullptr,
        d.pointers.texure_view.GetAddressOf());

    if (FAILED(hr))
    {
        LogDirectXError("CreateWICTextureFromFile", hr);
        std::wcerr << L"Failed to load texture: " << filename << std::endl;
        return DirectXResult::TextureLoadFailed;
    }

    return DirectXResult::Success;
}

DirectXResult LoadSprite(Direct& d, const wchar_t* filename)
{
    DirectXResult result = LoadTexture(d, filename);
    if (result != DirectXResult::Success) {
        return result;
    }

    try {
        d.pointers.sprite_batch = std::make_unique<DirectX::SpriteBatch>(d.pointers.context.Get());
    }
    catch (const std::exception& e) {
        std::cerr << "Failed to create SpriteBatch: " << e.what() << std::endl;
        return DirectXResult::InitializationFailed;
    }

    return DirectXResult::Success;
}

void DrawSprite(Direct& d, Sprite& sprite)
{
    if (!d.pointers.sprite_batch) {
        std::cerr << "DrawSprite Error: SpriteBatch not initialized" << std::endl;
        return;
    }

    if (!d.pointers.texure_view) {
        std::cerr << "DrawSprite Error: No texture loaded" << std::endl;
        return;
    }

    d.pointers.sprite_batch->Begin();
    d.pointers.sprite_batch->Draw(d.pointers.texure_view.Get(),
        sprite.pos,
        nullptr,
        sprite.color,
        sprite.rotation,
        sprite.origin,
        sprite.scale,
        sprite.effects,
        sprite.layerDepth);
    d.pointers.sprite_batch->End();
}

DirectXResult Init(Direct& d)
{
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW" << std::endl;
        return DirectXResult::InitializationFailed;
    }

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    d.pointers.window = glfwCreateWindow(d.screen_width, d.screen_height,
                                        "Direct3D 11 Triangle", nullptr, nullptr);
    if (!d.pointers.window) {
        std::cerr << "Failed to create GLFW window" << std::endl;
        glfwTerminate();
        return DirectXResult::InitializationFailed;
    }

    // Create DirectX device
    DirectXResult result = CreateDevice(d, d.screen_width, d.screen_height);
    if (result != DirectXResult::Success) {
        glfwDestroyWindow(d.pointers.window);
        glfwTerminate();
        return result;
    }

    // Setup blend state
    D3D11_BLEND_DESC blendDesc = {};
    blendDesc.RenderTarget[0].BlendEnable = TRUE;
    blendDesc.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
    blendDesc.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
    blendDesc.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
    blendDesc.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
    blendDesc.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
    blendDesc.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;

    ComPtr<ID3D11BlendState> blendState;
    HRESULT hr = d.pointers.device->CreateBlendState(&blendDesc, blendState.GetAddressOf());
    if (FAILED(hr)) {
        LogDirectXError("CreateBlendState", hr);
        glfwDestroyWindow(d.pointers.window);
        glfwTerminate();
        return DirectXResult::InitializationFailed;
    }

    float blendFactor[4] = { 0, 0, 0, 0 };
    d.pointers.context->OMSetBlendState(blendState.Get(), blendFactor, 0xffffffff);

    // Create back buffer
    result = CreateBackBuffer(d);
    if (result != DirectXResult::Success) {
        glfwDestroyWindow(d.pointers.window);
        glfwTerminate();
        return result;
    }

    CreateViewport(d, static_cast<float>(d.screen_width), static_cast<float>(d.screen_height));
    return DirectXResult::Success;
}