// Usage: ulens in.ppm out.ppm [hfov lambda barrel chroma vignette miniature]
//        ulens --test
#include "UtilityLens.h"
#include <cstdio>
#include <cstdlib>
#include <fstream>
#include <string>
using namespace ulens;

static int test() {
    int fails = 0;
    auto check = [&](bool ok, const char* name) { std::printf("%s %s\n", ok ? "PASS" : "FAIL", name); fails += !ok; };
    bool round = true, identity = true, corner = true, inside = true;
    for (float fov : {60.f, 90.f, 120.f, 150.f, 170.f})
    for (float l : {0.f, 0.25f, 0.5f, 0.75f, 1.f}) {
        const float R = std::tan(fov * 0.00872664626f) * 1.147f;
        const float k = (1 - l) * (std::sqrt(1 + R * R) + 1);
        for (int i = 0; i <= 100; ++i) {
            const float q = R * i / 100.f, r = inverseZorinBarr(q, R, l);
            const float back = l * r + k * r / (std::sqrt(1 + r * r) + 1);
            round &= std::fabs(back - q) < 1e-4f * (1 + R);
            Params p; p.hfovDeg = fov; p.lambda = l;
            const Vec2 uv{ i / 100.f, 0.3f }, s = sourceUV(uv, p, 16.f / 9.f);
            inside &= s.x > -1e-4f && s.x < 1.0001f && s.y > -1e-4f && s.y < 1.0001f;
            if (l == 1.f) identity &= std::fabs(s.x - uv.x) < 1e-4f && std::fabs(s.y - uv.y) < 1e-4f;
        }
        Params p; p.hfovDeg = fov; p.lambda = l;
        const Vec2 c = sourceUV({1, 1}, p, 16.f / 9.f);
        corner &= std::fabs(c.x - 1) < 1e-3f && std::fabs(c.y - 1) < 1e-3f;
    }
    check(round, "inverse round-trips");
    check(identity, "lambda=1 is identity");
    check(corner, "corners pinned");
    check(inside, "never samples off-frame (no barrel/chroma)");
    return fails;
}

int main(int argc, char** argv) {
    if (argc == 2 && std::string(argv[1]) == "--test") return test();
    if (argc < 3) { std::puts("usage: ulens in.ppm out.ppm [hfov lambda barrel chroma vignette miniature]"); return 2; }
    std::ifstream f(argv[1], std::ios::binary);
    std::string magic; Image img; int maxv = 0;
    f >> magic >> img.w >> img.h >> maxv; f.get();
    if (!f || magic != "P6" || maxv != 255 || img.w < 1 || img.h < 1 || img.w > 16384 || img.h > 16384) {
        std::puts("need an 8-bit P6 PPM without comment lines"); return 1;
    }
    img.rgb.resize(size_t(img.w) * img.h * 3);
    if (!f.read(reinterpret_cast<char*>(img.rgb.data()), img.rgb.size())) { std::puts("truncated file"); return 1; }
    Params p;
    float* v[] = { &p.hfovDeg, &p.lambda, &p.barrel, &p.chroma, &p.vignette, &p.miniature };
    for (int i = 0; i < 6 && i + 3 < argc; ++i) *v[i] = std::strtof(argv[i + 3], nullptr);
    const Image out = apply(img, p);
    std::ofstream o(argv[2], std::ios::binary);
    o << "P6\n" << out.w << ' ' << out.h << "\n255\n";
    o.write(reinterpret_cast<const char*>(out.rgb.data()), out.rgb.size());
    return o ? 0 : 1;
}
