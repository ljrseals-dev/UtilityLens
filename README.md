# UtilityLens

## Standalone
    g++ -std=c++17 -O2 -Wall -Wextra main.cpp -o ulens
    ./ulens --test
    ./ulens in.ppm out.ppm 120 0.4 0 0.002 0.25 0

## Unreal (not compiled or run against an engine yet)
1. New material: Domain = Post Process, location = after tonemapping.
2. Add a Custom node with the code and inputs listed in Unreal/UtilityLens.ush; make each number a Scalar Parameter of the same name. Output to Emissive.
3. Copy the two component files into your game module, replace YOURGAME_API, add the component to a camera actor and assign the material.

## Presets (lambda / barrel / chroma / vignette / miniature)
- Gameplay: 0.6 / 0 / 0 / 0 / 0
- Cinematic: 0.4 / 0.03 / 0.002 / 0.25 / 0
- Ultrawide: 0.25 / 0 / 0 / 0 / 0
- Diorama: 1 / 0 / 0 / 0.15 / 0.012

Notes: the warp is radial, so straight lines off-centre bend as lambda drops. Negative barrel or nonzero chroma can clamp at the edges. HUD drawn by UMG is not warped, and screen-to-world picking needs the same mapping applied.
