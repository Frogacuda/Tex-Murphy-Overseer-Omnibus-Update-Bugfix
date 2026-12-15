#include "gpu.h"
#include "build/world.h"
#include "build/overlay.h"
#include "build/surface.h"
#include "build/opaqueSurface.h"
#include <emmintrin.h>
#include "build/displayGamma.h"
#include "build/layer.h"
#include "build/film.h"
#include "build/filmRange.h"
#include "build/linearRange.h"
namespace native
{
constexpr DXGI_FORMAT color = DXGI_FORMAT_R8G8B8A8_UNORM, depth = DXGI_FORMAT_D24_UNORM_S8_UINT;
Rect fit(unsigned w, unsigned h, unsigned uiW, unsigned uiH)
{
    float s = std::min(float(w) / uiW, float(h) / uiH);
    return {(w - uiW * s) * .5f, (h - uiH * s) * .5f, uiW * s, uiH * s};
}
static D3D11_TEXTURE2D_DESC desc(unsigned w, unsigned h, DXGI_FORMAT format, unsigned bind, unsigned samples = 1)
{
    D3D11_TEXTURE2D_DESC t = {};
    t.Width = w;
    t.Height = h;
    t.MipLevels = t.ArraySize = 1;
    t.Format = format;
    t.SampleDesc.Count = samples;
    t.BindFlags = bind;
    return t;
}
Rect Gpu::output(unsigned w, unsigned h) const
{
    if (!clientW || !clientH)
        return fit(width, height, w, h);
    auto r = fit(clientW, clientH, w, h);
    return {r.x * width / clientW, r.y * height / clientH, r.w * width / clientW, r.h * height / clientH};
}
void Gpu::disconnect()
{
    if (!ctx)
        return;
    ctx->ClearState();
    finalView.Reset();
    finalImage.Reset();
    if (swap)
    {
        BOOL exclusive = FALSE;
        if (SUCCEEDED(swap->GetFullscreenState(&exclusive, nullptr)) && exclusive)
            swap->SetFullscreenState(FALSE, nullptr);
        swap.Reset();
    }
    ctx->Flush();
}
void Gpu::connect(HWND window, bool exclusive)
{
    auto w = width, h = height;
    if (window)
    {
        ComPtr<IDXGIDevice> dx;
        ComPtr<IDXGIAdapter> adapter;
        ComPtr<IDXGIFactory> factory;
        check(dev.As(&dx));
        check(dx->GetAdapter(&adapter));
        check(adapter->GetParent(IID_PPV_ARGS(&factory)));
        DXGI_SWAP_CHAIN_DESC s = {};
        s.BufferDesc.Width = w;
        s.BufferDesc.Height = h;
        s.BufferDesc.Format = color;
        s.SampleDesc.Count = 1;
        s.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        s.BufferCount = 2;
        s.OutputWindow = window;
        s.Windowed = TRUE;
        s.SwapEffect = exclusive ? DXGI_SWAP_EFFECT_DISCARD : DXGI_SWAP_EFFECT_FLIP_DISCARD;
        if (exclusive)
            s.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
        if (FAILED(factory->CreateSwapChain(dev.Get(), &s, &swap)))
        {
            s.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;
            check(factory->CreateSwapChain(dev.Get(), &s, &swap));
        }
        factory->MakeWindowAssociation(window, DXGI_MWA_NO_ALT_ENTER);
        if (exclusive)
        {
            ComPtr<IDXGIOutput> output;
            check(swap->GetContainingOutput(&output));
            check(swap->SetFullscreenState(TRUE, output.Get()));
            check(swap->ResizeTarget(&s.BufferDesc));
            check(swap->ResizeBuffers(2, w, h, color, s.Flags));
        }
        check(swap->GetBuffer(0, IID_PPV_ARGS(&finalImage)));
    }
    else
    {
        auto target = desc(w, h, color, D3D11_BIND_RENDER_TARGET);
        check(dev->CreateTexture2D(&target, nullptr, &finalImage));
    }
    check(dev->CreateRenderTargetView(finalImage.Get(), nullptr, &finalView));
}
void Gpu::init(HWND window, unsigned w, unsigned h, bool warp)
{
    width = w;
    height = h;
    D3D_FEATURE_LEVEL levels[] = {D3D_FEATURE_LEVEL_11_0, D3D_FEATURE_LEVEL_10_1, D3D_FEATURE_LEVEL_10_0};
    auto create = [&](D3D_DRIVER_TYPE type) {
        return D3D11CreateDevice(nullptr, type, nullptr, 0, levels, 3, D3D11_SDK_VERSION, &dev, &level, &ctx);
    };
    if (warp || FAILED(create(D3D_DRIVER_TYPE_HARDWARE)))
    {
        check(create(D3D_DRIVER_TYPE_WARP));
        software = true;
        anisotropic = allowMSAA = false;
        cubicMovies = false;
    }
    samples = 1;
    if (allowMSAA && !software)
        for (UINT n : {4u, 2u})
        {
            UINT cq = 0, dq = 0;
            if (SUCCEEDED(dev->CheckMultisampleQualityLevels(color, n, &cq)) &&
                SUCCEEDED(dev->CheckMultisampleQualityLevels(depth, n, &dq)) && cq && dq)
            {
                samples = n;
                break;
            }
        }
    // Limit only WARP's world raster. Keep presentation, movie, text,
    // cursor coordinates and menu geometry at the requested resolution.
    sceneW = w;
    sceneH = h;
    constexpr double worldBudget = 1920.0 * 1080;
    if (software && double(w) * h > worldBudget)
    {
        const double scale = std::sqrt(worldBudget / (double(w) * h));
        sceneW = std::max(1u, unsigned(std::lround(w * scale)));
        sceneH = std::max(1u, unsigned(std::lround(h * scale)));
    }
    const bool scaleWorld = sceneW != w || sceneH != h;
    auto target = desc(sceneW, sceneH, color, D3D11_BIND_RENDER_TARGET |
                       (scaleWorld ? D3D11_BIND_SHADER_RESOURCE : 0), samples);
    check(dev->CreateTexture2D(&target, nullptr, &scene));
    check(dev->CreateRenderTargetView(scene.Get(), nullptr, &sceneView));
    if (scaleWorld)
        check(dev->CreateShaderResourceView(scene.Get(), nullptr, &scaledScene));
    target = desc(sceneW, sceneH, depth, D3D11_BIND_DEPTH_STENCIL, samples);
    ComPtr<ID3D11Texture2D> db;
    check(dev->CreateTexture2D(&target, nullptr, &db));
    check(dev->CreateDepthStencilView(db.Get(), nullptr, &z));
    connect(window, false);
    check(dev->CreateVertexShader(world, sizeof(world), nullptr, &vs));
    check(dev->CreateVertexShader(overlay, sizeof(overlay), nullptr, &vsUI));
    check(dev->CreatePixelShader(displayGamma, sizeof(displayGamma), nullptr, &psGamma));
    check(dev->CreatePixelShader(surface, sizeof(surface), nullptr, &ps));
    check(dev->CreatePixelShader(layer, sizeof(layer), nullptr, &psUI));
    check(dev->CreatePixelShader(film, sizeof(film), nullptr, &psFilm));
    check(dev->CreatePixelShader(filmRange, sizeof(filmRange), nullptr, &psFilmRange));
    check(dev->CreatePixelShader(linearRange, sizeof(linearRange), nullptr, &psLinearRange));
    D3D11_INPUT_ELEMENT_DESC fields[] = {
        {"POSITION", 0, DXGI_FORMAT_R32G32B32A32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"COLOR", 0, color, 0, 16, D3D11_INPUT_PER_VERTEX_DATA, 0},
        {"TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 24, D3D11_INPUT_PER_VERTEX_DATA, 0}};
    check(dev->CreateInputLayout(fields, 3, world, sizeof(world), &layout));
    D3D11_SAMPLER_DESC sm = {};
    sm.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    sm.MaxLOD = D3D11_FLOAT32_MAX;
    sm.MaxAnisotropy = 1;
    sm.ComparisonFunc = D3D11_COMPARISON_NEVER;
    sm.AddressU = sm.AddressV = sm.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    check(dev->CreateSamplerState(&sm, &repeat));
    sm.AddressU = sm.AddressV = sm.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
    check(dev->CreateSamplerState(&sm, &clamp));
    sm.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
    check(dev->CreateSamplerState(&sm, &pointClamp));
    sm.AddressU = sm.AddressV = sm.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    check(dev->CreateSamplerState(&sm, &pointRepeat));
    if (!software)
    {
        sm.Filter = D3D11_FILTER_ANISOTROPIC;
        sm.MaxAnisotropy = 8;
        check(dev->CreateSamplerState(&sm, &anisoRepeat));
        sm.AddressU = sm.AddressV = sm.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        check(dev->CreateSamplerState(&sm, &anisoClamp));
    }
    D3D11_RASTERIZER_DESC rs = {};
    rs.FillMode = D3D11_FILL_SOLID;
    rs.CullMode = D3D11_CULL_NONE;
    rs.DepthClipEnable = TRUE;
    rs.MultisampleEnable = samples > 1;
    check(dev->CreateRasterizerState(&rs, &raster));
    if (software)
    {
        rs.ScissorEnable = TRUE;
        check(dev->CreateRasterizerState(&rs, &clipped));
        check(dev->CreatePixelShader(opaqueSurface, sizeof(opaqueSurface), nullptr, &psOpaque));
    }
    D3D11_BLEND_DESC blend = {};
    blend.AlphaToCoverageEnable = samples > 1;
    auto &rt = blend.RenderTarget[0];
    rt.RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
    rt.SrcBlend = rt.SrcBlendAlpha = D3D11_BLEND_ONE;
    rt.DestBlend = rt.DestBlendAlpha = D3D11_BLEND_INV_SRC_ALPHA;
    rt.BlendOp = rt.BlendOpAlpha = D3D11_BLEND_OP_ADD;
    check(dev->CreateBlendState(&blend, &cutout));
    blend.AlphaToCoverageEnable = FALSE;
    rt.BlendEnable = TRUE;
    check(dev->CreateBlendState(&blend, &over));
    D3D11_BUFFER_DESC cb = {};
    cb.ByteWidth = 32;
    cb.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    check(dev->CreateBuffer(&cb, nullptr, &view));
}
void Gpu::upload(unsigned slot, const Image &im)
{
    if (slot >= textures.size() || im.indices.size() != uint64_t(im.w) * im.h)
        throw std::runtime_error("upload");
    keyed[slot] = im.keyed;
    auto pixels = im.rgba();
    auto t = desc(im.w, im.h, color, D3D11_BIND_SHADER_RESOURCE | D3D11_BIND_RENDER_TARGET);
    t.MipLevels = 0;
    t.MiscFlags = D3D11_RESOURCE_MISC_GENERATE_MIPS;
    ComPtr<ID3D11Texture2D> tex;
    check(dev->CreateTexture2D(&t, nullptr, &tex));
    ctx->UpdateSubresource(tex.Get(), 0, nullptr, pixels.data(), im.w * 4, 0);
    check(dev->CreateShaderResourceView(tex.Get(), nullptr, textures[slot].ReleaseAndGetAddressOf()));
    ctx->GenerateMips(textures[slot].Get());
}
void Gpu::refresh(unsigned slot, const Image &im)
{
    if (slot >= textures.size() || !textures[slot] || im.indices.size() != uint64_t(im.w) * im.h)
        throw std::runtime_error("refresh");
    ComPtr<ID3D11Resource> texture;
    textures[slot]->GetResource(&texture);
    auto pixels = im.rgba();
    ctx->UpdateSubresource(texture.Get(), 0, nullptr, pixels.data(), im.w * 4, 0);
    ctx->GenerateMips(textures[slot].Get());
}
void Gpu::triangles(const Vertex *src, unsigned n, unsigned slot)
{
    if (n < 3 || n > 4096 || slot >= 256 || !textures[slot])
        return;
    // Keep cutouts from sampling the far side at their edges. Respect explicit tiling.
    bool bounded = keyed[slot] && std::all_of(src, src + n, [](const Vertex &v) {
                       return v.u >= -0.0001f && v.u <= 1.0001f && v.v >= -0.0001f && v.v <= 1.0001f;
                   });
    if (batches.empty() || batches.back().slot != slot || batches.back().bounded != bounded)
        batches.push_back({slot, unsigned(stream.size()), 0, bounded});
    for (unsigned i = 2; i < n; i++)
    {
        stream.push_back(src[0]);
        stream.push_back(src[i - 1]);
        stream.push_back(src[i]);
        batches.back().count += 3;
    }
}
void Gpu::draw(Rect rect)
{
    auto area = clientW ? output(unsigned(rect.w), unsigned(rect.h)) : Rect{0, 0, float(width), float(height)};
    const float sx = float(sceneW) / width, sy = float(sceneH) / height;
    D3D11_VIEWPORT vp{area.x * sx, area.y * sy, area.w * sx, area.h * sy, 0, 1};
    ctx->RSSetViewports(1, &vp);
    ctx->RSSetState(raster.Get());
    float black[] = {0, 0, 0, 1};
    ctx->ClearRenderTargetView(sceneView.Get(), black);
    ctx->ClearDepthStencilView(z.Get(), D3D11_CLEAR_DEPTH, 1, 0);
    if (stream.empty())
        return;
    if (stream.size() > capacity)
    {
        capacity = std::max(8192u, unsigned(stream.size() * 3 / 2));
        D3D11_BUFFER_DESC vb = {};
        vb.ByteWidth = sizeof(Vertex) * capacity;
        vb.Usage = D3D11_USAGE_DYNAMIC;
        vb.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        vb.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        check(dev->CreateBuffer(&vb, nullptr, verts.ReleaseAndGetAddressOf()));
    }
    D3D11_MAPPED_SUBRESOURCE map;
    check(ctx->Map(verts.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &map));
    memcpy(map.pData, stream.data(), stream.size() * sizeof(Vertex));
    ctx->Unmap(verts.Get(), 0);
    float data[] = {rect.x, rect.y, rect.w, rect.h, 1.f, 0, 0, 0};
    ctx->UpdateSubresource(view.Get(), 0, nullptr, data, 0, 0);
    ctx->PSSetConstantBuffers(0, 1, view.GetAddressOf());
    ctx->VSSetConstantBuffers(0, 1, view.GetAddressOf());
    ctx->OMSetRenderTargets(1, sceneView.GetAddressOf(), z.Get());
    ctx->OMSetBlendState(cutout.Get(), nullptr, ~0u);
    unsigned stride = 32, offset = 0;
    ctx->IASetVertexBuffers(0, 1, verts.GetAddressOf(), &stride, &offset);
    ctx->IASetInputLayout(layout.Get());
    ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    ctx->VSSetShader(vs.Get(), nullptr, 0);
    ID3D11PixelShader *active = nullptr;
    const bool useAniso = !software && anisotropic;
    auto wrapSampler = (!trilinear ? pointRepeat : useAniso ? anisoRepeat : repeat).GetAddressOf();
    auto edgeSampler = (!trilinear ? pointClamp : useAniso ? anisoClamp : clamp).GetAddressOf();
    ctx->PSSetSamplers(0, 1, wrapSampler);
    for (auto b : batches)
    {
        auto shader = software && !keyed[b.slot] ? psOpaque.Get() : ps.Get();
        if (active != shader)
        {
            ctx->PSSetShader(shader, nullptr, 0);
            active = shader;
        }
        ctx->PSSetSamplers(0, 1, b.bounded ? edgeSampler : wrapSampler);
        ctx->PSSetShaderResources(0, 1, textures[b.slot].GetAddressOf());
        ctx->Draw(b.count, b.first);
    }
    ctx->OMSetRenderTargets(0, nullptr, nullptr);
    stream.clear();
    batches.clear();
}
// A WARP frame often contains only a pointer over the world or captions
// over a movie. Find the occupied part of the premultiplied overlay using
// SSE2. Recompose the background every frame, including under the old cursor.
static D3D11_BOX visibleOverlay(const Pixel *pixels, unsigned w, unsigned h)
{
    D3D11_BOX box{w, h, 0, 0, 0, 1};
    const auto zero = _mm_setzero_si128();
    for (unsigned y = 0; y < h; ++y)
    {
        auto line = pixels + y * w;
        unsigned first = 0, last = w;
        auto clear = [&](unsigned x) {
            auto block = _mm_loadu_si128(reinterpret_cast<const __m128i *>(line + x));
            return _mm_movemask_epi8(_mm_cmpeq_epi8(block, zero)) == 0xffff;
        };
        while (first + 4 <= w && clear(first))
            first += 4;
        while (first < w && !line[first])
            ++first;
        if (first == w)
            continue;
        while (last >= first + 4 && clear(last - 4))
            last -= 4;
        box.left = std::min(box.left, first);
        box.right = std::max(box.right, last);
        box.top = std::min(box.top, y);
        box.bottom = y + 1;
    }
    return box;
}
void Gpu::compose(const Pixel *pixels, unsigned w, unsigned h, bool showWorld, const MovieFit *movie,
                  const Pixel *picture, bool immediate, const Pixel *artwork, bool examine, bool puzzle, bool heldPuzzle,
                  const Pixel *subtitles, VoicePlane voice)
{
    // The final gamma pass covers the matte and the artwork together.
    // Dominant borders in EXAM GIF/FLC files and OVERSEER.GIF respectively.
    const float shade = examine ? 16.f : 0.f;
    bool titleMatte = artwork && !heldPuzzle && !examine && !puzzle;
    float clear[] = {(titleMatte ? 11.f : shade) / 255.f, (titleMatte ? 5.f : shade) / 255.f,
                     (titleMatte ? 7.f : shade) / 255.f, 1};
    const bool adjust = gammaPower != 1.f;
    if (adjust && !compositeImage)
    {
        auto t = desc(width, height, color, D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE);
        ComPtr<ID3D11Texture2D> image;
        check(dev->CreateTexture2D(&t, nullptr, &image));
        check(dev->CreateRenderTargetView(image.Get(), nullptr, compositeTarget.ReleaseAndGetAddressOf()));
        check(dev->CreateShaderResourceView(image.Get(), nullptr, compositeSource.ReleaseAndGetAddressOf()));
        compositeImage = std::move(image);
    }
    auto target = adjust ? compositeTarget.Get() : finalView.Get();
    auto destination = adjust ? compositeImage.Get() : finalImage.Get();
    if (!showWorld)
        ctx->ClearRenderTargetView(target, clear);
    else if (scaledScene)
    {
        D3D11_VIEWPORT vp{0, 0, float(width), float(height), 0, 1};
        ctx->RSSetViewports(1, &vp);
        ctx->RSSetState(raster.Get());
        ctx->IASetInputLayout(nullptr);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->OMSetRenderTargets(1, &target, nullptr);
        ctx->OMSetBlendState(nullptr, nullptr, ~0u);
        ctx->VSSetShader(vsUI.Get(), nullptr, 0);
        ctx->PSSetShader(psOpaque.Get(), nullptr, 0);
        ctx->PSSetSamplers(0, 1, clamp.GetAddressOf());
        ctx->PSSetShaderResources(0, 1, scaledScene.GetAddressOf());
        ctx->Draw(3, 0);
        ID3D11ShaderResourceView *empty = nullptr;
        ctx->PSSetShaderResources(0, 1, &empty);
        ctx->OMSetRenderTargets(0, nullptr, nullptr);
    }
    else if (samples > 1)
        ctx->ResolveSubresource(destination, 0, scene.Get(), 0, color);
    else
        ctx->CopyResource(destination, scene.Get());
    if (pixels)
    {
        if (w != uiW || h != uiH)
        {
            auto t = desc(w, h, color, D3D11_BIND_SHADER_RESOURCE);
            check(dev->CreateTexture2D(&t, nullptr, ui.ReleaseAndGetAddressOf()));
            check(dev->CreateShaderResourceView(ui.Get(), nullptr, uiView.ReleaseAndGetAddressOf()));
            uiW = w;
            uiH = h;
        }
        const bool sparse = software && !examine && (showWorld || picture);
        auto box = sparse ? visibleOverlay(pixels, w, h) : D3D11_BOX{0, 0, 0, w, h, 1};
        bool hasUI = box.right != 0;
        if (hasUI)
        {
            // Include a transparent gutter for samples along the scissor edge.
            auto pad = [](unsigned x) { return x > 2 ? x - 2 : 0; };
            D3D11_BOX upload{pad(box.left), pad(box.top), 0, std::min(w, box.right + 2),
                             std::min(h, box.bottom + 2), 1};
            ctx->UpdateSubresource(ui.Get(), 0, &upload, pixels + upload.top * w + upload.left, 4 * w, 0);
        }
        ctx->PSSetConstantBuffers(0, 1, view.GetAddressOf());
        auto renderLayer = [&](Rect src, Rect r, bool video = false, bool backdrop = false, bool text = false) {
            float data[] = {src.x, src.y, src.w, src.h, 1.f, 0, 0, 0};
            ctx->UpdateSubresource(view.Get(), 0, nullptr, data, 0, 0);
            D3D11_VIEWPORT vp{r.x, r.y, r.w, r.h, 0, 1};
            ctx->RSSetViewports(1, &vp);
            if (sparse && !video && !backdrop && !text)
            {
                float sx = r.w / w, sy = r.h / h;
                D3D11_RECT clip{LONG(std::floor(r.x + (box.left - .5f) * sx)),
                                LONG(std::floor(r.y + (box.top - .5f) * sy)),
                                LONG(std::ceil(r.x + (box.right + .5f) * sx)),
                                LONG(std::ceil(r.y + (box.bottom + .5f) * sy))};
                ctx->RSSetState(clipped.Get());
                ctx->RSSetScissorRects(1, &clip);
            }
            else
                ctx->RSSetState(raster.Get());
            ctx->IASetInputLayout(nullptr);
            ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
            ctx->OMSetRenderTargets(1, &target, nullptr);
            ctx->OMSetBlendState(over.Get(), nullptr, ~0u);
            ctx->VSSetShader(vsUI.Get(), nullptr, 0);
            auto shader = psUI.Get();
            if (video)
            {
                if (cubicMovies)
                    shader = expandMovieRange ? psFilmRange.Get() : psFilm.Get();
                else if (expandMovieRange)
                    shader = psLinearRange.Get();
            }
            ctx->PSSetShader(shader, nullptr, 0);
            ctx->PSSetSamplers(0, 1, clamp.GetAddressOf());
            ctx->PSSetShaderResources(0, 1,
                                      text       ? subtitleView.GetAddressOf()
                                      : video    ? dvdView.GetAddressOf()
                                      : backdrop ? titleView.GetAddressOf()
                                                 : uiView.GetAddressOf());
            ctx->Draw(3, 0);
        };
        auto canvas = output(w, h);
        if (picture && movie && movie->applicable(w, h))
        {
            if (!dvdView)
            {
                auto t = desc(720, 480, color, D3D11_BIND_SHADER_RESOURCE);
                check(dev->CreateTexture2D(&t, nullptr, dvdImage.ReleaseAndGetAddressOf()));
                check(dev->CreateShaderResourceView(dvdImage.Get(), nullptr, dvdView.ReleaseAndGetAddressOf()));
            }
            ctx->UpdateSubresource(dvdImage.Get(), 0, nullptr, picture, 720 * 4, 0);
            renderLayer(
                {0, movie->full ? 0.f : float(MovieFit::top), 720.f, movie->full ? 480.f : float(MovieFit::lines)},
                movie->full ? output(4, 3) : output(16, 9), true);
        }
        auto renderText = [&](const Pixel *data, unsigned tw, unsigned th, Rect r) {
            if (!subtitleView || tw!=textW || th!=textH)
            {
                auto t = desc(tw, th, color, D3D11_BIND_SHADER_RESOURCE);
                check(dev->CreateTexture2D(&t, nullptr, subtitleImage.ReleaseAndGetAddressOf()));
                check(dev->CreateShaderResourceView(subtitleImage.Get(), nullptr, subtitleView.ReleaseAndGetAddressOf()));
                textW=tw;
                textH=th;
            }
            ctx->UpdateSubresource(subtitleImage.Get(), 0, nullptr, data, tw * 4, 0);
            renderLayer({0, 0, float(tw), float(th)}, r, false, false, true);
        };
        auto strip = output(640, 480);
        strip.y += strip.h * (400.f / 480.f);
        strip.h *= 80.f / 480.f;
        if (picture && subtitles && movie && movie->applicable(w, h))
            renderText(subtitles,640,80,strip);
        if (artwork && !examine && !puzzle)
        {
            if (!titleView)
            {
                auto t = desc(640, 480, color, D3D11_BIND_SHADER_RESOURCE);
                D3D11_SUBRESOURCE_DATA initial{artwork, 640 * 4, 0};
                check(dev->CreateTexture2D(&t, &initial, titleImage.ReleaseAndGetAddressOf()));
                check(dev->CreateShaderResourceView(titleImage.Get(), nullptr, titleView.ReleaseAndGetAddressOf()));
            }
            renderLayer({0, 0, 640, 480}, output(640, 480), false, true);
        }
        if (puzzle)
            renderLayer({0, 0, 640, 480}, output(640, 480));
        else if (examine && w >= 640 && h >= 480)
            renderLayer({float((w - 640) / 2), float((h - 480) / 2), 640, 480}, output(640, 480));
        else if (hasUI)
            renderLayer({0, 0, float(w), float(h)}, canvas);
        if (voice.pixels)
        {
            auto r=strip;
            if (!voice.docked)
            {
                // Use the transform of the surface that owns the text.
                // An interactive prompt keeps its authored position.
                auto area=puzzle || examine ? output(640,480) : canvas;
                float sx=area.w/(puzzle || examine ? 640 : w), sy=area.h/(puzzle || examine ? 480 : h);
                int x=voice.x, y=voice.y;
                if (examine && !puzzle) { x-=int(w-640)/2; y-=int(h-480)/2; }
                r={area.x+x*sx,area.y+y*sy,voice.w*sx,voice.h*sy};
            }
            renderText(voice.pixels,voice.w,voice.h,r);
        }
        ctx->OMSetRenderTargets(0, nullptr, nullptr);
    }
    if (adjust)
    {
        const float data[] = {0, 0, float(width), float(height), gammaPower, 0, 0, 0};
        ctx->UpdateSubresource(view.Get(), 0, nullptr, data, 0, 0);
        ctx->PSSetConstantBuffers(0, 1, view.GetAddressOf());
        D3D11_VIEWPORT vp{0, 0, float(width), float(height), 0, 1};
        ctx->RSSetViewports(1, &vp);
        ctx->RSSetState(raster.Get());
        ctx->IASetInputLayout(nullptr);
        ctx->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        ctx->OMSetRenderTargets(1, finalView.GetAddressOf(), nullptr);
        ctx->OMSetBlendState(nullptr, nullptr, ~0u);
        ctx->VSSetShader(vsUI.Get(), nullptr, 0);
        ctx->PSSetShader(psGamma.Get(), nullptr, 0);
        ctx->PSSetShaderResources(0, 1, compositeSource.GetAddressOf());
        ctx->Draw(3, 0);
        ID3D11ShaderResourceView *empty = nullptr;
        ctx->PSSetShaderResources(0, 1, &empty);
        ctx->OMSetRenderTargets(0, nullptr, nullptr);
    }
    if (swap)
        check(swap->Present(immediate ? 0 : 1, 0));
}
std::vector<Pixel> Gpu::readback()
{
    auto t = desc(width, height, color, 0);
    t.Usage = D3D11_USAGE_STAGING;
    t.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
    ComPtr<ID3D11Texture2D> copy;
    check(dev->CreateTexture2D(&t, nullptr, &copy));
    ctx->CopyResource(copy.Get(), finalImage.Get());
    std::vector<Pixel> result(width * height);
    D3D11_MAPPED_SUBRESOURCE m;
    check(ctx->Map(copy.Get(), 0, D3D11_MAP_READ, 0, &m));
    for (unsigned i = 0; i < height; i++)
        memcpy(result.data() + width * i, (uint8_t *)m.pData + i * m.RowPitch, width * 4);
    ctx->Unmap(copy.Get(), 0);
    return result;
}
} // namespace native
