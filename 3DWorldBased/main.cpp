// CREDITS (CC BY 4.0, Sketchfab):
//   Vintage retro TV            - Super Foundry
//   Floor Lamp                  - bilgehan.korkmaz
//   Victorian Coffee Table      - Jamie McFarlane
//   Mid Century Modern Sofa     - Tom Seddon
//   Old leather armchair        - VoGAn
//   Vintage retro radio         - Pavlo_Holubov
//   Optimized Potted Plants     - Nicholas-3D
//   Wooden Bookcases with Books - Matthew Collings
//   Isometric base for my detective room scene - Heart4Modelling
//   Captains Quarters - Empty Room - Sofi_EX
//   Arcade machine              - ion_omat
//   Claw Machine LOWPOLY RIGGED - evan4129
//   Pinball Machine             - Owen Morris
//   psx vending machine         - Brainsick Games
//   Pool Table                  - Badboy17Aiden
//   Bean Bag                    - hitomilras
//   Sony Boombox Photoscan      - evan4129
//   Low Poly Horror Character   - mikhailgolubkov09 (Sketchfab Standard)   [Yassin: player model]

#define NOMINMAX                       // stops windows.h breaking glm's min/max
#include <windows.h>                   // [Wahba] sounds (PlaySound)
#include <mmsystem.h>
#pragma comment(lib, "winmm.lib")
#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <iostream>

#define STB_IMAGE_IMPLEMENTATION   // only in one file
#include "shader.h"
#include "model.h"


#include "Interact.h"


bool      horrorOn = false;
// [Yassin] DUPLICATE of mine -> use playerWa2ef instead
// glm::vec3 playerPos(0.0f, -0.5f, -1.0f);
// [Yassin] DUPLICATE of mine -> use odamWara instead
// glm::vec3 playerForward(0.0f, 0.0f, -1.0f);


// =====================================================================
//  [Yassin] B1: Player data
//  Fitted to the team's world: floor is at y = -0.5, walls at x/z = -3 / +3.
//  playerWa2ef replaces Yahya's playerPos
// =====================================================================
glm::vec3 playerWa2ef      = glm::vec3(0.0f, -0.5f, 2.6f); // feet: on the floor (y=-0.5), behind the sofa
float     elBodyDirection  = -90.0f;  // yaw: -90 = facing into the room (-z), toward the TV
float     elEyesVertically = 0.0f;    // pitch: 0 = looking straight ahead
float     sor3etElWalking  = 2.5f;    // units (metres) per second
float     sor3etElLafa     = 90.0f;   // degrees per second
float     toolEl3en        = 1.6f;    // eye height above the feet -> eyes at y = 1.1

// ===== [Yassin] B2: Timing =====
// elDistance replaces Yahya's frame, a5erFrameTime replaces his lastTime
float elDistance    = 0.0f;   // seconds since the last frame (dt)
float a5erFrameTime = 0.0f;   // clock time of the previous frame

// ===== [Yassin] B3: Directions =====
// odamWara replaces Yahya's playerForward
glm::vec3 worldUp     = glm::vec3(0.0f, 1.0f, 0.0f);
glm::vec3 odamWara    = glm::vec3(0.0f, 0.0f, -1.0f); // front (W) / back (S)
glm::vec3 yemenShemal = glm::vec3(1.0f, 0.0f,  0.0f); // right (D) / left (A)

// ===== [Yassin] C: Room boundaries (Wahba: walls at x = -3/+3, z = -3/+3) =====
float leftWall  = -3.0f;   // smallest x
float rightWall =  3.0f;   // biggest x
float frontWall = -3.0f;   // smallest z (forward is -z)
float backWall  =  3.0f;   // biggest z
float howClose  =  0.3f;   // how close the player's center can get to a wall

// ===== [Yassin] D: Third person =====
bool  thirdPerson = false;  // false = first person (start), true = third person
bool  key4WasDown = false;  // was key 4 held last frame?
bool  tabWasDown  = false;  // [Yassin] was Tab held last frame? (room switch, once per press)
float cameraBack  = 2.0f;   // how far behind the player (room is only 6 m, so not 3)
float cameraUp    = 2.0f;   // how high above the feet
float lookHeight  = 1.4f;   // look at the upper body, not the feet

// ===== [Yassin] E: View buttons (Top / Front / Side) =====
// 0 = normal (the player's own camera: first or third person), 1 = Top, 2 = Front, 3 = Side
int   viewMode   = 0;
float viewFar    = 10.0f;   // how far the Top/Front/Side camera sits from the room's center
float viewHigh   = 3.0f;    // Front/Side camera height, so the floor is visible too
float viewNear   = 6.8f;    // near plane for Front/Side: hides the wall between the camera and the room
float topNear    = 7.6f;    // near plane for Top: hides the arcade room's ceiling (tune if it still shows)
float room2Far   = 7.0f;    // [Wahba] room 2 Front/Side: closer camera
float room2High  = 1.5f;    // below room 2's ceiling (y = 2.67)
float room2Near  = 4.7f;    // near plane cuts the wall in front of the camera

// ===== [Yassin] G: Horror (H toggles Yahya's horrorOn) =====
bool  hWasDown     = false;  // was H held last frame?
float shakeAmount  = 0.04f;  // how far the camera jitters (metres)
float shakeTilt    = 0.06f;  // how far the look point wobbles, so the view tilts creepily

// ===== [Wahba] Lights =====
float lightIntensity = 1.0f;   // L: 1.0 -> 0.5 -> 0.1 -> 1.0
bool  wasLDown       = false;  // so one press = one step (mesh kol frame)


// vertex shader: marra lekol rokn. by7seb makan el rokn 3al shasha (projection * view * model).
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;

out vec2 TexCoords;
out vec3 FragPos;   // world position, for the lights
out vec3 Normal;    // world normal, for the lights

uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    TexCoords = aTexCoords;
    FragPos = vec3(model * vec4(aPos, 1.0));
    Normal = mat3(transpose(inverse(model))) * aNormal;   // rotate the normal with the object (Lab 5)
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
)";

// fragment shader: marra lekol pixel. byeb2ra el loon men el sora.
const char* fragmentShaderSource = R"(
#version 330 core
in vec2 TexCoords;
in vec3 FragPos;
in vec3 Normal;
out vec4 FragColor;

uniform sampler2D texture1;
uniform vec3 tintColor;     // Yahya: el loon ely el object beyet7awel leeh
uniform float tintAmount;   // Yahya: 0 = loono el 3ady, 1 = tintColor kolo

uniform vec3 dirLightDir;       // 1) directional (moon)
uniform vec3 dirLightColor;
uniform vec3 pointPos;          // 2) point (lamp)
uniform vec3 pointColor;
uniform vec3 spotPos;           // 3) spot (above the sofa / pool table)
uniform vec3 spotDir;
uniform vec3 spotColor;
uniform float spotCutoff;       // cos(20 deg): full light inside
uniform float spotOuterCutoff;  // cos(28 deg): soft edge
uniform float lightIntensity;   // L key + horror flicker

void main()
{
    vec4 color = texture(texture1, TexCoords);
    if (color.a < 0.5)   // el 7etat el shafafa fel sora (zay ben wara2 el zar3) matetresemsh
        discard;

    vec3 norm = normalize(Normal);

    // 1) directional: same direction everywhere
    vec3 toMoon = normalize(-dirLightDir);
    vec3 dirLight = dirLightColor * max(dot(norm, toMoon), 0.0);

    // 2) point: weaker the farther away (attenuation)
    vec3 toLamp = normalize(pointPos - FragPos);
    float d = length(pointPos - FragPos);
    float attenuation = 1.0 / (1.0 + 0.09 * d + 0.032 * d * d);
    vec3 pointLight = pointColor * max(dot(norm, toLamp), 0.0) * attenuation;

    // 3) spot: only inside a cone, soft edge
    vec3 toSpot = normalize(spotPos - FragPos);
    float theta = dot(toSpot, normalize(-spotDir));
    float edge = clamp((theta - spotOuterCutoff) / (spotCutoff - spotOuterCutoff), 0.0, 1.0);   // 1 inside, 0 outside
    vec3 spotLight = spotColor * max(dot(norm, toSpot), 0.0) * edge;

    vec3 light = 0.25 + lightIntensity * (dirLight + pointLight + spotLight);   // 0.25 = ambient
    vec3 base = mix(color.rgb, tintColor, tintAmount);                   // Yahya's colour animation
    FragColor = vec4(clamp(base * light, 0.0, 1.0), color.a);
}
)";

// ===== [Wahba] 4 view buttons: small 2D shader, one coloured square each =====
const char* buttonVertexSource = R"(
#version 330 core
layout (location = 0) in vec2 aPos;   // corner in screen coords (-1..1)
uniform vec2 offset;                  // where the button goes
void main()
{
    gl_Position = vec4(aPos + offset, 0.0, 1.0);   // no model/view/projection: 2D on the screen
}
)";

const char* buttonFragmentSource = R"(
#version 330 core
out vec4 FragColor;
uniform vec3 buttonColor;
void main()
{
    FragColor = vec4(buttonColor, 1.0);
}
)";

// main: y3mel el window, y7ammel el shader wel models marra wa7da, w el loop yersem kol frame.
int main()
{
    if (!glfwInit()) {
        std::cout << "Failed to init GLFW\n";
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "3D World  |  Buttons: 1 Top (red)  2 Front (green)  3 Side (blue)  4 Perspective (yellow)", NULL, NULL);   // [Wahba] button names in the title
    if (window == NULL) {
        std::cout << "Failed to create window\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);

    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress)) {
        std::cout << "Failed to init GLAD\n";
        return -1;
    }

    glViewport(0, 0, 1280, 720);
    glEnable(GL_DEPTH_TEST);   // near hides far

    Shader shader(vertexShaderSource, fragmentShaderSource);
    shader.use();
    shader.setInt("texture1", 0);

    
    GLint program = 0;
    glGetIntegerv(GL_CURRENT_PROGRAM, &program);
    GLint tintColorLoc = glGetUniformLocation(program, "tintColor");
    GLint tintAmountLoc = glGetUniformLocation(program, "tintAmount");

    // ===== [Wahba] buttons: one square (2 triangles), drawn 4 times =====
    Shader buttonShader(buttonVertexSource, buttonFragmentSource);
    float buttonCorners[] = {                                         // 0.16 wide, 0.1 tall
        0.0f, 0.0f,   0.16f, 0.0f,   0.16f, 0.1f,
        0.0f, 0.0f,   0.16f, 0.1f,   0.0f,  0.1f
    };
    unsigned int buttonVAO, buttonVBO;
    glGenVertexArrays(1, &buttonVAO);
    glGenBuffers(1, &buttonVBO);
    glBindVertexArray(buttonVAO);
    glBindBuffer(GL_ARRAY_BUFFER, buttonVBO);
    glBufferData(GL_ARRAY_BUFFER, sizeof(buttonCorners), buttonCorners, GL_STATIC_DRAW);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), (void*)0);         // x, y per corner
    glEnableVertexAttribArray(0);
    glBindVertexArray(0);
    glm::vec3 buttonColors[4] = {                                     // red Top, green Front, blue Side, yellow Perspective
        glm::vec3(1.0f, 0.2f, 0.2f),
        glm::vec3(0.2f, 1.0f, 0.2f),
        glm::vec3(0.2f, 0.4f, 1.0f),
        glm::vec3(1.0f, 0.9f, 0.2f)
    };

    // [Yassin] DUPLICATE of mine -> use a5erFrameTime instead
    // float lastTime = (float)glfwGetTime();   // lel frame
    bool  eWasDown = false;                  // 3ashan E tetdas marra wa7da bas
    a5erFrameTime  = (float)glfwGetTime();   // [Yassin] start the clock after setup, so the first dt isn't the loading time
    

    // load once, before the loop. kol object = satr wa7ed: Model esmo("model file", "sora el alwan");
    // law fe "true" fel a5er = el file feeh 7etat lazem tet7at fe makanha (shoof model.h).

    // ODA 1 (living room)
    Model room1("../Models/room1/source/isometric bases.obj",
        "../Models/room1/textures/lambert1_Base_Color.png");
    Model tv("../Models/retro_tv/source/TV_2/TV_2.FBX",
        "../Models/retro_tv/textures/SM_tv_01_-_Default_BaseColor.png");
    Model lamp("../Models/floor_lamp/scene.gltf",
        "../Models/floor_lamp/textures/DefaultMaterial_baseColor.jpeg");
    Model table("../Models/coffee_table/scene.gltf",
        "../Models/coffee_table/textures/initialShadingGroup_baseColor.jpeg");
    Model sofa("../Models/sofa/source/model.obj",
        "../Models/sofa/textures/Sofa(1)_Couch01_BaseColor.tga.png");
    Model armchair("../Models/armchair/source/old_leather_armchair.obj",
        "../Models/armchair/textures/old_leather_armchair_diff.png");
    Model radio("../Models/radio/source/RADIO SCETC FAB.obj",
        "../Models/radio/textures/RADIO_SCETC_FAB_albedo.tga.png");
    Model plants("../Models/plants/source/Plants_kit.fbx",
        "../Models/plants/textures/Low_Poly_Plant_PottedPlants_BaseColor.png");
    Model bookcase("../Models/bookcase/source/Victorian Bookcase Tall and Small.fbx",
        "../Models/bookcase/textures/Victorian_Bookcase_Tall_BaseColor_sRGB.png", true);

    // ODA 2 (arcade)
    Model room2("../Models/room2/source/Test.fbx",
        "../Models/room2/textures/room_-_base.png", true);
    Model arcade1("../Models/arcade1/source/Low poly block.fbx",
        "../Models/arcade1/textures/Box001_low_diffuse.png", true);
    Model claw("../Models/claw/source/DAClaw.fbx",
        "../Models/claw/textures/DaClawBAKED_Bake1_PBR StoA_Diffuse.png", true);
    Model pinball("../Models/pinball/source/SpeakAndSpell2.fbx",
        "../Models/pinball/textures/PinballSubstance_DefaultMaterial_BaseColor.png", true);
    Model vending("../Models/vending/source/cocacola vending machine.fbx",
        "../Models/vending/textures/psx_texture_processed(16)(1).png", true);
    Model pooltable("../Models/pooltable/source/POOL TABLE.obj",
        "../Models/pooltable/textures/pool table low_POOL TABLE_BaseColor.png");
    Model beanbag("../Models/beanbag/source/BeanBag.fbx",
        "../Models/beanbag/textures/Render_basecolor.png");
    Model boombox("../Models/boombox/source/BoomboxMED.fbx",
        "../Models/boombox/textures/BoomboxMED_boombox_PBR_StoA_Diffuse.png");

    // [Yassin] PLAYER MODEL (same in both rooms, not repeated anywhere else)
    // file facts: feet at y = 0, head at y = 2.53, it faces +x
    Model playerModel("../Models/player/scene.gltf",
        "../Models/player/textures/base_baseColor.png");

    int room = 1;   // anhy oda bntersemha: 1 = living room, 2 = arcade

    // [Wahba] sound 5: background hum on repeat (missing file = silent)
    mciSendStringA("open \"../Sounds/background.wav\" type mpegvideo alias bg", NULL, 0, NULL);
    mciSendStringA("play bg repeat", NULL, 0, NULL);

    while (!glfwWindowShouldClose(window))
    {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

       
        // [Yassin] KEY CLASH: keys 1/2/3 are needed for the Top/Front/Side view buttons (spec: "View Buttons").
        // Room switch moved to Tab (spec: "switching between scenes is done using a keypress ... at any time").
        // if (!IsInteracting()) {
        //     if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) room = 1;
        //     if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) room = 2;
        // }
        bool tabDown = (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS);
        if (tabDown && !tabWasDown && !IsInteracting())   // once per press, never during an interaction
        {
            if (room == 1) room = 2;
            else           room = 1;
            PlaySoundA("../Sounds/hee.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);   // [Wahba] sound 3: hee-hee on room switch
        }
        tabWasDown = tabDown;

        // =============================================================
        //  [Yassin] PLAYER: dt, keys, movement, walls (before the camera)
        // =============================================================

        // ===== B2: dt (capped at 0.1 s, same as Yahya's frame) =====
        float now     = (float)glfwGetTime();
        elDistance    = now - a5erFrameTime;
        a5erFrameTime = now;
        if (elDistance > 0.1f)
            elDistance = 0.1f;

        // ===== E: keys 1/2/3 pick a view (holding them is harmless: it just sets the same value) =====
        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) viewMode = 1;   // Top
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS) viewMode = 2;   // Front
        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) viewMode = 3;   // Side

        // ===== D3 + E: key 4 (once per press) =====
        // in a Top/Front/Side view -> back to normal navigation
        // in normal navigation     -> toggle first/third person
        bool key4Down = (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS);
        if (key4Down && !key4WasDown)
        {
            if (viewMode != 0) viewMode = 0;
            else               thirdPerson = !thirdPerson;
        }
        key4WasDown = key4Down;

        // ===== G: H toggles horror (once per press), in any room, any view, any time =====
        bool hDown = (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS);
        if (hDown && !hWasDown)
        {
            horrorOn = !horrorOn;   // Yahya's objects already wobble on their own when this is true
            if (horrorOn) PlaySoundA("../Sounds/horror_on.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);   // [Wahba] sound 2: horror on
        }
        hWasDown = hDown;

        // ===== [Wahba] L key: dims the lights one step per press =====
        bool lDown = (glfwGetKey(window, GLFW_KEY_L) == GLFW_PRESS);
        if (lDown && !wasLDown)
        {
            if (lightIntensity == 1.0f)      lightIntensity = 0.5f;
            else if (lightIntensity == 0.5f) lightIntensity = 0.1f;
            else                             lightIntensity = 1.0f;
            PlaySoundA("../Sounds/click.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);   // sound 1: click
        }
        wasLDown = lDown;

        // while Yahya's interaction owns the camera, the player stands still
        if (!IsInteracting())
        {
            // ===== B5: arrows (turn body / move eyes) =====
            float elLafa = sor3etElLafa * elDistance;

            if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
                elBodyDirection += elLafa;
            if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
                elBodyDirection -= elLafa;
            if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
                elEyesVertically += elLafa;
            if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
                elEyesVertically -= elLafa;

            if (elEyesVertically >  89.0f) elEyesVertically =  89.0f;
            if (elEyesVertically < -89.0f) elEyesVertically = -89.0f;

            // ===== B3: directions from the body direction =====
            odamWara.x  = cos(glm::radians(elBodyDirection));
            odamWara.y  = 0.0f;
            odamWara.z  = sin(glm::radians(elBodyDirection));
            odamWara    = glm::normalize(odamWara);
            yemenShemal = glm::normalize(glm::cross(odamWara, worldUp));

            // ===== B4: WASD =====
            float el5atwa = sor3etElWalking * elDistance;

            if (glfwGetKey(window, GLFW_KEY_W) == GLFW_PRESS)
                playerWa2ef += odamWara * el5atwa;
            if (glfwGetKey(window, GLFW_KEY_S) == GLFW_PRESS)
                playerWa2ef -= odamWara * el5atwa;
            if (glfwGetKey(window, GLFW_KEY_D) == GLFW_PRESS)
                playerWa2ef += yemenShemal * el5atwa;
            if (glfwGetKey(window, GLFW_KEY_A) == GLFW_PRESS)
                playerWa2ef -= yemenShemal * el5atwa;
        }

        // ===== C: keep the player inside the room (AFTER moving, BEFORE the camera) =====
        if (playerWa2ef.x < leftWall  + howClose) playerWa2ef.x = leftWall  + howClose;
        if (playerWa2ef.x > rightWall - howClose) playerWa2ef.x = rightWall - howClose;
        if (playerWa2ef.z < frontWall + howClose) playerWa2ef.z = frontWall + howClose;
        if (playerWa2ef.z > backWall  - howClose) playerWa2ef.z = backWall  - howClose;

        glClearColor(0.05f, 0.05f, 0.12f, 1.0f);
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // projection = el 3adasa (ad eh bteshoof). view = el camera wa2fa fein w btbos 3ala eh.
        glm::mat4 projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, 0.1f, 100.0f);

        
        
       
        glm::vec3 camPos(0.0f, 3.5f, 6.5f);
        glm::vec3 camTarget(0.0f, -0.5f, 0.0f);
        // oda 2 leeha sa2f, fa el camera gowa el oda fel rokn el shmal odam.
        if (room == 2) {
            camPos = glm::vec3(-2.6f, 2.3f, 2.6f);
            camTarget = glm::vec3(0.6f, -0.5f, -0.8f);
        }

        // =============================================================
        //  [Yassin] B6 + D: the player's camera replaces the fixed one above.
        //  It fills camPos/camTarget, so Yahya's camera fly-in/fly-back still works.
        // =============================================================
        if (!thirdPerson)
        {
            // first person: from the eyes, looking where the eyes look
            glm::vec3 makanEl3en = playerWa2ef + glm::vec3(0.0f, toolEl3en, 0.0f);

            glm::vec3 ettegahEl3en;
            ettegahEl3en.x = cos(glm::radians(elBodyDirection)) * cos(glm::radians(elEyesVertically));
            ettegahEl3en.y = sin(glm::radians(elEyesVertically));
            ettegahEl3en.z = sin(glm::radians(elBodyDirection)) * cos(glm::radians(elEyesVertically));
            ettegahEl3en   = glm::normalize(ettegahEl3en);

            camPos    = makanEl3en;
            camTarget = makanEl3en + ettegahEl3en;
        }
        else
        {
            // third person: behind + above the player, looking at the upper body
            camPos    = playerWa2ef - odamWara * cameraBack + worldUp * cameraUp;
            camTarget = playerWa2ef + glm::vec3(0.0f, lookHeight, 0.0f);
        }

        // =============================================================
        //  [Yassin] E: Top / Front / Side. Fixed cameras around the room's center (0, -0.5, 0).
        //  WASD + arrows keep moving the player, because they never touch the camera.
        //  The near plane is pushed forward so the wall/ceiling nearest the camera is cut away
        //  and the whole room is visible.
        // =============================================================
        glm::vec3 roomCenter = glm::vec3(0.0f, -0.5f, 0.0f);
        if (viewMode == 1)   // TOP: straight down (0.5 off in z so lookAt's "up" isn't parallel to the view)
        {
            camPos     = glm::vec3(0.0f, viewFar, 0.5f);
            camTarget  = roomCenter;
            projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, topNear, 100.0f);
        }
        if (viewMode == 2)   // FRONT: from the +z side, looking into the room
        {
            camPos     = glm::vec3(0.0f, viewHigh, viewFar);
            camTarget  = roomCenter;
            projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, viewNear, 100.0f);
        }
        if (viewMode == 3)   // SIDE: from the +x side, looking across the room
        {
            camPos     = glm::vec3(viewFar, viewHigh, 0.0f);
            camTarget  = roomCenter;
            projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, viewNear, 100.0f);
        }
        // [Wahba] room 2 has a ceiling + 4 walls: put the Front/Side camera inside and cut the near wall
        if (room == 2 && viewMode == 2) camPos = glm::vec3(0.0f, room2High, room2Far);
        if (room == 2 && viewMode == 3) camPos = glm::vec3(room2Far, room2High, 0.0f);
        if (room == 2 && (viewMode == 2 || viewMode == 3))
            projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, room2Near, 100.0f);

        // [Yassin] DUPLICATE of my dt (elDistance, computed at the top of the loop, also capped at 0.1)
        // // frame = el w2t men a5er frame
        // float now = (float)glfwGetTime();
        // float frame = now - lastTime;
        // lastTime = now;
        // if (frame > 0.1f)
        //     frame = 0.1f;


        bool eDown = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS;
        if (eDown && !eWasDown && !IsInteracting())
        {
            TryInteract(room, playerWa2ef, odamWara, camPos, camTarget);   // [Yassin] was: playerPos, playerForward
            if (IsInteracting()) PlaySoundA("../Sounds/hee.wav", NULL, SND_FILENAME | SND_ASYNC | SND_NODEFAULT);   // [Wahba] sound 4: hee-hee when an interaction starts
        }
        eWasDown = eDown;

        // animation + el camera bet-fly
        UpdateInteractions(elDistance, horrorOn, camPos, camTarget);         // [Yassin] was: frame

        // fe el interaction, el camera bta3ty
        if (IsInteracting()) {
            camPos = interactCamPos;
            camTarget = interactCamTarget;
        }
        // ===== [Yassin] G: horror camera shake =====
        // added LAST, after every camera choice (player, views, Yahya's interaction), so it shakes all of them.
        // it only moves the CAMERA, never playerWa2ef, so walking and walls are not affected.
        // different sin speeds per axis = an uneven, nervous jitter instead of a smooth swing.
        if (horrorOn)
        {
            float t = (float)glfwGetTime();
            glm::vec3 jitter = glm::vec3(sin(t * 23.0f), sin(t * 31.0f), sin(t * 17.0f)) * shakeAmount;
            glm::vec3 wobble = glm::vec3(sin(t * 1.3f),  0.0f,           cos(t * 0.9f))  * shakeTilt;
            camPos    = camPos + jitter;
            camTarget = camTarget + jitter + wobble;
        }

        glm::mat4 view = glm::lookAt(camPos, camTarget, glm::vec3(0.0f, 1.0f, 0.0f));
       

        shader.use();
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);
        glUniform1f(tintAmountLoc, 0.0f);  

        // ===== [Wahba] lights (positions are set per room below) =====
        float lightNow = lightIntensity;
        glm::vec3 lampColor = glm::vec3(1.6f, 1.0f, 0.3f);       // warm yellow lamp
        if (horrorOn)                                            // horror: el nour yerta3esh (flicker), lamp turns red
        {
            float t = (float)glfwGetTime();
            lightNow = lightIntensity * (0.5f + 0.5f * sin(t * 25.0f) * sin(t * 7.0f)); // 0..1, two sines = uneven flicker
            lampColor = glm::vec3(1.6f, 0.1f, 0.05f);
        }
        shader.setFloat("lightIntensity", lightNow);
        shader.setVec3("dirLightDir",   glm::vec3(0.3f, -1.0f, -0.5f));             // moon: down and forward
        shader.setVec3("dirLightColor", glm::vec3(0.25f, 0.35f, 0.9f));             // cold blue moon
        shader.setVec3("pointColor",    lampColor);
        shader.setVec3("spotColor",     glm::vec3(1.0f, 1.0f, 1.0f));
        shader.setFloat("spotCutoff",      glm::cos(glm::radians(20.0f)));
        shader.setFloat("spotOuterCutoff", glm::cos(glm::radians(28.0f)));

        // kol object leeh block: translate, rotate , scale , setMat4, Draw.
        // el ard 3and y = -0.5. el 7eetan 3and x = -3 / +3 w z = -3 / +3.

        // ===== ODA 1: LIVING ROOM =====
        if (room == 1)
        {
            shader.setVec3("pointPos", glm::vec3(2.4f, 1.4f, 1.9f));   // point: on the floor lamp
            shader.setVec3("spotPos",  glm::vec3(0.0f, 2.5f, 1.8f));   // spot: above the sofa
            shader.setVec3("spotDir",  glm::vec3(0.0f, -1.0f, 0.0f));

            // ROOM 1: el ard wel 7eetan (wara w shmal)
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(0.0f, -0.4845f, 0.0f));                 // y: sat7 el ard yeb2a -0.5
            model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));  // el 7eetan wara w shmal, el na7ya el maftoo7a lel camera
            model = glm::scale(model, glm::vec3(0.2546f, 0.1188f, 0.2546f));                // ard 6 x 6 metr, 7eetan 2.8 metr
            shader.setMat4("model", model);
            room1.Draw();

            // TV: 3and el 7eta el wara
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(0.0f, -0.475f, -2.4f));                 // x = yemeen/shmal, z = odam/wara
            model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)); // el file Z-up -> -90 7awaleen x 3ashan yo2af
            model = glm::scale(model, glm::vec3(0.03f));                                    // ~1 metr 3ard. kabbar el rakam = yekbar
            
            shader.setMat4("model", AddInteraction(0, model));                              // 0 = TV
            glUniform3fv(tintColorLoc, 1, &objects[0].tintColor[0]);
            glUniform1f(tintAmountLoc, objects[0].curTint);
            tv.Draw();
            glUniform1f(tintAmountLoc, 0.0f);
            

            // LAMP: el rokn el yemeen odam
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(2.4f, 0.3f, 1.9f));
            model = glm::scale(model, glm::vec3(0.8f));                                     // 1.6 metr tool
            shader.setMat4("model", model);
            lamp.Draw();

            // COFFEE TABLE: fel nos
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(0.0f, -0.275f, 0.3f));
            model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));  // el gamb el taweel yemeen-shmal
            model = glm::scale(model, glm::vec3(0.5f));
            shader.setMat4("model", model);
            table.Draw();

            // SOFA: odam, btbos lel TV
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(0.0f, -0.485f, 1.8f));
            model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // 180 = wesh-ha lel TV
            model = glm::scale(model, glm::vec3(0.021f));                                   // ~2 metr 3ard
            shader.setMat4("model", model);
            sofa.Draw();

            // ARMCHAIR: shmal, bey-bos 3al tarabeeza
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(-2.0f, -0.5f, 0.2f));
            model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));  // 90 = yebos yemeen (+x)
            model = glm::scale(model, glm::vec3(0.01f));                                    // file b el cm -> metr
            shader.setMat4("model", AddInteraction(1, model));                             
            armchair.Draw();

            // RADIO: foo2 el coffee table
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(0.2f, -0.051f, 0.3f));                  // y = sat7 el tarabeeza
            model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // -90 = yebos lel kanaba
            model = glm::scale(model, glm::vec3(0.14f));
            shader.setMat4("model", AddInteraction(2, model));                             
            radio.Draw();

            // PLANT: el rokn el yemeen wara
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(2.5f, -0.5f, -2.4f));
            model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f)); // Z-up zay el TV
            model = glm::scale(model, glm::vec3(0.52f));                                    // 0.9 metr tool
            shader.setMat4("model", AddInteraction(3, model));                             
            plants.meshes[9].Draw();   // el file feeh 15 zar3a, nersem wa7da bas

            // BOOKCASE: dahrha fel 7eta el shmal
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(-2.8f, -0.5f, -1.4f));
            model = glm::rotate(model, glm::radians(90.0f), glm::vec3(0.0f, 1.0f, 0.0f));  // 90 = el kotob lel oda
            model = glm::scale(model, glm::vec3(0.01f));                                    // file b el cm -> 1.8 metr
            shader.setMat4("model", model);
            bookcase.Draw();
        }

        // ===== ODA 2: ARCADE ROOM =====
        if (room == 2)
        {
            shader.setVec3("pointPos", glm::vec3(-2.3f, 1.6f, -1.6f)); // point: by the arcade machine
            shader.setVec3("spotPos",  glm::vec3(-0.1f, 2.0f, 0.1f));  // spot: above the pool table
            shader.setVec3("spotDir",  glm::vec3(0.0f, -1.0f, 0.0f));

            // ROOM 2: el ard wel 7eetan wel sa2f
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(0.0f, 1.068f, -1.776f));                // y: sat7 el ard yeb2a -0.5. z: el ard el kebeer fel nos
            model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // el shababeek wel mastaba wara
            model = glm::scale(model, glm::vec3(0.032f));                                   // el ard ~6 x 6 metr
            shader.setMat4("model", model);
            room2.Draw();

            // ARCADE: wara shmal
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(-2.3f, -0.5f, -2.2f));
            model = glm::scale(model, glm::vec3(0.0144f));                                  // 1.8 metr tool
            shader.setMat4("model", AddInteraction(4, model));                             
            arcade1.Draw();

            // CLAW MACHINE: wara yemeen
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(0.97f, -0.48f, -2.97f));                // el file mesh fel nos, fa el arqam di bet7otaha 3and (1.4, -2.2)
            model = glm::scale(model, glm::vec3(0.008f));                                   // 1.9 metr tool
            
            shader.setMat4("model", AddInteraction(5, model));                              // 5 = claw machine
            glUniform3fv(tintColorLoc, 1, &objects[5].tintColor[0]);
            glUniform1f(tintAmountLoc, objects[5].curTint);
            claw.Draw();
            glUniform1f(tintAmountLoc, 0.0f);
            

            // PINBALL: el rokn el yemeen wara
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(2.4f, -0.464f, -1.77f));
            model = glm::scale(model, glm::vec3(0.042f));                                   // 1.5 metr tool
            shader.setMat4("model", model);
            pinball.Draw();

            // VENDING MACHINE: dahrha fel 7eta el yemeen
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(3.16f, -0.596f, 0.6f));                 // el file mesh fel nos, fa el arqam di bet7otaha 3and (2.68, 0.6)
            model = glm::rotate(model, glm::radians(180.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // 180 = el wesh lel oda
            model = glm::scale(model, glm::vec3(0.234f));                                   // 1.8 metr tool
            shader.setMat4("model", AddInteraction(6, model));                              
            vending.Draw();

            // POOL TABLE: fel nos
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(-0.106f, -0.517f, 0.104f));
            model = glm::scale(model, glm::vec3(0.85f));                                    // file b el metr, sat7ha 0.87
            shader.setMat4("model", model);
            pooltable.Draw();

            // BEAN BAG: odam yemeen
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(1.9f, -0.495f, 1.8f));
            model = glm::rotate(model, glm::radians(-45.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // metwagha lel oda
            model = glm::scale(model, glm::vec3(0.0068f));                                  // 0.7 metr tool
            shader.setMat4("model", AddInteraction(7, model));                              
            beanbag.meshes[0].Draw();   // el file feeh 2 bean bags, nersem wa7da bas (mamnoo3 tekrar)

            // BOOMBOX: 3al ard gamb el bean bag
            model = glm::mat4(1.0f);
            model = glm::translate(model, glm::vec3(1.0f, -0.373f, 1.5f));
            model = glm::rotate(model, glm::radians(-90.0f), glm::vec3(0.0f, 1.0f, 0.0f)); // el sama3aat lel oda
            model = glm::scale(model, glm::vec3(0.49f));                                    // 0.58 metr tool
            shader.setMat4("model", model);
            boombox.Draw();
        }

        // ===== [Yassin] PLAYER MODEL: stands at the feet, turns with the body =====
        // drawn only when the camera is OUTSIDE the body (in first person the camera is inside the head)
        if (thirdPerson || viewMode != 0)   // third person, or any Top/Front/Side view
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, playerWa2ef);                                            // stand where the player's feet are
            model = glm::rotate(model, glm::radians(-elBodyDirection), glm::vec3(0.0f, 1.0f, 0.0f)); // file faces +x (yaw 0), so turn by -yaw
            model = glm::scale(model, glm::vec3(0.67f));                                           // 2.53 tall in the file -> ~1.7 m
            shader.setMat4("model", model);
            playerModel.Draw();
        }

        // ===== [Wahba] draw the 4 buttons: active one bright, others dim =====
        int activeButton = viewMode;
        if (viewMode == 0) activeButton = 4;               // normal navigation = Perspective button
        glDisable(GL_DEPTH_TEST);                          // draw on top of everything
        buttonShader.use();
        glBindVertexArray(buttonVAO);
        for (int b = 0; b < 4; b++)
        {
            glm::vec3 c = buttonColors[b] * 0.3f;          // 3'ame2 (dim)
            if (b + 1 == activeButton) c = buttonColors[b];   // fate7 (bright)
            glUniform2f(glGetUniformLocation(buttonShader.ID, "offset"), -0.38f + b * 0.2f, -0.95f);   // side by side, bottom centre
            glUniform3fv(glGetUniformLocation(buttonShader.ID, "buttonColor"), 1, &c[0]);
            glDrawArrays(GL_TRIANGLES, 0, 6);
        }
        glBindVertexArray(0);
        glEnable(GL_DEPTH_TEST);

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    mciSendStringA("close bg", NULL, 0, NULL);
    glfwTerminate();
    return 0;
}