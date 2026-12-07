#pragma once

#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <cmath>
#include <iostream>

//animation types 
const int ANIM_SWING = 0;   // yelf we yerga3                   
const int ANIM_ROCK = 1;   // ymel odam aw wara                (armchair, arcade machine)
const int ANIM_SPIN = 2;   // lafa kamla 360 degrees           (plant)
const int ANIM_MOVE = 3;   // yet7arak f direction             (vending machine)
const int ANIM_SCALE = 4;   // yekbro we yes8ro fel scale      (radio, bean bag)
const int ANIM_COLOR = 5;   // y8yr alwan                      (TV, claw machine)


struct InteractiveObject {
    const char* name;
    int room;                 // 1 = living room, 2 = arcade 
    glm::vec3 position;       // mkan el object fel 3D world
    float range;              // el distance ely btshof emta el player haydoos E
    float maxAngle;           // ely bethsb el angle ely player lazm y5do 3ashan y face el object

    glm::vec3 camPos;         // makn el camera while interacting m3 ay object
    glm::vec3 camTarget;      // el point ely el camera betboselo

    int animType;
    glm::vec3 axis;           // el axis ely bey2olk t move f anhy direction
    float amount;             // degrees aw distance aw extra size aw tint strength
    float duration;           // w2t wl durate beta3 el animation
    glm::vec3 tintColor;      // ely beywry el colors

    //  animation values (0, 0, 1, 0 = resting)
    float curAngle = 0.0f;
    glm::vec3 curOffset = glm::vec3(0.0f, 0.0f, 0.0f);
    float curScale = 1.0f;
    float curTint = 0.0f;
};



const int MAX_OBJECTS = 8;
InteractiveObject objects[MAX_OBJECTS] = {
    // ODA 1: LIVING ROOM
    { "TV",              1, glm::vec3(0.0f,  -0.475f, -2.4f), 1.8f, 30.0f, glm::vec3(0.0f, 0.1f, -1.0f), glm::vec3(0.0f, -0.1f,  -2.4f), ANIM_COLOR, glm::vec3(0, 1, 0),   0.8f, 3.0f, glm::vec3(0.2f, 0.5f, 1.0f) },
    { "Armchair",        1, glm::vec3(-2.0f,  -0.5f,    0.2f), 1.6f, 35.0f, glm::vec3(-0.6f, 0.5f,  0.9f), glm::vec3(-2.0f, -0.1f,   0.2f), ANIM_ROCK,  glm::vec3(0, 0, 1),  15.0f, 3.0f, glm::vec3(0.0f, 0.0f, 0.0f) },
    { "Radio",           1, glm::vec3(0.2f,  -0.051f,  0.3f), 1.5f, 35.0f, glm::vec3(0.2f, 0.35f, 1.0f), glm::vec3(0.2f,  0.0f,   0.3f), ANIM_SCALE, glm::vec3(0, 1, 0),   0.3f, 2.5f, glm::vec3(0.0f, 0.0f, 0.0f) },
    { "Plant",           1, glm::vec3(2.5f,  -0.5f,   -2.4f), 1.5f, 40.0f, glm::vec3(1.5f, 0.6f, -1.2f), glm::vec3(2.5f, -0.05f, -2.4f), ANIM_SPIN,  glm::vec3(0, 1, 0), 720.0f, 2.5f, glm::vec3(0.0f, 0.0f, 0.0f) },

    // ODA 2: ARCADE
    { "Arcade machine",  2, glm::vec3(-2.3f,  -0.5f,   -2.2f), 1.8f, 35.0f, glm::vec3(-2.0f, 1.0f, -0.4f), glm::vec3(-2.3f,  0.4f,  -2.2f), ANIM_ROCK,  glm::vec3(1, 0, 0),   8.0f, 2.5f, glm::vec3(0.0f, 0.0f, 0.0f) },
    { "Claw machine",    2, glm::vec3(1.4f,  -0.48f,  -2.2f), 1.8f, 30.0f, glm::vec3(1.4f, 0.9f, -0.4f), glm::vec3(1.4f,  0.45f, -2.2f), ANIM_COLOR, glm::vec3(0, 1, 0),   0.7f, 3.0f, glm::vec3(1.0f, 0.2f, 0.6f) },
    { "Vending machine", 2, glm::vec3(2.68f, -0.596f,  0.6f), 2.0f, 30.0f, glm::vec3(1.0f, 1.0f,  0.8f), glm::vec3(2.68f, 0.35f,  0.6f), ANIM_MOVE,  glm::vec3(-1, 0, 0),   0.3f, 2.5f, glm::vec3(0.0f, 0.0f, 0.0f) },
    { "Bean bag",        2, glm::vec3(1.9f,  -0.495f,  1.8f), 1.3f, 40.0f, glm::vec3(0.9f, 0.4f,  0.9f), glm::vec3(1.9f, -0.2f,   1.8f), ANIM_SCALE, glm::vec3(0, 1, 0),   0.25f, 2.5f, glm::vec3(0.0f, 0.0f, 0.0f) }
};
int objectCount = 8;


int   stage = 0;              // stage: 0 = idle, 1 = camera flying in, 2 = animating, 3 = camera flying back
int   activeObject = -1;
float stageTime = 0.0f;
float totalTime = 0.0f;       // lel horror mode
glm::vec3 startCamPos;        // camera pos mn awl ma el player das E
glm::vec3 startCamTarget;
glm::vec3 interactCamPos;     // camera main.cpp betst5dmo lama hasal interaction m3 ay object
glm::vec3 interactCamTarget;

const float CAM_TIME = 0.6f;
const float PI = 3.14159265f;



void ResetObject(int i)
{
    objects[i].curAngle = 0.0f;
    objects[i].curOffset = glm::vec3(0.0f, 0.0f, 0.0f);
    objects[i].curScale = 1.0f;
    objects[i].curTint = 0.0f;
}


int CheckObject(int i, glm::vec3 playerPos, glm::vec3 playerForward)   //   returns 0 = b3eed 3n el object, 1 = oryb but not facing the object, 2 = ready E can be pressed
{
    // distance mn el player lel object
    float distx = objects[i].position.x - playerPos.x;
    float distz = objects[i].position.z - playerPos.z;
    float dist = sqrt(distx * distx + distz * distz);

    if (dist > objects[i].range)
        return 0;

    if (dist < 0.001f)
        return 2;


    // angle mabeen ana basses feen wel object feen
    float dirx = distx / dist;
    float dirz = distz / dist;

    float Len = sqrt(playerForward.x * playerForward.x + playerForward.z * playerForward.z);
    if (Len < 0.001f)
        return 2;
    float playerx = playerForward.x / Len;      // looking up or down
    float playerz = playerForward.z / Len;

    float cosAngle = dirx * playerx + dirz * playerz;     // dot product beta3 el object m3 el player

    if (cosAngle < cos(glm::radians(objects[i].maxAngle)))
        return 1;

    return 2;
}



int FindObject(int room, glm::vec3 playerPos, glm::vec3 playerForward)

{
    int best = -1;    // nearest valid object but its initially by -1
    float bestDist = 1000000.0f;

    for (int i = 0; i < objectCount; i++) {
        if (objects[i].room != room)
            continue;
        if (CheckObject(i, playerPos, playerForward) != 2)
            continue;

        float distx = objects[i].position.x - playerPos.x;
        float distz = objects[i].position.z - playerPos.z;
        float dist = sqrt(distx * distx + distz * distz);

        if (dist < bestDist) {
            bestDist = dist;
            best = i;
        }
    }
    return best;
}



int console(int room, glm::vec3 playerPos, glm::vec3 playerForward)

{
    int print = 0;
    for (int i = 0; i < objectCount; i++) {
        if (objects[i].room != room)
            continue;
        int check = CheckObject(i, playerPos, playerForward);
        if (check > print)
            print = check;
    }
    return print;
}



void TryInteract(int room, glm::vec3 playerPos, glm::vec3 playerForward, glm::vec3 camPos, glm::vec3 camTarget)

{
    if (stage != 0)
        return;                                 // already interacting

    int i = FindObject(room, playerPos, playerForward);
    if (i == -1) {
        std::cout << "E: not facing an object" << std::endl;
        return;                                 // out of range 
    }

    activeObject = i;
    stage = 1;                                  // start camera flying in
    stageTime = 0.0f;
    startCamPos = camPos;
    startCamTarget = camTarget;
    interactCamPos = camPos;
    interactCamTarget = camTarget;
    ResetObject(i);

    std::cout << "Interacting: " << objects[i].name << std::endl;
}



void AnimateObject(int i, float p)
{
    int type = objects[i].animType;
    float amount = objects[i].amount;

    if (type == ANIM_SWING || type == ANIM_ROCK || type == ANIM_SPIN) {   // turn
        objects[i].curAngle = amount * p;
    }
    else if (type == ANIM_MOVE) {                                          // move
        objects[i].curOffset = objects[i].axis * (amount * p);
    }
    else if (type == ANIM_SCALE) {                                         // grow
        objects[i].curScale = 1.0f + amount * p;
    }
    else if (type == ANIM_COLOR) {                                         // change colour
        objects[i].curTint = amount * p;
    }
}



void UpdateInteractions(float frame, bool horrorOn, glm::vec3 playerCamPos, glm::vec3 playerCamTarget)
{
    totalTime = totalTime + frame;

    for (int i = 0; i < objectCount; i++) {    //   objects that are not being used  horror wobble or rest 
        if (i == activeObject)
            continue;

        if (horrorOn) {               // slow, small movement; +i 3ahsan kolo maythrksh fe nfs el w2t

            objects[i].curAngle = 6.0f * sin(totalTime * 0.7f + i);
            objects[i].curOffset = glm::vec3(0.0f, 0.03f * sin(totalTime * 0.5f + i), 0.0f);
            objects[i].curScale = 1.0f + 0.03f * sin(totalTime * 0.9f + i);
            objects[i].curTint = 0.0f;
        }
        else {
            ResetObject(i);
        }
    }


    if (stage == 0)
        return;                                 // nothing is happening

    int i = activeObject;
    stageTime = stageTime + frame;

    if (stage == 1) {   // camera flies from the player to the object
        float t = stageTime / CAM_TIME;
        if (t > 1.0f)
            t = 1.0f;
        interactCamPos = startCamPos + (objects[i].camPos - startCamPos) * t;
        interactCamTarget = startCamTarget + (objects[i].camTarget - startCamTarget) * t;

        if (stageTime >= CAM_TIME) {
            stage = 2;
            stageTime = 0.0f;
        }
    }
    else if (stage == 2) {            // camera stays on the object, object animates
        interactCamPos = objects[i].camPos;
        interactCamTarget = objects[i].camTarget;
        AnimateObject(i, stageTime / objects[i].duration);

        if (stageTime >= objects[i].duration) {    //  object back to how it started
            ResetObject(i);
            stage = 3;
            stageTime = 0.0f;
        }
    }
    else if (stage == 3) {   // camera flies back to the player

        float t = stageTime / CAM_TIME;
        if (t > 1.0f)
            t = 1.0f;
        interactCamPos = objects[i].camPos + (playerCamPos - objects[i].camPos) * t;
        interactCamTarget = objects[i].camTarget + (playerCamTarget - objects[i].camTarget) * t;

        if (stageTime >= CAM_TIME) {     // back to normal 
            stage = 0;
            activeObject = -1;
            stageTime = 0.0f;
        }
    }
}


bool IsInteracting(){
    return stage != 0;
}


glm::mat4 AddInteraction(int i, glm::mat4 wahbaModel)
{
    glm::mat4 m = glm::mat4(1.0f);

    m = glm::translate(m, objects[i].position + objects[i].curOffset);      // 4) rag3o makano (+ el animation move)
    m = glm::rotate(m, glm::radians(objects[i].curAngle), objects[i].axis); // 3) el animation turn
    m = glm::scale(m, glm::vec3(objects[i].curScale));                      // 2) el animation size
    m = glm::translate(m, -objects[i].position);                            // 1) el object yeb2a fel nos 3ashan ylef/ykbar 7awaleen nafso

    return m * wahbaModel;
}