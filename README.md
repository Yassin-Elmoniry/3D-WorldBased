# 3D-WorldBased

DMET 502 Computer Graphics, Project 2 (3D World Navigation). OpenGL 3.3, GLFW, glad, glm, Assimp, stb_image.

## Build and run

1. Open `3DWorldBased.slnx` in Visual Studio.
2. Choose **Debug** and **x64**.
3. Build and run (F5). The working directory must be the `3DWorldBased` folder (the default when running from Visual Studio), because the models load from `../Models/...`.

Keys: `1` = Room 1 (living room), `2` = Room 2 (arcade), `Esc` = quit.

## Models

The models are in `Models/` and come with the clone. Only the files the code uses are in git (each model file plus its colour texture), listed in `models_used.txt`. The downloaded `.zip` files and unused texture maps stay out of git (see `.gitignore`).

To add a new model to git: `git add -f <path>` (the `-f` is needed because `Models/` is in `.gitignore`), and add the path to `models_used.txt`.

Credits for every model (CC BY 4.0, Sketchfab) are at the top of `3DWorldBased/main.cpp`.
