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

// Yassin's Starting point

// Player data
glm::vec3 playerWa2ef      = glm::vec3(0.0f, -0.5f, 2.6f); 
float     elBodyDirection  = -90.0f;  
float     elEyesVertically = 0.0f;    
float     sor3etElWalking  = 2.5f;    
float     sor3etElLafa     = 90.0f;   
float     toolEl3en        = 1.6f;    

// Timing
float elDistance    = 0.0f;   
float a5erFrameTime = 0.0f;  

// Directions 
glm::vec3 worldUp     = glm::vec3(0.0f, 1.0f, 0.0f);
glm::vec3 odamWara    = glm::vec3(0.0f, 0.0f, -1.0f); // front (W) / back (S)
glm::vec3 yemenShemal = glm::vec3(1.0f, 0.0f,  0.0f); // right (D) / left (A)

// Room boundaries 
float leftWall  = -3.0f;   
float rightWall =  3.0f;   
float frontWall = -3.0f;   
float backWall  =  3.0f;   
float howClose  =  0.3f;   

// Third person 
bool  thirdPerson = false;  
bool  key4WasDown = false;  
bool  tabWasDown  = false;  
float cameraMenWara  = 2.0f;  
float CameraMenFo2    = 2.0f;   
float CameraHeightlook  = 1.4f;   

// View buttons (Top / Front / Side)
int   anhyModeCamera   = 0;
float bo3dElcamera    = 10.0f;  
float heightElcamera = 3.0f;    
float viewNear   = 6.8f;    // near plane for Front/Side: hides the wall between the camera and the room
float topNear    = 7.6f;    // near plane for Top: hides the arcade room's ceiling (tune if it still shows)

// Horror (H toggles Yahya's horrorOn) =====
bool  keyHWasDown     = false; 
float shakeAmount  = 0.04f; 
float shakeTilt    = 0.06f;  

//Yassin's Ending point abl main

// vertex shader: marra lekol rokn. by7seb makan el rokn 3al shasha (projection * view * model).
const char* vertexShaderSource = R"(
#version 330 core
layout (location = 0) in vec3 aPos;
layout (location = 1) in vec3 aNormal;
layout (location = 2) in vec2 aTexCoords;
out vec2 TexCoords;
uniform mat4 model;
uniform mat4 view;
uniform mat4 projection;

void main()
{
    TexCoords = aTexCoords;
    gl_Position = projection * view * model * vec4(aPos, 1.0);
}
)";

// fragment shader: marra lekol pixel. byeb2ra el loon men el sora.
const char* fragmentShaderSource = R"(
#version 330 core
in vec2 TexCoords;
out vec4 FragColor;

uniform sampler2D texture1;
uniform vec3 tintColor;     // Yahya: el loon ely el object beyet7awel leeh
uniform float tintAmount;   // Yahya: 0 = loono el 3ady, 1 = tintColor kolo

void main()
{
    vec4 color = texture(texture1, TexCoords);
    if (color.a < 0.5)   // el 7etat el shafafa fel sora (zay ben wara2 el zar3) matetresemsh
        discard;
    FragColor = vec4(mix(color.rgb, tintColor, tintAmount), color.a);   // Yahya: el color animation
}
)";


int main()
{
    if (!glfwInit()) {
        std::cout << "Failed to init GLFW\n";
        return -1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "3D World", NULL, NULL);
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

    bool  eWasDown = false;                  // 3ashan E tetdas marra wa7da bas
    
    a5erFrameTime  = (float)glfwGetTime();   
  
    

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
    Model playerModel("../Models/player/scene.gltf",
        "../Models/player/textures/base_baseColor.png");
   

    int room = 1;   // anhy oda bntersemha: 1 = living room, 2 = arcade

    while (!glfwWindowShouldClose(window))
    {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        // 1) Yassin's Starting point fel loop (Room w movements bl walls)
        bool tabDown = false;
        if (glfwGetKey(window, GLFW_KEY_TAB) == GLFW_PRESS)
        {
            tabDown = true;
        } 
        if (tabDown == true && tabWasDown == false && IsInteracting() == false)
        {
            if (room == 1)
            {
                room = 2;   
            }
            else
            {
                room = 1;  
            }
        }
        tabWasDown = tabDown; // le next frame

        //distance handling
        float now     = (float)glfwGetTime();
        elDistance    = now - a5erFrameTime;
        a5erFrameTime = now;
        if (elDistance > 0.1f)
            elDistance = 0.1f;

        if (glfwGetKey(window, GLFW_KEY_1) == GLFW_PRESS) 
            anhyModeCamera = 1;   
        if (glfwGetKey(window, GLFW_KEY_2) == GLFW_PRESS)
            anhyModeCamera = 2;   
        if (glfwGetKey(window, GLFW_KEY_3) == GLFW_PRESS) 
            anhyModeCamera = 3;   

        // key 4 handling
        //       
        bool key4Down = (glfwGetKey(window, GLFW_KEY_4) == GLFW_PRESS);
        if (key4Down && !key4WasDown)
        {
            if (anhyModeCamera != 0) 
                anhyModeCamera = 0;
            else               
                thirdPerson = !thirdPerson;
        }
        key4WasDown = key4Down;

        // H toggles horror 
        bool hDown = (glfwGetKey(window, GLFW_KEY_H) == GLFW_PRESS);
        if (hDown && !keyHWasDown)
            horrorOn = !horrorOn;   
        keyHWasDown = hDown;

        if (!IsInteracting())
        {
         
            float elLafa = sor3etElLafa * elDistance;

            if (glfwGetKey(window, GLFW_KEY_RIGHT) == GLFW_PRESS)
                elBodyDirection += elLafa;
            if (glfwGetKey(window, GLFW_KEY_LEFT) == GLFW_PRESS)
                elBodyDirection -= elLafa;
            if (glfwGetKey(window, GLFW_KEY_UP) == GLFW_PRESS)
                elEyesVertically += elLafa;
            if (glfwGetKey(window, GLFW_KEY_DOWN) == GLFW_PRESS)
                elEyesVertically -= elLafa;

            if (elEyesVertically >  89.0f) 
                elEyesVertically =  89.0f;
            if (elEyesVertically < -89.0f) 
                elEyesVertically = -89.0f;

            //  directions from the body direction 
            odamWara.x  = cos(glm::radians(elBodyDirection));
            odamWara.y  = 0.0f;
            odamWara.z  = sin(glm::radians(elBodyDirection));
            odamWara    = glm::normalize(odamWara);
            yemenShemal = glm::normalize(glm::cross(odamWara, worldUp));

            // WASD 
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

        //  Player yefdal gowa
        if (playerWa2ef.x < leftWall  + howClose) 
            playerWa2ef.x = leftWall  + howClose;
        if (playerWa2ef.x > rightWall - howClose) 
            playerWa2ef.x = rightWall - howClose;
        if (playerWa2ef.z < frontWall + howClose) 
            playerWa2ef.z = frontWall + howClose;
        if (playerWa2ef.z > backWall  - howClose) 
            playerWa2ef.z = backWall  - howClose;
        // 1) Yassin's Ending point fel loop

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

        // 2) Yassin's Starting point fel loop (Cameraat)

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
            camPos = playerWa2ef - odamWara * cameraMenWara + worldUp * CameraMenFo2;
            camTarget = playerWa2ef + glm::vec3(0.0f, CameraHeightlook, 0.0f);
        }

        
        
       
        glm::vec3 roomCenter = glm::vec3(0.0f, -0.5f, 0.0f);
        if (anhyModeCamera == 1)   // TOP: straight down (0.5 off in z so lookAt's "up" isn't parallel to the view)
        {
            camPos     = glm::vec3(0.0f, bo3dElcamera, 0.5f);
            camTarget  = roomCenter;
            projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, topNear, 100.0f);
        }
        if (anhyModeCamera == 2)   // FRONT: from the +z side, looking into the room
        {
            camPos     = glm::vec3(0.0f, heightElcamera, bo3dElcamera);
            camTarget  = roomCenter;
            projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, viewNear, 100.0f);
        }
        if (anhyModeCamera == 3)   // SIDE: from the +x side, looking across the room
        {
            camPos     = glm::vec3(bo3dElcamera, heightElcamera, 0.0f);
            camTarget  = roomCenter;
            projection = glm::perspective(glm::radians(45.0f), 1280.0f / 720.0f, viewNear, 100.0f);
        }

        
       


        bool eDown = glfwGetKey(window, GLFW_KEY_E) == GLFW_PRESS;
        if (eDown && !eWasDown)
            TryInteract(room, playerWa2ef, odamWara, camPos, camTarget);   // [Yassin] was: playerPos, playerForward
        eWasDown = eDown;

        // animation + el camera bet-fly
        UpdateInteractions(elDistance, horrorOn, camPos, camTarget);         // [Yassin] was: frame

        // fe el interaction, el camera bta3ty
        if (IsInteracting()) {
            camPos = interactCamPos;
            camTarget = interactCamTarget;
        }

        //horror on
        if (horrorOn)
        {
            float t = (float)glfwGetTime();
            glm::vec3 jitter = glm::vec3(sin(t * 23.0f), sin(t * 31.0f), sin(t * 17.0f)) * shakeAmount;
            glm::vec3 wobble = glm::vec3(sin(t * 1.3f),  0.0f,           cos(t * 0.9f))  * shakeTilt;
            camPos    = camPos + jitter;
            camTarget = camTarget + jitter + wobble;
        }
        // 2) Yassin's Ending point fel loop 

        glm::mat4 view = glm::lookAt(camPos, camTarget, glm::vec3(0.0f, 1.0f, 0.0f));
       

        shader.use();
        shader.setMat4("projection", projection);
        shader.setMat4("view", view);
        glUniform1f(tintAmountLoc, 0.0f);  

        // kol object leeh block: translate, rotate , scale , setMat4, Draw.
        // el ard 3and y = -0.5. el 7eetan 3and x = -3 / +3 w z = -3 / +3.

        // ===== ODA 1: LIVING ROOM =====
        if (room == 1)
        {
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
        if (thirdPerson || anhyModeCamera != 0)
        {
            glm::mat4 model = glm::mat4(1.0f);
            model = glm::translate(model, playerWa2ef);                                           
            model = glm::rotate(model, glm::radians(-elBodyDirection), glm::vec3(0.0f, 1.0f, 0.0f)); 
            model = glm::scale(model, glm::vec3(0.67f));                                           
            shader.setMat4("model", model);
            playerModel.Draw();
        }
     
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}