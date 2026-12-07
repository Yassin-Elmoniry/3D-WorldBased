#pragma once

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <vector>
#include <cstddef>

// Vertex = rokn wa7ed (corner) men el triangles. kol rokn 3ando 3 7agat:
struct Vertex {
    glm::vec3 Position;   // makan el rokn (x, y, z)
    glm::vec3 Normal;     // el wesh bey-bos fe anhy ettegah (lel lighting ba3deen)
    glm::vec2 TexCoords;  // anhy no2ta fel sora (PNG) betlawen el rokn da
};

// Mesh = 7etta wa7da men el model: list el arkan + list el indices + raqam el sora.
// el file da mesh 3'aleban mesh mabt3'ayaroosh: el ta7reek kollo fe main.cpp.
class Mesh {
public:
    std::vector<Vertex>       vertices;
    std::vector<unsigned int> indices;
    unsigned int              textureID;

    // Constructor: beyeshta3'al lewa7do lama model.h ye3mel Mesh gedeed.
    // bysayev el arkan wel indices wel sora, w y-nadi setupMesh() 3shan yeb3atha lel GPU.
    Mesh(const std::vector<Vertex>& vertices,
         const std::vector<unsigned int>& indices,
         unsigned int textureID)
        : vertices(vertices), indices(indices), textureID(textureID)
    {
        setupMesh();
    }

    // Draw: kol frame. by7ot el sora fe slot 0, yeftah el VAO, w yersem kol el triangles.
    void Draw() const
    {
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, textureID);

        glBindVertexArray(VAO);
        glDrawElements(GL_TRIANGLES, (GLsizei)indices.size(), GL_UNSIGNED_INT, 0);
        glBindVertexArray(0);
    }

private:
    unsigned int VAO = 0, VBO = 0, EBO = 0;

    // setupMesh: marra wa7da bas. by3mel VAO/VBO/EBO, yensa5 el arkan lel VBO wel indices lel EBO,
    // w y2ol lel GPU anhy arqam fe kol rokn heya el makan wel ettegah wel no2ta fel sora.
    void setupMesh()
    {
        glGenVertexArrays(1, &VAO);
        glGenBuffers(1, &VBO);
        glGenBuffers(1, &EBO);

        glBindVertexArray(VAO);

        glBindBuffer(GL_ARRAY_BUFFER, VBO);
        glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(Vertex), vertices.data(), GL_STATIC_DRAW);

        glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, EBO);
        glBufferData(GL_ELEMENT_ARRAY_BUFFER, indices.size() * sizeof(unsigned int), indices.data(), GL_STATIC_DRAW);

        // slot 0 = makan, slot 1 = ettegah, slot 2 = no2ta fel sora (nafs "location" fel vertex shader)
        glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Position));
        glEnableVertexAttribArray(0);
        glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, Normal));
        glEnableVertexAttribArray(1);
        glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, sizeof(Vertex), (void*)offsetof(Vertex, TexCoords));
        glEnableVertexAttribArray(2);

        glBindVertexArray(0);
    }
};
