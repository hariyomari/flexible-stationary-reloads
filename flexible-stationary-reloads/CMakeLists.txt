include($ENV{HELLFORGE}/app/sdk/cmake/HellForgeMod.cmake)
hellforge_add_mod(flexible-stationary-reloads
        "src/fsr_main.cpp"
        "src/fsr_patches.cpp"
        "src/fsr_diagnostics.cpp"
        "src/fsr_config.cpp")
