#include "../header/Map.h"
#include "../header/Block.h"
#include "stb/stb_image.h"

vector<vector<string>> map = {
    vector<string>{"right", "straight.90", "left"},
    vector<string>{"straight", "right", "right.180"},
    vector<string>{"straight", "right.90", "left"},
};


char angle_split = '.';

glm::vec3 rotateY(const glm::vec3& v, float degrees) {
    float r = glm::radians(degrees);
    float c = cos(r);
    float s = sin(r);
    return { v.x * c - v.z * s, v.y, v.x * s + v.z * c };
}
void Map::addWall(glm::vec3 scale, glm::vec3 center, float posAngle,
                  float blockAngle, glm::vec3 localOffset, float w, float len, float h) {
    glm::vec3 pos = (center + rotateY(localOffset, posAngle)) * scale;
    
    blocks.push_back(Block(wallTex, blockAngle, w, len, h, scale, pos, glm::vec3(0, 1, 0)));
}

void Map::addFloor(glm::vec3 scale, glm::vec3 center, float posAngle,
                   float blockAngle, glm::vec3 localOffset, float w, float len) {
    glm::vec3 pos = (center + rotateY(localOffset, posAngle)) * scale;

    // cout << "POINT: (" << pos.x << ", " << pos.y << ", " << pos.z << ")" << endl;
    floors.push_back(pos);
    blocks.push_back(Block(wallTex, blockAngle, w, len, 0, scale, pos, glm::vec3(0, 1, 0)));
}

Map::Map(glm::vec3 center, glm::vec3 scale) {
    Map::center = center;
    Map::scale = scale;

    int blocksLoaded = 0;
    glm::vec3 centerOffset(0.0f);


    for (int y = 0; y < map.size(); y++) {
        for (int x = 0; x < map[0].size(); x++) {
            string curr_block = map[y][x];
            int pos = curr_block.find(angle_split);
            int flip_angle = 0;

            if (pos != -1)
                flip_angle = stoi(curr_block.substr(pos + 1, 3));

            centerOffset += glm::vec3(-corridorHalfLen * 2, 0.0f, 0.0f);
            string direction = curr_block.substr(0, pos);
            glm::vec3 newCenter = center + centerOffset;

            if (direction == "left") {
                blocksLoaded++;
                LeftTurn(scale, newCenter, flip_angle);
            } else if (direction == "right") {
                blocksLoaded++;
                RightTurn(scale, newCenter, flip_angle);

            } else if (direction == "straight") {
                blocksLoaded++;
                Straight(scale, newCenter, flip_angle);

            } else if (direction == "cross") {
                blocksLoaded++;
                CrossRoads(scale, newCenter, flip_angle);

            }

        }

        centerOffset += glm::vec3(-centerOffset.x, 0.0f, -corridorHalfLen * 2);
    }

    mapMax = floors[floors.size()-1] * glm::vec3(-1);
    mapMin = floors[0] * glm::vec3(-1);

    for (int i=0; i < floors.size(); i++) {
        cout << "FLOOR " << i << endl;
        cout << "X: " << floors[i].x << " Z: " << floors[i].z << endl;
    }

}

vector<glm::vec3> Map::Straight(glm::vec3 scale, glm::vec3 center, float angle) {
    if (angle > 90) angle = 90;
    angle = -angle;

    vector<glm::vec3> vertices = {
        glm::vec3(-wallOffset-0.2, -wallHeight, 0),
        glm::vec3( wallOffset+0.2, -wallHeight, 0)
    };

    float segLen = corridorHalfLen * 2;
    // Left wall  (block faces inward → angle 0)
    addWall(scale, center, angle, 0.0f + angle,
            vertices[0], wallWidth, segLen, corridorHalfLen);

    // Right wall (block faces inward → angle 180)
    addWall(scale, center, angle, 180.0f + angle,
            vertices[1], wallWidth, segLen, corridorHalfLen);

    // Floor
    addFloor(scale, center, angle, 0.0f + angle,
            glm::vec3(0, floorYOffset, 0), segLen, segLen);
    
    vector<glm::vec3> worldVertices = {
        (glm::vec3(-wallOffset-0.2, -wallHeight, 0) + center) * scale,
        (glm::vec3( wallOffset+0.2, -wallHeight, 0) + center) * scale
    };
    return worldVertices;
}

vector<glm::vec3> Map::LeftTurn(glm::vec3 scale, glm::vec3 center, float angle) {
    angle = -angle;

    float segLen      = corridorHalfLen * 2;
    float halfSeg     = corridorHalfLen * 0.5f;
    float fwdWallX    = wallThickness * 0.5f;
    float fwdWallZ    = corridorHalfLen - corridorHalfLen * 0.25f;
    float fwdWallW    = segLen - wallThickness;

    
    vector<glm::vec3> vertices = {
        glm::vec3(-wallOffset-0.2, -wallHeight, 0),
        glm::vec3( wallOffset+0.3f, -wallHeight, -corridorHalfLen * 0.5f - 0.5f),
        glm::vec3(fwdWallX, -wallHeight, fwdWallZ)
    };

    // Outer wall (full length, block angle 0)
    addWall(scale, center, angle, 0.0f + angle,
            vertices[0], wallWidth, segLen, corridorHalfLen);

    // Inner wall (short, block angle 180)
    addWall(scale, center, angle, 180.0f + angle,
            vertices[1],
            wallWidth, halfSeg, corridorHalfLen);

    // Forward-closing wall (block angle 0)
    addWall(scale, center, angle, 0.0f + angle,
            vertices[2], fwdWallW, halfSeg, corridorHalfLen);

    // Floor
    addFloor(scale, center, angle, 0.0f + angle,
            glm::vec3(0, floorYOffset, 0), segLen, segLen);

                
    vector<glm::vec3> worldVertices = {
        (glm::vec3(-wallOffset-0.2, -wallHeight, 0) + center) * scale,
        (glm::vec3( wallOffset+0.3f, -wallHeight, -corridorHalfLen * 0.5f - 0.5f) + center) * scale,
        (glm::vec3(fwdWallX, -wallHeight, fwdWallZ) + center) * scale
    };
    return worldVertices;
}

vector<glm::vec3> Map::RightTurn(glm::vec3 scale, glm::vec3 center, float angle) {
    angle = -angle;

    float segLen      = corridorHalfLen * 2;
    float halfSeg     = corridorHalfLen * 0.5f;
    float fwdWallX    = -(wallThickness * 0.5f);
    float fwdWallZ    = corridorHalfLen - corridorHalfLen * 0.25f;
    float fwdWallW    = segLen - wallThickness;

    vector<glm::vec3> vertices = {
        glm::vec3( wallOffset+0.2f, -wallHeight, 0),
        glm::vec3(-wallOffset-0.3f, -wallHeight, -corridorHalfLen * 0.5f-0.5f),
        glm::vec3(fwdWallX, -wallHeight, fwdWallZ)
    };

    // Outer wall (full length, block angle 0)
    addWall(scale, center, angle, 0.0f + angle,
            vertices[0], wallWidth, segLen, corridorHalfLen);

    // Inner wall (short, block angle 180)
    addWall(scale, center, angle, 180.0f + angle,
            vertices[1],
            wallWidth, halfSeg, corridorHalfLen);

    // Forward-closing wall (block angle 0)
    addWall(scale, center, angle, 0.0f + angle,
            vertices[2], fwdWallW, halfSeg, corridorHalfLen);

    // Floor
    addFloor(scale, center, angle, 0.0f + angle,
            glm::vec3(0, floorYOffset, 0), segLen, segLen);
    
    vector<glm::vec3> worldVertices = {
        (glm::vec3( wallOffset+0.2f, -wallHeight, 0) + center) * scale,
        (glm::vec3(-wallOffset-0.3f, -wallHeight, -corridorHalfLen * 0.5f-0.5f) + center) * scale,
        (glm::vec3(fwdWallX, -wallHeight, fwdWallZ) + center) * scale
    };

    return worldVertices;
}

vector<glm::vec3> Map::CrossRoads(glm::vec3 scale, glm::vec3 center, float angle) {
    float segLen    = corridorHalfLen * 2;
    float pillarOff = corridorHalfLen - wallThickness * 0.5f - 0.05f;

    // Floor (no rotation)
    addFloor(scale, center, 0.0f, 0.0f,
             glm::vec3(0, -0.001f, 0), segLen, segLen);

    // Four corner pillars (block angle 90°, no position rotation)
    glm::vec3 corners[4] = {
        { wallOffset, -0.001f,  pillarOff},   // top-left
        {-wallOffset, -0.001f,  pillarOff},   // top-right
        { wallOffset, -0.001f, -pillarOff},   // bottom-left
        {-wallOffset, -0.001f, -pillarOff},   // bottom-right
    };

    for (const auto& corner : corners) {
        addWall(scale, center, 0.0f, 90.0f, corner, wallWidth, wallWidth, pillarHeight*2);
    }

    vector<glm::vec3> worldVertices = {
        (glm::vec3( wallOffset, -0.001f,  pillarOff) + center) * scale,
        (glm::vec3(-wallOffset, -0.001f,  pillarOff) + center) * scale,
        (glm::vec3( wallOffset, -0.001f, -pillarOff) + center) * scale,
        (glm::vec3(-wallOffset, -0.001f, -pillarOff) + center) * scale
    };

    return worldVertices;
}

void Map::Draw(Shader &shader, Player &player) {
    for (int i = 0; i < blocks.size(); i++) {
        blocks[i].Draw(shader, player);
    }

}



// REMOVED collisionBlockNormal

bool Map::checkCollison(glm::vec3 position, glm::vec2 &normal) {
    for (int i = 0; i < blocks.size(); i++) {
        if (blocks[i].height == 0) {
            continue;
        }

        glm::vec3 fixedPoint = glm::vec3(-position.x, position.y, -position.z);
        glm::vec3 blockNormal3D;
        if (blocks[i].collision(fixedPoint, blockNormal3D)) {
            normal = glm::vec2(blockNormal3D.x * -1, blockNormal3D.z * -1);
            return true;
        }
    }

    return false;

}

void Map::LoadOneChunk(Shader &shader, Player &player, glm::vec3 position) {
    shader.Activate();
    glm::mat4 floorModel = glm::mat4(1.0f);

    floorModel = glm::translate(floorModel, position);
    floorModels.push_back(floorModel);

    VAO floorVAO;
    floorVAO.Bind();

    VBO floorVBO(chunkVertices);
    EBO floorEBO(chunkIndices);

    floorVAO.LinkAttrib(floorVBO, 0, 3, GL_FLOAT, sizeof(Vertex), (void*)0);
    floorVAO.LinkAttrib(floorVBO, 1, 2, GL_FLOAT, sizeof(Vertex), (void*)(9*sizeof(float)));

    floorVAOs.push_back(floorVAO);

    floorVAO.Unbind();
    floorVBO.Unbind();
    floorEBO.Unbind();
}

void Map::LoadChunks(Shader &shader, Player &player, int nChunks, glm::vec3 chunksPos, bool fill) {
    firstFloor = chunksPos;
    if (nChunks < 8) nChunks = 8;

    mapSize += nChunks * chunkSize * 2;
    float tileStep = chunkSize * 2.0f;
    float halfSpan = (nChunks - 1) * tileStep;

    for (int z = 0; z < nChunks; z++) {
        for (int x = 0; x < nChunks; x++) {
            bool isBorder = (x == 0 || x == nChunks - 1 || z == 0 || z == nChunks - 1);
            if (!fill && !isBorder) continue;

            float posX = chunksPos.x - halfSpan + x * tileStep;
            float posZ = chunksPos.z - halfSpan + z * tileStep;

            LoadOneChunk(shader, player, glm::vec3(posX + mapSize/2, 0.0f, posZ + mapSize/2));
            noChunksLoaded++;
        }
    }
}

void Map::DrawFloor(Shader &shader, Player &player) {
    shader.Activate();

    glm::mat4 view = glm::lookAt(player.position, player.position + player.orientation, player.up);
    glUniformMatrix4fv(glGetUniformLocation(shader.ID, "view"), 1, GL_FALSE, glm::value_ptr(view));

    floorTex.Bind(0);
    glUniform1i(glGetUniformLocation(shader.ID, "diffuse0"), 0);

    if (player.position.x - firstFloor.x >= mapSize/2) {
        cout << "RENDER NEW CHUNK ON X" << endl;
    }

    if (player.position.z - firstFloor.z >= mapSize/2) {
        cout << "RENDER NEW CHUNK ON Z" << endl;
    }

    for (int i = 0; i < floorVAOs.size(); i++) {
        floorVAOs[i].Bind();
        glUniformMatrix4fv(glGetUniformLocation(shader.ID, "model"), 1, GL_FALSE, glm::value_ptr(floorModels[i]));
        glDrawElements(GL_TRIANGLES, 6, GL_UNSIGNED_INT, 0);
    }
}
