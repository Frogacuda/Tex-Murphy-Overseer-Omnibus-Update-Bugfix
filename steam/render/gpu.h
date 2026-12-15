#pragma once
#define WIN32_LEAN_AND_MEAN
#define NOMINMAX
#include <windows.h>
#include <d3d11.h>
#include <wrl/client.h>
#include "maps.h"
#include <cmath>
namespace native
{
using Microsoft::WRL::ComPtr;
struct Vertex
{
    float x, y, z, rhw;
    Pixel color, spec;
    float u, v;
};
static_assert(sizeof(Vertex) == 32);
struct Batch
{
    unsigned slot, first, count;
    bool bounded;
};
struct Rect
{
    float x, y, w, h;
};
struct VoicePlane
{
    const Pixel *pixels = nullptr;
    int x=0, y=0, w=0, h=0;
    bool docked=false;
};
Rect fit(unsigned w, unsigned h, unsigned uiW, unsigned uiH);
// One coordinate space for WinMan, camera, input and both CPU surfaces.
// The art profile depends on height. Only fixed artwork has an intrinsic width.
struct Screen
{
    unsigned w, h;
    static Screen forMonitor(unsigned width, unsigned height, unsigned artHeight)
    {
        unsigned base = artHeight * 4 / 3;
        auto logical = unsigned((uint64_t(width) * artHeight + height / 2) / height);
        return {std::max(base, logical), artHeight};
    }
    int inset() const
    {
        return (int(w) - int(h * 4 / 3)) / 2;
    }
    int center(int width) const
    {
        return (int(w) - width) / 2;
    }
    Rect view(unsigned width, unsigned height) const
    {
        return fit(width, height, w, h);
    }
    float horizontalFov(float base) const
    {
        return 2.f * std::atan(std::tan(base * .5f) * (float(w) / (h * 4.f / 3.f)));
    }
};
struct MovieFit
{
    // The numbered DVD picture runs approximately from scanline 60 to 409.
    // Center the 360-line 16:9 aperture on it, retaining guard lines on both sides.
    static constexpr unsigned top = 55, lines = 360;
    bool active = false, full = false;
    // The Steam bridge writes an unscaled, horizontally centered DVD frame at y=0.
    bool applicable(unsigned w, unsigned h) const
    {
        return active && w >= 720 && h >= 480;
    }
    Rect bounds(unsigned w, unsigned h) const
    {
        return full ? fit(w, h, 4, 3) : fit(w, h, 16, 9);
    }
};
inline void check(HRESULT hr)
{
    if (FAILED(hr))
        throw hr;
}
struct Gpu
{
    unsigned width = 0, height = 0, samples = 0, capacity = 0, uiW = 0, uiH = 0;
    unsigned sceneW = 0, sceneH = 0;
    ComPtr<ID3D11ShaderResourceView> scaledScene;
    D3D_FEATURE_LEVEL level{};
    ComPtr<ID3D11Device> dev;
    ComPtr<ID3D11DeviceContext> ctx;
    ComPtr<IDXGISwapChain> swap;
    ComPtr<ID3D11Texture2D> scene, finalImage, ui, dvdImage, titleImage, subtitleImage;
    ComPtr<ID3D11RenderTargetView> sceneView, finalView;
    ComPtr<ID3D11DepthStencilView> z;
    ComPtr<ID3D11VertexShader> vs, vsUI;
    ComPtr<ID3D11PixelShader> ps, psOpaque, psUI, psFilm, psFilmRange, psLinearRange, psGamma;
    ComPtr<ID3D11Texture2D> compositeImage;
    ComPtr<ID3D11RenderTargetView> compositeTarget;
    ComPtr<ID3D11ShaderResourceView> compositeSource;
    float gammaPower = 1;
    unsigned clientW = 0, clientH = 0;
    bool anisotropic = false;
    unsigned textW=0, textH=0;
    Rect output(unsigned w, unsigned h) const;
    bool trilinear = true, allowMSAA = true, software = false, cubicMovies = true, expandMovieRange = false;
    ComPtr<ID3D11SamplerState> repeat, clamp, pointRepeat, pointClamp, anisoRepeat, anisoClamp;
    ComPtr<ID3D11RasterizerState> raster, clipped;
    ComPtr<ID3D11BlendState> cutout, over;
    ComPtr<ID3D11InputLayout> layout;
    ComPtr<ID3D11Buffer> verts, view;
    ComPtr<ID3D11ShaderResourceView> uiView, dvdView, titleView, subtitleView;
    std::array<ComPtr<ID3D11ShaderResourceView>, 256> textures;
    std::array<bool, 256> keyed{};
    std::vector<Vertex> stream;
    std::vector<Batch> batches;
    void disconnect();
    void connect(HWND window, bool exclusive);
    void init(HWND window, unsigned w, unsigned h, bool warp = false);
    void upload(unsigned slot, const Image &im);
    void refresh(unsigned slot, const Image &im);
    void triangles(const Vertex *src, unsigned n, unsigned slot);
    void draw(Rect rect);
    void compose(const Pixel *pixels, unsigned w, unsigned h, bool world, const MovieFit *movie = nullptr,
                 const Pixel *picture = nullptr, bool immediate = false, const Pixel *artwork = nullptr,
                 bool examine = false, bool puzzle = false, bool heldPuzzle = false, const Pixel *subtitles = nullptr,
                 VoicePlane voice = {});
    std::vector<Pixel> readback();
};
} // namespace native
