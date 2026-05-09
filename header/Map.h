#ifndef MAP_CLASS_H
#define MAP_CLASS_H

#include <glad/glad.h>
#include "shaderClass.h"
#include "Block.h"
#include "Texture.h"

class Map {
    public:
        vector<Block> blocks;
        glm::vec3 center;
        glm::vec3 scale;
        glm::vec3 RED = glm::vec3(1, 0, 0);
        glm::vec3 GREEN = glm::vec3(0, 1, 0);
        glm::vec3 mapMin;
        glm::vec3 mapMax;
        vector<VAO> floorVAOs;
        vector<glm::mat4> floorModels;
        vector<glm::vec3> blocksPoints;
        glm::vec3 playerCollisionPoint;
        

        int chunkSize = 50;
        int mapSize = 0;
        int noChunksLoaded = 0;
        int startingNChunks = 0;
        glm::vec3 firstFloor;

        vector<Block> testBlocks;
        vector<glm::vec3> floors;

        void test();

        Map(
            glm::vec3 center,
            glm::vec3 scale
        );

    
        Texture wallTex{"C://Users/msi/Desktop/learning_openGL/Textures/dark_oak_planks.png", "diffuse"};
        Texture floorTex{"C://Users/msi/Desktop/learning_openGL/Textures/grass.png", "diffuse"};

        vector<Block> tests;

        void Draw(Shader &shader, Player &player);
        void DrawFloor(Shader &shader, Player &player);
        void LoadChunks(Shader &shader, Player &player, int nChunks, glm::vec3 chunksPos=glm::vec3(0.0f), bool fill=false);
        bool checkCollison(glm::vec3 position, glm::vec2 &normal);

        // --- Corridor geometry constants ---
        static constexpr float wallThickness  = 0.5f;   // half-width of a wall slab
        static constexpr float corridorHalfLen = 2.0f;  // half-length of one corridor segment
        static constexpr float wallHeight     = 1.0f;   // half-height of walls

        // Derived layout values (avoids magic expressions throughout)
        static constexpr float wallWidth  = wallThickness * 2.0f;   // rendered wall width
        static constexpr float wallOffset = corridorHalfLen * (wallThickness + wallThickness * 0.3f); // wall distance from center
        static constexpr float floorYOffset = -0.001f;  // tiny Y push to avoid z-fighting
        static constexpr float pillarHeight = corridorHalfLen * 1.0f; // height for crossroad pillars

        // --- Shape builders ---
        vector<glm::vec3> Straight  (glm::vec3 scale, glm::vec3 center, float angle = 0.0f);
        vector<glm::vec3> LeftTurn  (glm::vec3 scale, glm::vec3 center, float angle = 0.0f);
        vector<glm::vec3> RightTurn (glm::vec3 scale, glm::vec3 center, float angle = 0.0f);
        vector<glm::vec3> CrossRoads(glm::vec3 scale, glm::vec3 center, float angle = 0.0f);

        void LoadOneChunk(Shader &shader, Player &player, glm::vec3 position = glm::vec3(0.0f));

    private:
        // posAngle  = rotation applied to localOffset (positioning)
        // blockAngle = rotation passed to Block constructor (mesh orientation)
        void addWall(glm::vec3 scale, glm::vec3 center, float posAngle,
                     float blockAngle, glm::vec3 localOffset, float w, float len, float h);
        void addFloor(glm::vec3 scale, glm::vec3 center, float posAngle,
                      float blockAngle, glm::vec3 localOffset, float w, float len);

        vector<Vertex> chunkVertices = 
        { //             COORDINATES                     /                NORMALS               /              COLORS            /       TexCoord     
            Vertex{glm::vec3(-chunkSize, 0.0f, -chunkSize),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(0.0f, 0.0f)}, // bottom left
            Vertex{glm::vec3( chunkSize, 0.0f, -chunkSize),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(0.0f, 1.0f)}, // top left
            Vertex{glm::vec3( chunkSize, 0.0f,  chunkSize),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(1.0f, 1.0f)}, // top right
            Vertex{glm::vec3(-chunkSize, 0.0f,  chunkSize),		     glm::vec3(0.0f, 1.0f, 0.0f),       glm::vec3(0.0f),    glm::vec2(1.0f, 0.0f)} //  bottom right
        };

        vector<unsigned int> chunkIndices = {
            0, 1, 2,
            0, 2, 3
        };

};


#endif
