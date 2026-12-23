// UtilityLens: C++17, header-only lens warp + effects (no dependencies).
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <vector>

namespace ulens {

struct Params {
    float hfovDeg  = 100.f; // horizontal FOV of the SOURCE (rectilinear) image, 1..170
    float lambda   = 1.f;   // Zorin-Barr: 1 = rectilinear, 0 = stereographic (roundest shapes)
    float barrel   = 0.f;   // extra creative distortion: + barrel, - pincushion (-0.3..0.3)
    float chroma   = 0.f;   // chromatic aberration (0..0.02)
    float vignette = 0.f;   // edge darkening (0..1)
    float miniature = 0.f;  // tilt-shift blur radius, fraction of height (0..0.02)
    float focusY   = 0.55f; // sharp band centre (0..1)
    float focusH   = 0.12f; // sharp band half-height
};

struct Vec2 { float x, y; };

// Perspective radius (tan units) that lands at output radius q. R = corner radius.
// Forward map: q = lambda*r + (1-lambda)*(S+1) * r/(sqrt(1+r*r)+1), S = sqrt(1+R*R)
inline float inverseZorinBarr(float q, float R, float lambda) {
    const float k = (1.f - lambda) * (std::sqrt(1.f + R * R) + 1.f);
    float r = 0.f; // f is increasing and concave, so Newton from 0 cannot overshoot
    for (int i = 0; i < 10; ++i) {
        const float s  = std::sqrt(1.f + r * r);
        const float f  = lambda * r + k * r / (s + 1.f) - q;
        const float df = lambda + k / (s * (s + 1.f));
        r -= f / df;
    }
    return r;
}

// Output UV -> source UV (gather). aspect = width / height.
inline Vec2 sourceUV(Vec2 uv, const Params& p, float aspect, float chromaScale = 0.f) {
    const float tx = std::tan(std::clamp(p.hfovDeg, 1.f, 170.f) * 0.00872664626f);
    const float ty = tx / aspect;
    const float R  = std::sqrt(tx * tx + ty * ty);
    const float x = (uv.x * 2.f - 1.f) * tx, y = (uv.y * 2.f - 1.f) * ty;
    const float q = std::sqrt(x * x + y * y);
    if (q < 1e-6f) return uv;
    float r = inverseZorinBarr(q, R, std::clamp(p.lambda, 0.f, 1.f));
    const float n = q / R; // 0 centre, 1 corner; corners stay pinned
    r *= 1.f + p.barrel * (n * n - 1.f) + p.chroma * chromaScale * n * n;
    const float s = r / q;
    return { x * s / tx * 0.5f + 0.5f, y * s / ty * 0.5f + 0.5f };
}

struct Image {
    int w = 0, h = 0;
    std::vector<uint8_t> rgb;
    float sample(float u, float v, int c) const { // bilinear, clamped
        const float x = std::clamp(u * w - 0.5f, 0.f, w - 1.f);
        const float y = std::clamp(v * h - 0.5f, 0.f, h - 1.f);
        const int x0 = int(x), y0 = int(y);
        const int x1 = std::min(x0 + 1, w - 1), y1 = std::min(y0 + 1, h - 1);
        const float fx = x - x0, fy = y - y0;
        auto at = [&](int i, int j) { return float(rgb[(size_t(j) * w + i) * 3 + c]); };
        const float a = at(x0, y0) + (at(x1, y0) - at(x0, y0)) * fx;
        const float b = at(x0, y1) + (at(x1, y1) - at(x0, y1)) * fx;
        return a + (b - a) * fy;
    }
};

inline Image apply(const Image& in, const Params& p) {
    Image out = in;
    const float aspect = float(in.w) / in.h;
    for (int j = 0; j < in.h; ++j)
    for (int i = 0; i < in.w; ++i) {
        const Vec2 uv{ (i + 0.5f) / in.w, (j + 0.5f) / in.h };
        const float d = std::max(0.f, std::fabs(uv.y - p.focusY) - p.focusH);
        const float blur = p.miniature * std::min(1.f, d / 0.25f);
        const float dx = uv.x * 2 - 1, dy = uv.y * 2 - 1;
        const float vig = 1.f - p.vignette * std::min(1.f, (dx * dx + dy * dy) * 0.5f);
        for (int c = 0; c < 3; ++c) {
            const Vec2 s = sourceUV(uv, p, aspect, float(c - 1));
            float sum = 0.f; int count = 0;
            for (int t = 0; t < (blur > 0 ? 17 : 1); ++t) { // golden-angle disc
                const float rad = blur * std::sqrt(t / 16.f), a = t * 2.39996323f;
                sum += in.sample(s.x + rad * std::cos(a) / aspect, s.y + rad * std::sin(a), c);
                ++count;
            }
            out.rgb[(size_t(j) * in.w + i) * 3 + c] =
                uint8_t(std::clamp(sum / count * vig + 0.5f, 0.f, 255.f));
        }
    }
    return out;
}

} // namespace ulens
